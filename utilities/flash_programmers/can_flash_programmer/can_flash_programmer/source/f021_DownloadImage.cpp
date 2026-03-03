//###########################################################################
// FILE:   f021_DownloadImage.cpp
// TITLE:  Download Image function required for CAN flash programmer.
//
// This function is used to communicate and download with the device.  Code 
// will be broken up into words (16-bit messages) and sent using the PEAK CAN
// API for writing messages.
//###########################################################################
// $TI Release: $
// $Release Date: $
//###########################################################################

#include "../include/f021_DownloadImage.h"

#include "stdafx.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#pragma once
#include <conio.h>
#include <windows.h>
#include <dos.h>

// Headers required for PCAN API
#include "../include/PCANBasic.h"

//
// Defines
// 
#define kernel
#define appln
#define f28p65x_test
TPCANBitrateFD bitrate;
extern int sleep_time;

//*****************************************************************************
//
// Helpful macros for generating output depending upon verbose and quiet flags.
//
//*****************************************************************************
#define VERBOSEPRINT(...) if(g_bVerbose) { _tprintf(__VA_ARGS__); }
#define QUIETPRINT(...) if(!g_bQuiet) { _tprintf(__VA_ARGS__); }

//*****************************************************************************
//
// Globals whose values are set or overridden via command line parameters.
//
//*****************************************************************************
extern bool g_bVerbose;
extern bool g_bQuiet;
extern bool g_bWaitOnExit;
extern wchar_t* g_pszAppFile;
extern wchar_t* g_pszKernelFile;
extern wchar_t* g_pszDeviceName;

//*****************************************************************************
//
// Download an image to the the device identified by the passed handle.  The
// image to be downloaded and other parameters related to the operation are
// controlled by command line parameters via global variables.
//
// Returns 0 on success or a positive error return code on failure.
//
//*****************************************************************************
int
f021_CANFD_DownloadImage(void)
{
	FILE* Kfh;
	FILE* Afh;

	unsigned int rcvData = 0;
	unsigned int rcvDataH = 0;
	int txCount = 0;

	unsigned int fileStatus;
	DWORD dwRead;
	errno_t error;
	DWORD dwWritten;
	unsigned char sendData[70]; //extra space so that the stack around the array does not get corrupted 

	QUIETPRINT(_T("Downloading %s to device...\n"), g_pszAppFile);

	//
	// Does the input file exist?
	//
	// Opens the Flash Kernel File

	error = _wfopen_s(&Kfh, g_pszKernelFile, _T("rb"));
	if (!Kfh)
	{
		QUIETPRINT(_T("Unable to open Kernel file %s. Does it exist?\n"), g_pszKernelFile);
		return(10);
	}

	//Opens the application file

	error = _wfopen_s(&Afh, g_pszAppFile, L"rb");
	if (!Afh)
	{
		QUIETPRINT(_T("Unable to open Application file %s. Does it exist?\n"), g_pszAppFile);
		return(10);
	}

	//Both Kernel, Application and USB/CAN dongle are ready

	// Set up CAN message buffer to transmit 64 bytes at a time 
	TPCANStatus gStatus;
	tagTPCANMsgFD MessageBuffer;
	MessageBuffer.MSGTYPE = PCAN_MESSAGE_STANDARD|PCAN_MESSAGE_FD|PCAN_MESSAGE_BRS;
	MessageBuffer.ID = 0x1;
	MessageBuffer.DLC = 0xF; //64 bytes

	// Count Variables
	int counter;
	int i = 0;

#ifdef kernel
	//Find the start of the kernel data
	getc(Kfh);
	getc(Kfh);
	getc(Kfh);

	//copy kernel from file to buffer
	for (counter = 0; counter < 64; counter++)
	{
		fileStatus = fscanf_s(Kfh, "%x", &sendData[counter]);
		if(fileStatus != 1) break;
	}


	while (fileStatus == 1)
	{
		i++;
		
		//Copy buffer into CAN frame
		for (counter = 0; counter < 64; counter++)
		{
			MessageBuffer.DATA[counter] = sendData[counter];
		}
		
		//Send CAN frame to target
		gStatus = CAN_WriteFD(PCAN_USBBUS1, &MessageBuffer);

		//print bytes to console
		for (counter = 0; counter < 64; counter++)
		{
			QUIETPRINT(_T("\n%lx"), sendData[counter]);
		}
		
		if (gStatus != PCAN_ERROR_OK)
		{
			QUIETPRINT(_T("Error sending CAN frame?\n"), g_pszAppFile);
		}

		//copy next 64 bytes into buffer 
		for (counter = 0; counter < 64; counter++)
		{
			fileStatus = fscanf_s(Kfh, "%x", &sendData[counter]);
			if (fileStatus != 1) break;
		}
	}

	//send final CAN frame
	if (fileStatus != 1 && counter > 0)
	{
		//copy remaining part of kernel into the CAN frame
		int counter2;
		for (counter2 = 0; counter2 < counter; counter2++) 
		{
			MessageBuffer.DATA[counter2] = sendData[counter2];
		}
		//pad the rest of the buffer with 0
		for (counter2 = counter; counter2 < 64; counter2++)
		{
			MessageBuffer.DATA[counter2] = 0;
		}
		//send CAN frame
		gStatus = CAN_WriteFD(PCAN_USBBUS1, &MessageBuffer);
		//print bytes to screen
		for (counter2 = 0; counter2 < counter; counter2++)
		{
			QUIETPRINT(_T("\n%lx"), sendData[counter2]);
		}
		if (gStatus != PCAN_ERROR_OK)
		{
			QUIETPRINT(_T("Error sending CAN frame?\n"), g_pszAppFile);
		}

	}
	VERBOSEPRINT(_T("\nKernel Loaded"));

	Sleep(5000);

	VERBOSEPRINT(_T("\nDone Waiting for kernel boot..."));

#endif

#ifdef appln
	//Find the start of the application data
	txCount = 0;
	getc(Afh);
	getc(Afh);
	getc(Afh);

	//copy 64 bytes of the image into a buffer
	for (counter = 0; counter < 64; counter++)
	{
		fileStatus = fscanf_s(Afh, "%x", &sendData[counter]);
		if (fileStatus != 1) break;
	}

    i = 0;
	while (fileStatus == 1)
	{
		i++;

		//Copy buffer into CAN frame
		for (counter = 0; counter < 64; counter++)
		{
			MessageBuffer.DATA[counter] = sendData[counter];
		}
		//send the CAN frame
		gStatus = CAN_WriteFD(PCAN_USBBUS1, &MessageBuffer);
		
		//write bytes onto the console 
		for (counter = 0; counter < 64; counter++)
		{
			QUIETPRINT(_T("\n%lx"), sendData[counter]);
		}
		if (gStatus != PCAN_ERROR_OK)
		{
			QUIETPRINT(_T("Error sending CAN frame?\n"), g_pszAppFile);
		}

		//copy next 64 bytes into buffer 
		for (counter = 0; counter < 64; counter++)
		{
			fileStatus = fscanf_s(Afh, "%x", &sendData[counter]);
			if (fileStatus != 1) break;
		}

		Sleep(sleep_time); // Flash API needs time to write a block in 

	}

	// send final CAN frame
	if (fileStatus != 1 && counter > 0)
	{
		int counter2;
		for (counter2 = 0; counter2 < counter; counter2++)
		{
			MessageBuffer.DATA[counter2] = sendData[counter2];
		}
		for (counter2 = counter; counter2 < 64; counter2++)
		{
			MessageBuffer.DATA[counter2] = 0;
		}
		gStatus = CAN_WriteFD(PCAN_USBBUS1, &MessageBuffer);
		for (counter2 = 0; counter2 < counter; counter2++)
		{
			QUIETPRINT(_T("\n%lx"), sendData[counter2]);
		}
		if (gStatus != PCAN_ERROR_OK)
		{
			QUIETPRINT(_T("Error sending CAN frame?\n"), g_pszAppFile);
		}

	}
	VERBOSEPRINT(_T("\nApplication Load Completed"));
#endif

	return 0;
}
