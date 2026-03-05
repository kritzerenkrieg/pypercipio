import os
import sys

# Add parent dir to path to find ty_env module
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', 'env'))
import ty_env

from TyLibrary.TyCameraPy import *

def main():
  percipio.CameraUtils.Init()
  cameras = percipio.CameraUtils.DiscoverCameras()
        
  if len(cameras) == 0:
    print('No cameras found!')
    return  # 直接返回退出

  col1_width = 50
  col2_width = 100
  for item in cameras:
    print(f"{'item.interface_info.interface_type':<{col1_width}}{int(item.interface_info.interface_type):<{col2_width}}")
    print(f"{'item.interface_info.name':<{col1_width}}{item.interface_info.name:<{col2_width}}")
    print(f"{'item.interface_info.id':<{col1_width}}{item.interface_info.id:<{col2_width}}")
    print(f"{'item.interface_info.network_info.mac':<{col1_width}}{item.interface_info.network_info.mac:<{col2_width}}")
    print(f"{'item.interface_info.network_info.ip':<{col1_width}}{item.interface_info.network_info.ip:<{col2_width}}")
    print(f"{'item.interface_info.network_info.netmask':<{col1_width}}{item.interface_info.network_info.netmask:<{col2_width}}")
    print(f"{'item.interface_info.network_info.gateway':<{col1_width}}{item.interface_info.network_info.gateway:<{col2_width}}")
    print(f"{'item.interface_info.network_info.broadcast':<{col1_width}}{item.interface_info.network_info.broadcast:<{col2_width}}")
    print(f"{'item.network_info.mac':<{col1_width}}{item.network_info.mac:<{col2_width}}")
    print(f"{'item.network_info.ip':<{col1_width}}{item.network_info.ip:<{col2_width}}")
    print(f"{'item.network_info.netmask':<{col1_width}}{item.network_info.netmask:<{col2_width}}")
    print(f"{'item.network_info.gateway':<{col1_width}}{item.network_info.gateway:<{col2_width}}")
    print(f"{'item.network_info.broadcast':<{col1_width}}{item.network_info.broadcast:<{col2_width}}")
    print(f"{'item.usb_info.bus':<{col1_width}}{item.usb_info.bus:<{col2_width}}")
    print(f"{'item.usb_info.address':<{col1_width}}{item.usb_info.address:<{col2_width}}")
    print(f"{'item.serial_number':<{col1_width}}{item.serial_number:<{col2_width}}")
    print(f"{'item.name':<{col1_width}}{item.name:<{col2_width}}")
    print(f"{'item.model':<{col1_width}}{item.model:<{col2_width}}")
    print(f"{'item.vendor':<{col1_width}}{item.vendor:<{col2_width}}")
    print(f"{'item.firmware_version':<{col1_width}}{item.firmware_version:<{col2_width}}\n")
    
if __name__=='__main__':
    main()