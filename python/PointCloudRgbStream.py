import os
import sys
import cv2
import queue
import subprocess
import threading
import numpy as np

_ROOT_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
_ENV_DIR = os.path.join(_ROOT_DIR, "env")
if _ENV_DIR not in sys.path:
    sys.path.insert(0, _ENV_DIR)

import ty_env
from TyLibrary.TyCameraPy import *

depth_queue = queue.Queue(maxsize=1)
color_queue = queue.Queue(maxsize=1)
rtsp_depth_queue = queue.Queue(maxsize=1)
rtsp_color_queue = queue.Queue(maxsize=1)

DEPTH_RTSP_URL = "rtsp://127.0.0.1:8554/depth"
RGB_RTSP_URL = "rtsp://127.0.0.1:8554/rgb"
STREAM_FPS = 15


def _depth_to_colormap(depth_frame):
    if depth_frame.size == 0:
        return None

    depth = depth_frame.astype(np.float32)
    depth = np.nan_to_num(depth, nan=0.0, posinf=0.0, neginf=0.0)

    valid = depth > 0
    if not np.any(valid):
        return None

    depth_valid = depth[valid]
    vmin, vmax = np.percentile(depth_valid, [1, 99])
    if vmax <= vmin:
        return None

    depth_clipped = np.clip(depth, vmin, vmax)
    depth_vis = cv2.normalize(depth_clipped, None, 0, 255, cv2.NORM_MINMAX)
    depth_vis = depth_vis.astype(np.uint8)
    return cv2.applyColorMap(depth_vis, cv2.COLORMAP_TURBO)


def _start_ffmpeg_stream(rtsp_url, width, height, fps):
    cmd = [
        "ffmpeg",
        "-hide_banner",
        "-loglevel",
        "error",
        "-re",
        "-f",
        "rawvideo",
        "-pix_fmt",
        "bgr24",
        "-s",
        f"{width}x{height}",
        "-r",
        str(fps),
        "-i",
        "-",
        "-c:v",
        "libx264",
        "-preset",
        "ultrafast",
        "-tune",
        "zerolatency",
        "-f",
        "rtsp",
        "-rtsp_transport",
        "tcp",
        rtsp_url,
    ]
    return subprocess.Popen(cmd, stdin=subprocess.PIPE)


def _write_frame(process, frame_bytes, stream_name):
    if not process or not process.stdin:
        return process
    try:
        process.stdin.write(frame_bytes)
        return process
    except BrokenPipeError:
        print(f"{stream_name} RTSP pipeline closed")
        return None


def _push_latest(q, frame):
    try:
        if q.full():
            q.get_nowait()
        q.put_nowait(frame)
    except queue.Empty:
        pass
    except queue.Full:
        pass


def _rtsp_writer(stop_event, frame_queue, process_ref, stream_name):
    while not stop_event.is_set():
        try:
            frame = frame_queue.get(timeout=0.1)
        except queue.Empty:
            continue
        process_ref[0] = _write_frame(process_ref[0], frame, stream_name)


def frame_callback(frame_set):
    try:
        depth = frame_set.GetImage(percipio.SensorType.DEPTH)
        if depth.IsValid():
            depth_np = depth.to_numpy().copy()
            if not depth_queue.full():
                depth_queue.put_nowait(depth_np)

        color = frame_set.GetImage(percipio.SensorType.COLOR)
        if color.IsValid():
            color_np = color.to_numpy().copy()
            if not color_queue.full():
                color_queue.put_nowait(color_np)
    except Exception as e:
        print(f"Frame callback error: {str(e)}")


def main():
    depth_ffmpeg = None
    color_ffmpeg = None
    stop_event = threading.Event()
    depth_writer = None
    color_writer = None

    try:
        percipio.CameraUtils.Init()
        cameras = percipio.CameraUtils.DiscoverCameras()

        if len(cameras) == 0:
            print("No cameras found!")
            return

        device = cameras[0]
        print(f"Using camera serial: {device.serial_number}")
        cam = percipio.CameraFactory.GetCameraByCameraInfo(device)

        status = cam.Connect("")
        if not status:
            print("Failed to connect camera:", status.message())
            return

        status = cam.SetSensorEnabled(percipio.SensorType.DEPTH, True)
        if not status:
            print("Failed to enable depth sensor")
            cam.Disconnect()
            return

        status = cam.SetSensorEnabled(percipio.SensorType.COLOR, True)
        if not status:
            print("Failed to enable color sensor")
            cam.Disconnect()
            return

        depth_mode, depth_status = cam.GetCurrentImageMode(percipio.SensorType.DEPTH)
        if not depth_status:
            print("Failed to get depth image mode:", depth_status.message())
            cam.Disconnect()
            return

        color_mode, color_status = cam.GetCurrentImageMode(percipio.SensorType.COLOR)
        if not color_status:
            print("Failed to get color image mode:", color_status.message())
            cam.Disconnect()
            return

        cam.RegisterFrameSetCallback(frame_callback)

        if not cam.StartCapture():
            print("Failed to start capture")
            cam.Disconnect()
            return

        cv2.namedWindow("Depth", cv2.WINDOW_NORMAL)
        cv2.namedWindow("RGB", cv2.WINDOW_NORMAL)

        try:
            depth_ffmpeg = _start_ffmpeg_stream(
                DEPTH_RTSP_URL, depth_mode.width, depth_mode.height, STREAM_FPS
            )
            color_ffmpeg = _start_ffmpeg_stream(
                RGB_RTSP_URL, color_mode.width, color_mode.height, STREAM_FPS
            )
            print("RTSP streams publishing to mediamtx:")
            print("  Depth: rtsp://<PC-IP>:8554/depth")
            print("  RGB:   rtsp://<PC-IP>:8554/rgb")

            depth_proc_ref = [depth_ffmpeg]
            color_proc_ref = [color_ffmpeg]
            depth_writer = threading.Thread(
                target=_rtsp_writer,
                args=(stop_event, rtsp_depth_queue, depth_proc_ref, "Depth"),
                daemon=True,
            )
            color_writer = threading.Thread(
                target=_rtsp_writer,
                args=(stop_event, rtsp_color_queue, color_proc_ref, "RGB"),
                daemon=True,
            )
            depth_writer.start()
            color_writer.start()
        except FileNotFoundError:
            print("ffmpeg not found on PATH. Install ffmpeg and try again.")
            cam.Disconnect()
            return

        try:
            while True:
                try:
                    depth_frame = depth_queue.get_nowait()
                    depth_vis = _depth_to_colormap(depth_frame)
                    if depth_vis is not None:
                        cv2.imshow("Depth", depth_vis)
                        _push_latest(rtsp_depth_queue, depth_vis.tobytes())
                except queue.Empty:
                    pass

                try:
                    color_frame = color_queue.get_nowait()
                    if color_frame.ndim == 3 and color_frame.shape[2] == 3:
                        color_bgr = cv2.cvtColor(color_frame, cv2.COLOR_RGB2BGR)
                    else:
                        color_bgr = color_frame
                    cv2.imshow("RGB", color_bgr)
                    _push_latest(rtsp_color_queue, color_bgr.tobytes())
                except queue.Empty:
                    pass

                if cv2.waitKey(1) & 0xFF == ord("q"):
                    break
        finally:
            stop_event.set()
            if depth_writer:
                depth_writer.join(timeout=1.0)
            if color_writer:
                color_writer.join(timeout=1.0)
            cv2.destroyAllWindows()
            cam.StopCapture()
            cam.Disconnect()
            if depth_ffmpeg and depth_ffmpeg.stdin:
                depth_ffmpeg.stdin.close()
            if color_ffmpeg and color_ffmpeg.stdin:
                color_ffmpeg.stdin.close()
            if depth_ffmpeg:
                depth_ffmpeg.terminate()
            if color_ffmpeg:
                color_ffmpeg.terminate()

    except Exception as e:
        print(f"Main error: {str(e)}")
        import traceback
        traceback.print_exc()


if __name__ == "__main__":
    main()
