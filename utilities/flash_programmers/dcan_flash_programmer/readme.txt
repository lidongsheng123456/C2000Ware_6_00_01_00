DCAN Flash Programmer for F28003x and F28P65x 

The DCAN flash programmer can be used to perform firmware updates via DCAN on the F28003x and F28P65x devices. 

The dcan_flash_programmer needs to be used with the dcan flash kernel project available in C2000Ware. 
The project for the F28003x device can be found at {C2000Ware_root}/driverlib/f28003x/examples/flash. 
The project for the F28P65x device can be found at {C2000Ware_root}/driverlib/f28p65x/c28x_dual/flash_kernel.

The DCAN flash programmer is compatible with the PEAK PCAN-USB Pro FD. The device drivers for this
device need to be installed first before the dcan_flash_programmer can be run on the PEAK device. 
Note: While this project is for DCAN usage, the functions use the PEAK PCAN-USB Pro FD API functions
for channel communication.

Usage of the DCAN flash programmer is as follows: 

dcan_flash_programmer.exe -d <device name> -k <kernel hex file name> -a <firmware hex file name> 

Note: Device names should be entered as either f28003x or f28p65x.

The kernel hex file and firmware hex file can be generated via the hex2000 utility. This file format 
can even be generated as part of the Code Composer Studio build process by adding a post-build step
with the following options: 

"${CG_TOOL_HEX}" "${BuildArtifactFileName}" -boot -sci8 -a -o "${BuildArtifactFileBaseName}.txt"

The device needs to be set to DCAN Boot before running this command. The DCAN flash programmer 
will send the kernel file to the device, pause for a few seconds, and then send over the 
application file. The dcan_flash_programmer can be closed once the application transfer has finished. 
