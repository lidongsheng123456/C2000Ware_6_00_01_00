//###########################################################################
// FILE:   f021_DownloadImage.h
// TITLE:  Download Image function required for CAN flash programmer.
//
// This function is used to communicate and download with the device.  Code 
// will be broken up into words (16-bit messages) and sent using the PEAK CAN
// API for writing messages.
//###########################################################################
// $TI Release: $
// $Release Date: $
//###########################################################################

#include <windows.h>

#ifndef __F021_DOWNLOADIMAGE__
#define __F021_DOWNLOADIMAGE__

int f021_CANFD_DownloadImage(void);
int sleep_time = 100;


#endif
