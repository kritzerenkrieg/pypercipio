import sys
import ty_env
from TyLibrary.TyCameraPy import *

def main():
    # 初始化相机工具
    percipio.CameraUtils.Init()
    
    # 发现相机设备
    devicelist = percipio.CameraUtils.DiscoverCameras()
    if not devicelist:
        print("no device found")
        return -1
        
    for device in devicelist:
        # 通过相机信息获取相机对象
        camera = percipio.CameraFactory.GetCameraByCameraInfo(device)
        
        # 连接相机
        status = camera.Connect()
        if not status.IsSuccess():
            print(f"Camera Connect error: {status.message()}")
            return -1
        
        # 获取相机信息
        camera_info = camera.GetCameraInfo()
        print(f"Camera Info: {camera_info}")
        
        # 断开连接
        camera.Disconnect()
        
if __name__ == "__main__":
    sys.exit(main())