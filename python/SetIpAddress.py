import os
import sys
import numpy as np
import ty_env
from TyLibrary.TyCameraPy import *


'''
In this sample, we provide 2 ways to set camera IP address.
Both of them works in the same way underneath, the difference is just the type of the first parameter.
Note: you can only set IP address before connecting to the camera, else setting IP will fail.
In other words, you should set IP address when the camera is closed.
'''
def main():
    try:
        percipio.CameraUtils.Init()
        cameras = percipio.CameraUtils.DiscoverCameras()
        
        if len(cameras) == 0:
            print('No cameras found!')
            return  # 直接返回退出


        # Way 1: set by MAC address
        status = percipio.CameraUtils.SetIpAddress("06:26:69:BD:FC:24", "192.168.2.20", "255.255.255.0", "192.168.2.1")
        if not status:
                    print("Failed to set ip address: ", status.message())
                    return
        else:
            print('Set IP address success :)')
       
        # Way 2: set by camera info retrieved from DiscoverCameras
        for item in cameras:
            if item.serial_number == '207000148636':
                status = percipio.CameraUtils.SetIpAddress(item, "192.168.2.21", "255.255.255.0", "192.168.2.1")
                if not status:
                    print("Failed to set ip address: ", status.message())
                    return
                else:
                    print('Set IP address success :)')

    except Exception as e:
        print(f"Main error: {str(e)}")
        import traceback
        traceback.print_exc()

if __name__=='__main__':
    main()