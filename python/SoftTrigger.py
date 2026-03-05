import os
import sys
import cv2
import time
import queue
import numpy as np
import ty_env
from TyLibrary.TyCameraPy import *

has_depth = False
has_color = False
depth_queue = queue.Queue(maxsize=1)
color_queue = queue.Queue(maxsize=1)
def frame_callback(frame_set):
    try:
        depth = frame_set.GetImage(percipio.SensorType.DEPTH)
        color = frame_set.GetImage(percipio.SensorType.COLOR)
        if depth.IsValid():
            depth_calib_date = depth.calib_info()
            #print('depth calib data:', depth_calib_date)

            #got depth intrinsic as 3x3matrix
            depth_intrinsic_matrix = depth_calib_date.intrinsic.matrix
            print('depth intrinsic type: ',type(depth_intrinsic_matrix), ',data: ', depth_intrinsic_matrix)

            if not depth_queue.full():
                depth_queue.put_nowait(depth.to_numpy().copy())
        if color.IsValid():
            color_calib_date = color.calib_info()
            #print('color calib data:', color_calib_date)

            #got color intrinsic as 3x3 matrix
            color_intrinsic_matrix = color_calib_date.intrinsic.matrix
            print('color intrinsic type: ',type(color_intrinsic_matrix), ',data: ', color_intrinsic_matrix)

            #got color extrinsic as 4x4 matrix
            color_extrinsic_matrix = color_calib_date.extrinsic.matrix
            print('color extrinsic type: ',type(color_extrinsic_matrix), ',data: ', color_extrinsic_matrix)

            #got color distortion as 12 coefficients
            color_distortion_coefficients = color_calib_date.distortion.coefficients
            print('color distortion type: ',type(color_distortion_coefficients), ',data: ', color_distortion_coefficients)

            if not color_queue.full():
                color_queue.put_nowait(color.to_numpy().copy())
    except Exception as e:
        print(f"Frame callback error: {str(e)}")

def main():
    try:
        percipio.CameraUtils.Init()
        cameras = percipio.CameraUtils.DiscoverCameras()
        
        if len(cameras) == 0:
            print('No cameras found!')
            return  # 直接返回退出
        
        cam = percipio.CameraFactory.GetCameraBySerialNumber(cameras[0].serial_number)

        status = cam.Connect('')
        if not status:
            print("Failed to connect camera: ", status.message())
            return

        acq_mode, status = cam.GetFeature('AcquisitionMode')
        if not status:
            print("Failed to get AcquisitionMode: ", status.message())
            return
        
        #0：SingleFrame
        #1：MultiFrame
        #2：Continuous
        status = acq_mode.SetValue(percipio.Value(0, percipio.INT32))
        if not status:
            print("Failed to set SingleFrame AcquisitionMode: ", status.message())
            return
        
        trig_source, status = cam.GetFeature('TriggerSource')
        if not status:
            print("Failed to get TriggerSource: ", status.message())
            return
        
        #0: harware line 0
        #8: SoftTrigger
        status = trig_source.SetValue(percipio.Value(8, percipio.INT32))
        if not status:
            print("Failed to set SoftTrigger AcquisitionMode: ", status.message())
            return
        
        has_depth,status = cam.HasSensor(percipio.SensorType.DEPTH)
        if has_depth:
            status = cam.SetSensorEnabled(percipio.SensorType.DEPTH, True)
            if not status:
                print("Failed to enable depth sensor: ", status.message())
                cam.Disconnect()
                return
        
        has_color,status = cam.HasSensor(percipio.SensorType.COLOR)
        if has_color:
            status = cam.SetSensorEnabled(percipio.SensorType.COLOR, True)
            if not status:
                print("Failed to enable color sensor: ", status.message())
                cam.Disconnect()
                return
        
        cam.RegisterFrameSetCallback(frame_callback)
        
        if not cam.StartCapture():
            print("Failed to start capture")
            cam.Disconnect()
            return
        
        # 创建深度图像显示窗口
        if has_depth:
            cv2.namedWindow("Depth", cv2.WINDOW_NORMAL)
            
        if has_color:
            cv2.namedWindow("Color", cv2.WINDOW_NORMAL)
        
        try:
            while True:
                status = cam.FireSoftwareTrigger()
                if not status:
                    print("Failed to fire a software trigger:", status.message())

                time.sleep(1)
                try:
                    depth_frame = depth_queue.get_nowait()
                    # 转换深度图为可显示格式
                    depth_vis = cv2.normalize(
                        depth_frame, None, 0, 255, 
                        cv2.NORM_MINMAX, dtype=cv2.CV_8U
                    )
                    depth_colored = cv2.applyColorMap(depth_vis, cv2.COLORMAP_JET)
                    cv2.imshow("Depth", depth_colored)
                except queue.Empty:
                    pass

                try:
                    color_frame = color_queue.get_nowait()
                    cv2.imshow("Color", color_frame)
                except queue.Empty:
                    pass
                
                if cv2.waitKey(1) & 0xFF == ord('q'):
                    break
        finally:
            cam.StopCapture()
            cam.Disconnect()
            cv2.destroyAllWindows()
            
    except Exception as e:
        print(f"Main error: {str(e)}")
        import traceback
        traceback.print_exc()

if __name__=='__main__':
    main()