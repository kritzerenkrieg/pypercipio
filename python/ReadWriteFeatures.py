import sys
import ty_env
from TyLibrary.TyCameraPy import *

def get_texture_balance_white_auto(camera):
    feature, ret = camera.GetFeature("Texture/BalanceWhiteAuto")
    if ret.IsSuccess():
        print(feature.GetType())
        print(feature.GetName())
        
        value, ret = feature.GetValue()
        if ret.IsSuccess():
            print(value)  # 假设有对应的print_value函数
            
            access_mode, status = feature.GetAccessMode()
            if access_mode == percipio.AccessMode.ReadWritable or access_mode == percipio.AccessMode.Writable:
                ret = feature.SetValue(percipio.Value(True, percipio.BOOL))
                if not ret.IsSuccess():
                    print("SetValue failed")
                
                brvalue, ret = feature.GetValue()
                

def get_depth_scale_unit(camera):
    feature, ret = camera.GetFeature("DepthScaleUnit")
    if ret.IsSuccess():
        print(feature.GetType())
        print(feature.GetName())
        
        value_range, ret = feature.GetFloatRange()
        if ret.IsSuccess():
            print(f"{value_range.minValue}:{value_range.step}:{value_range.maxValue}")

def get_texture_binning_vertical(camera):
    print('@@@@@@@@@@@@@@@@@@@@@@@@@')
    feature, ret = camera.GetFeature("Texture/BinningHorizontal")
    if ret.IsSuccess():
        enum_items, ret = feature.GetEnumItems()
        if ret.IsSuccess():
            for enum_item in enum_items:
                print(enum_item.name)
                print(enum_item.value)
    else:
        print(ret)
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
    
    # 调用各个功能函数
    get_texture_balance_white_auto(camera)
    get_depth_scale_unit(camera)
    get_texture_binning_vertical(camera)
    
    # 断开连接
    camera.Disconnect()
    return 0

if __name__ == "__main__":
    main()