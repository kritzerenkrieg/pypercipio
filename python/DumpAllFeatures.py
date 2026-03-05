import sys
import ty_env
from TyLibrary.TyCameraPy import *

def main():
    # 初始化相机工具
    percipio.CameraUtils.Init()

    print("percipio.CameraUtils.Init done!")
    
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
    
    # 获取所有特性
    features, status = camera.GetAllFeatures()
    if status.IsSuccess():
        for feature in features:
            feat_name = feature.GetName()
            feat_type = feature.GetType()
            access_mode, status = feature.GetAccessMode()
            print(f'{feat_name}: {feat_type}, {access_mode}')
    
    # 断开连接
    camera.Disconnect()

if __name__ == "__main__":
    sys.exit(main())