//###########################################################################
// FILE:   f05_DownloadImage.h
// TITLE:  Download Image function required for CAN flash programmer.
//
// This function is used to communicate and download with the device.  Code 
// will be broken up into words (16-bit messages) and sent using the PEAK CAN
// API for writing messages.
//###########################################################################
// $TI Release: $
// $Release Date: $
//###########################################################################

#ifndef __F05_DOWNLOADIMAGE__
#define __F05_DOWNLOADIMAGE__

int f05_DownloadImage(void);

#endif
