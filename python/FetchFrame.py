import os
import sys
import cv2
import queue
import numpy as np
import ty_env
from TyLibrary.TyCameraPy import *

depth_queue = queue.Queue(maxsize=1)

def frame_callback(frame_set):
    print('frame_callback IN!')
    try:
        depth = frame_set.GetImage(percipio.SensorType.DEPTH)
        if depth.IsValid():
            # 避免频繁打印，仅保留必要信息
            if depth_queue.empty():
                print(f'Depth frame: {depth.width()}x{depth.height()}, index:{depth.frame_index()}')
            
            # 非阻塞方式放入队列
            if not depth_queue.full():
                depth_queue.put_nowait(depth.to_numpy().copy())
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
        status = acq_mode.SetValue(percipio.Value(2, percipio.INT32))
        if not status:
            print("Failed to set Continuous AcquisitionMode: ", status.message())
            return
        
        status = cam.SetSensorEnabled(percipio.SensorType.DEPTH, True)
        if not status:
            print("Failed to enable depth sensor")
            cam.Disconnect()
            return
        
        cam.RegisterFrameSetCallback(frame_callback)
        
        if not cam.StartCapture():
            print("Failed to start capture")
            cam.Disconnect()
            return
        
        # 创建深度图像显示窗口
        cv2.namedWindow("Depth", cv2.WINDOW_NORMAL)
        
        try:
            while True:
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
                
                if cv2.waitKey(1) & 0xFF == ord('q'):
                    break
        finally:
            cv2.destroyAllWindows()
            cam.StopCapture()
            cam.Disconnect()
            
    except Exception as e:
        print(f"Main error: {str(e)}")
        import traceback
        traceback.print_exc()

if __name__=='__main__':
    main()