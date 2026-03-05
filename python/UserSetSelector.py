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
    
    # 通过序列号获取相机
    camera = percipio.CameraFactory.GetCameraBySerialNumber(devicelist[0].serial_number)
    
    # 连接相机
    status = camera.Connect()
    if status.IsSuccess():
        print("connect success")
    else:
        print("connect failed")
        return -1
    
    user_set_mgr = camera.GetUserSetManager()
    name, status = user_set_mgr.CurrentUserSet()
    print("Current user set: ", name)
    
    usets, status = user_set_mgr.GetAllUserSets()
    print("Available User Sets:")
    
    index = 0
    for uset in usets:
        print(f'index:{index},sid: {uset.sid}, name:{uset.name}')
        index+=1
    
    index_str = input("\nSelect a user set index: ")
    index = int(index_str)
    
    if index < len(usets):
        print(f"You selected: {usets[index].name}")
        status = user_set_mgr.LoadUserSet(usets[index].name)
        if status:
            print("Load success")
        else:
            print("Load fail")
    else:
        print("Invalid index.")

    camera.Disconnect()
    
if __name__=='__main__':
    main()