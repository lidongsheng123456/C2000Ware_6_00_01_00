CAN Flash Programmer for F28003x, F28P65x 

The CAN flash programmer can be used to perform firmware updates via MCAN on the F28003x and F28P65x devices. 

The can_flash_programmer needs to be used with the can flash kernel project available in C2000Ware 
	- for F28003x device at {C2000Ware_root}/driverlib/f28003x/examples/flash. 
	- for F28P65x device at {C2000Ware_root}/driverlib/f28p65x/examples/c28x_dual/flash_kernel.

The CAN flash programmer is compatible with the PEAK PCAN-USB Pro FD. The device drivers for this
device need to be installed first before the can_flash_programmer can be run on the PEAK device. 

Usage of the CAN flash programmer is as follows: 

can_flash_programmer.exe -d f28003x -k <kernel hex file name> -a <firmware hex file name> 

The kernel hex file and firmware hex file can be generated via the hex2000 utility. This file format 
can even be generated as part of the Code Composer Studio build process by adding a post-build step
with the following options: 

"${CG_TOOL_HEX}" "${BuildArtifactFileName}" -boot -sci8 -a -o "${BuildArtifactFileBaseName}.txt"

The device needs to be set to MCAN Boot before running this command. The CAN flash programmer 
will send the kernel file to the device, pause for a few seconds, and then send over the 
application file. The can_flash_programmer can be closed once the application transfer has finished. 
