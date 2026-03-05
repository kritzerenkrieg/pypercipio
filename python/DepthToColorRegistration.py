import os
import sys
import cv2
import queue
import numpy as np
import ty_env
from TyLibrary.TyCameraPy import *

depth_queue = queue.Queue(maxsize=1)
color_queue = queue.Queue(maxsize=1)

def frame_callback(frame_set):
    print('frame_callback IN!')
    try:
        depth = frame_set.GetImage(percipio.SensorType.DEPTH)
        if depth.IsValid():
            if depth_queue.empty():
                print(f'Depth frame: {depth.width()}x{depth.height()}, index:{depth.frame_index()}')
            
            if not depth_queue.full():
                depth_queue.put_nowait(depth.to_numpy().copy())
        else:
            print("No depth image")
        color = frame_set.GetImage(percipio.SensorType.COLOR)
        if color.IsValid():
            if color_queue.empty():
                print(f'Color frame: {color.width()}x{color.height()}, index:{color.frame_index()}')
            
            if not color_queue.full():
                color_queue.put_nowait(color.to_numpy().copy())
    except Exception as e:
        print(f"Frame callback error: {str(e)}")
        
def main():
    try:
        # 初始化相机工具
        percipio.CameraUtils.Init()
        
        # 发现相机设备
        devicelist = percipio.CameraUtils.DiscoverCameras()
        if not devicelist:
            print("no device found")
            return -1
        
        # 通过序列号获取相机
        camera = percipio.CameraFactory.GetCameraBySerialNumber(devicelist[0].serial_number)
        
        # 连接相机
        status = camera.Connect()
        if status.IsSuccess():
            print("connect success")
        else:
            print("connect failed")
            return -1
        
        # 启用深度传感器
        status = camera.SetSensorEnabled(percipio.SensorType.DEPTH, True)
        if not status:
            print(f"enable depth sensor err: {status.message()}")
            return -1

        # 启用彩色传感器
        status = camera.SetSensorEnabled(percipio.SensorType.COLOR, True)
        if not status:
            print(f"enable color sensor err: {status.message()}")
            return -1

        # 启用深度到彩色的映射
        status = camera.SetMapDepthToColorEnabled(True)
        if not status:
            print(f"enable depth to color mapping err: {status.message()}")

        # 注册回调函数
        camera.RegisterFrameSetCallback(frame_callback)
        
        # 开始采集
        if not camera.StartCapture():
            print("Failed to start capture")
            return -1
            
        # 创建深度图像显示窗口
        cv2.namedWindow("Depth", cv2.WINDOW_NORMAL)
        cv2.namedWindow("Color", cv2.WINDOW_NORMAL)
            
        try:
            while True:
                try:
                    depth_frame = depth_queue.get_nowait()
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
                    cv2.imshow("color", color_frame)
                except queue.Empty:
                    pass
                
                if cv2.waitKey(1) & 0xFF == ord('q'):
                    break
        finally:
            cv2.destroyAllWindows()
            camera.StopCapture()
            camera.Disconnect()
            
    except Exception as e:
        print(f"Main error: {str(e)}")
        import traceback
        traceback.print_exc()
    
    # 停止采集
    camera.StopCapture()
    camera.Disconnect()
    print("Camera disconnected")
    
    
    
if __name__=='__main__':
    main()