//###########################################################################
// FILE:   serial_flash_programmer.cpp
// TITLE:  Serial Flash Programmer for firmware upgrades through SCI (host).
//
// This is demonstration code for use with the Texas Instruments Serial
// Flash Programmer. It reads data in the boot loader format from an input file,
// then sends that data to the microcontroller using a COM port. 
//###########################################################################
// $Copyright:
// Copyright (C) 2022 Texas Instruments Incorporated - http://www.ti.com
//
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions 
// are met:
// 
//   Redistributions of source code must retain the above copyright 
//   notice, this list of conditions and the following disclaimer.
// 
//   Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the 
//   documentation and/or other materials provided with the   
//   distribution.
// 
//   Neither the name of Texas Instruments Incorporated nor the names of
//   its contributors may be used to endorse or promote products derived
//   from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// $
//###########################################################################

#include "stdafx.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

#include "include/f05_DownloadImage.h"
#include "include/f021_DownloadImage.h"
#include "include/f021_DownloadKernel.h"
#include "include/f021_SendMessage.h"

//Prototypes
void ExitApp(int iRetcode);
void PrintWelcome(void);
void ShowHelp(void);
int ParseCommandLine(int argc, wchar_t* argv[]);
void setDeviceName(void);
void setEraseSector(unsigned int CPU, uint32_t Sector);
void checkErrors(void);
void getStatus(void);
void printErrorStatus(uint16_t status);
void printFlashAPIError(uint16_t error);
// formatting memory address output. Bug fix where 0x80000 would be shown as 80.
uint32_t formatMemAddr(uint16_t firstHalf, uint16_t secondHalf);
extern void autobaudLock(void);
extern int f021_DownloadImage(void);
extern int f05_DownloadImage(void);
extern int f021_DownloadKernel(wchar_t* kernel);
extern int f021_DownloadKernel_F2838x_CPU2_CM(wchar_t* kernel);
extern uint32_t constructPacket(uint8_t* packet, uint16_t command, uint16_t length, uint8_t* data);
extern int f021_SendPacket(uint8_t* packet, uint32_t length);
extern int receiveACK(void);
extern uint16_t getPacket(uint16_t* length, uint16_t* data);
extern uint16_t getPacketCM(uint16_t* length, uint16_t* data);
extern uint16_t getWord(void);

#pragma once
#include <conio.h>
#include <windows.h>
#include <dos.h>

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
bool g_bVerbose = false;
bool g_bQuiet = false;
bool g_bOverwrite = false;
bool g_bUpload = false;
bool g_bClear = false;
bool g_bBinary = false;
bool g_bWaitOnExit = false;
bool g_bReset = false;
bool g_bSwitchMode = false;
//
//Device name
//
bool g_bf2802x = false;
bool g_bf2803x = false;
bool g_bf2805x = false;
bool g_bf2806x = false;
bool g_bf2833x = false;
bool g_bf2837xD = false;
bool g_bf2837xS = false;
bool g_bf2807x = false;
bool g_bf2838x = false;
bool g_bf28004x = false;
bool g_bf28002x = false;
bool g_bf28003x = false;
bool g_bf280013x = false;
bool g_bf280015x = false;
bool g_bf28p65x = false;
bool g_bf28p55x = false;
bool g_bf28e12x = false;

//
//type of Flash that will be used
//
bool g_bf021 = false;  //Kernel B, byte-by-byte checksum using status-packets.
bool g_bf05 = false;  //Kernel A, byte-by-byte checksum, no status-packet.

//
// Device Firmware Update function
//
bool g_bDFU = false;
bool g_bDFU1 = false;
bool g_bDFU2 = false;
bool g_bDFUCM = false;
bool g_bDualCore = false;
bool g_bDFU_branch = false;

//
//Erase function
//
bool g_bErase1 = false;
bool g_bErase2 = false;
bool g_bEraseCM = false;
uint32_t gu32_SectorMask = 0xFFFFFFFF;
uint32_t gu32_SectorMask2 = 0xFFFFFFFF;
uint32_t gu32_EraseSectors1 = 0U; //CPU1 going to send this twice. each bit represents a Sector
uint32_t gu32_EraseSectors2 = 0U; //CPU2 going to send this twice. each bit represents a Sector
uint32_t gu32_EraseSectorsCM = 0U; // CM going to send this twice. each bit represents a Sector
uint32_t gu32_EraseSectorsF280013x = 0U; //CPU1 going to send this twice. each bit represents a Sector, applicable for F280013x, F280015x, F28P65x, F28P55x and F28E12x Sectors 32-127
uint32_t gu32_BankSelection[1] = { 0xFFFFFFFF };

//
//Function from the command line
//
uint32_t gu32_Function = 0U;
uint16_t gu16_Command = 0U;

//
//Unlock variables
//
bool g_bUnlock = false;
bool g_bUnlockZ1 = false;
bool g_bUnlockZ2 = false;
uint32_t gu32_Z1Password[4] = { 0xFFFFFFFF };
uint32_t gu32_Z2Password[4] = { 0xFFFFFFFF };

//
//String names
//
wchar_t* g_pszAppFile = NULL;
wchar_t* g_pszAppFile2 = NULL;
wchar_t* g_pszKernelFile = NULL;
wchar_t* g_pszKernelFile2 = NULL;
wchar_t* g_pszAppFileCM = NULL;
wchar_t* g_pszKernelFileCM = NULL;
wchar_t* g_pszComPort = NULL;
wchar_t* g_pszBaudRate;
wchar_t* g_pszDeviceName = NULL;
wchar_t* g_pszAppFlashBanksAndSectors = NULL;

//
//COM Port stuff
//
HANDLE file;
DCB port;

//
// Defines
//
#define DFU_CPU1					0x0100
#define DFU_CPU2					0x0200
#define ERASE_CPU1					0x0300
#define ERASE_CPU2					0x0400
#define VERIFY_CPU1					0x0500
#define VERIFY_CPU2					0x0600
#define LIVE_DFU_CPU1               0x0700
#define CPU1_UNLOCK_Z1				0x000A
#define CPU1_UNLOCK_Z2				0x000B
#define CPU2_UNLOCK_Z1				0x000C
#define CPU2_UNLOCK_Z2				0x000D
#define RUN_CPU1					0x000E
#define RESET_CPU1					0x000F
#define RUN_CPU1_BOOT_CPU2			0x0004
#define RESET_CPU1_BOOT_CPU2        0x0007
#define RUN_CPU2					0x0010
#define RESET_CPU2					0x0020
#define RUN_CPU1_LOAD_CM            0x0030
#define RESET_CPU1_LOAD_CM          0x0040
#define DFU_CM                      0x0050
#define ERASE_CM                    0x0060
#define VERIFY_CM                   0x0070
#define CM_UNLOCK_Z1                0x0080
#define CM_UNLOCK_Z2                0x0090
#define RUN_CM                      0x00A0
#define RESET_CM                    0x00B0 
#define BANK_SELECT                 0x00C0

#define NO_COMMAND_ERROR			0x1000
#define BLANK_ERROR					0x2000
#define VERIFY_ERROR				0x3000
#define PROGRAM_ERROR				0x4000
#define COMMAND_ERROR				0x5000
#define UNLOCK_ERROR				0x6000

#define INCORRECT_DATA_BUFFER_LENGTH         0x7000
#define INCORRECT_ECC_BUFFER_LENGTH          0x8000
#define DATA_ECC_BUFFER_LENGTH_MISMATCH      0x9000
#define FLASH_REGS_NOT_WRITABLE              0xA000
#define FEATURE_NOT_AVAILABLE                0xB000
#define INVALID_ADDRESS                      0xC000
#define INVALID_CPUID                        0xD000
#define FAILURE                              0xE000
#define NOT_RECOGNIZED                       0xF000

#define kernel

//*****************************************************************************
//
// The main entry point of the DFU programmer example application.
//
//*****************************************************************************
int
_tmain(int argc, TCHAR* argv[])
{
	int iExitCode = 0;

	//
	// Parse the command line parameters, print the welcome banner and
	// tell the user about any errors they made.
	//
	ParseCommandLine(argc, argv);
	if (g_pszKernelFile2 && g_pszAppFile2) {
		g_bDualCore = TRUE;
	}

	//
	//Open the comm port.
	//
	int iRetCode = 0;
	TCHAR baudString[32];
	TCHAR comString[32];

	//Append to COM port name
	_stprintf(comString, _T("\\\\.\\%s"), g_pszComPort);
	file = CreateFile((LPCWSTR)comString,
		GENERIC_READ | GENERIC_WRITE,
		0,
		NULL,
		OPEN_EXISTING,
		0,
		NULL);

	//Check if COM port opened correctly
	if (INVALID_HANDLE_VALUE == file) {
		QUIETPRINT(_T("Unable to open COM port %s...does someone else have it open?\n"), g_pszComPort);
		ExitApp(1);
	}

	//Append baudrate to config string
	_stprintf(baudString, _T("%s,n,8,1"), g_pszBaudRate);

	// get the current DCB
	memset(&port, 0, sizeof(port));
	port.DCBlength = sizeof(port);
	iRetCode = GetCommState(file, &port);
	if (iRetCode)
	{
		QUIETPRINT(_T("getting comm state \n"));
	}
	else
	{
		QUIETPRINT(_T("Problem Getting Comm State \n"));
		ExitApp(iExitCode);
	}


	iRetCode = BuildCommDCB((LPCTSTR)baudString, &port);
	if (iRetCode)
	{
		QUIETPRINT(_T("building comm DCB\n"));
	}
	else
	{
		QUIETPRINT(_T("Problem Building DCB...are your parameters correct? \n"));
		ExitApp(iExitCode);
	}

	iRetCode = SetCommState(file, &port);
	if (iRetCode)
	{
		QUIETPRINT(_T("adjusting port settings\n"));
	}
	else
	{
		QUIETPRINT(_T("Problem setting port configuration \n"));
		ExitApp(iExitCode);
	}

	uint8_t* packet = (uint8_t*)malloc(100);
	uint32_t packetLength;

	/***********************************************************************/
	if (g_bf021 == true && (g_bf28002x == true || g_bf28003x == true || g_bf280013x == true || g_bf280015x == true)) //F021
	{
		//
		// Download the Kernel
		//
#ifdef kernel
		_tprintf(_T("\ncalling f021_DownloadKernel CPU1 Kernel\n"));
		iRetCode = f021_DownloadKernel(g_pszKernelFile);
#endif

		// added for delay (diff repo/curr copy).
		Sleep(6);

		//
		// COM port is open
		//
		// Do AutoBaud
		VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
		autobaudLock();

		bool done = false;
		bool cpu1 = true;
		bool cpu2 = false;
		uint16_t command = 0;
		uint16_t status = 0;
		uint16_t data[10];
		uint16_t length = 0;
		string sector;
		uint32_t bank;
		uint32_t branchAddress = 0;
		while (!done)
		{
			_tprintf(_T("\nWhat operation do you want to perform?\n"));
			_tprintf(_T("\t 1-DFU CPU1\n"));
			_tprintf(_T("\t 2-Erase CPU1\n"));
			_tprintf(_T("\t 3-Verify CPU1\n"));
			_tprintf(_T("\t 4-Unlock CPU1 Zone 1\n"));
			_tprintf(_T("\t 5-Unlock CPU1 Zone 2\n"));
			_tprintf(_T("\t 6-Run CPU1\n"));
			_tprintf(_T("\t 7-Reset CPU1\n"));
			if (g_bf28002x == true || g_bf28003x == true)
			{
				_tprintf(_T("\t 8-Live DFU\n"));
			}
			_tprintf(_T("\t 0-DONE\n"));
			uint32_t answer;
			cin >> dec >> answer;

			switch (answer)
			{
				//------------------------------------DFU_CPU1------------------------------//
			case 1:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != DFU_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------ERASE_CPU1------------------------------//
			case 2:
				gu32_EraseSectors1 = 0;
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				if (g_bf28003x == true) {
					_tprintf(_T("Please input the number [0, 1, 2] of the bank which you want to erase.\n"));
					cin >> bank;
					if (bank > 2 || bank < 0) {
						_tprintf(_T("Please enter a valid bank number.\n"));
						break;
					}
				}
				_tprintf(_T("Please input which Sectors (number of the sector) you want to erase for CPU1. Type '*' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("*") && sector.compare(0, 3, "ALL"))
				{
					char* sectorChar = new char[sector.length() + 1];
					strcpy(sectorChar, sector.c_str());
					unsigned int sectorNumber = atoi(sectorChar);
					setEraseSector(1U, sectorNumber);
					delete[] sectorChar;
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectors1 = 0xFFFFFFFF & gu32_SectorMask;
				}
				if (g_bf28003x == true) {
					bank = bank << 16;
					//There will never be more than 16 sectors per bank for F28003x, so the upper 16 bits will be the bank number
					gu32_EraseSectors1 = bank | gu32_EraseSectors1;
				}
				if (g_bf280013x == true || g_bf280015x == true)
				{
					uint32_t gu32_EraseSectors[2] = { 0xFFFFFFFF };
					gu32_EraseSectors[0] = gu32_EraseSectors1;
					gu32_EraseSectors[1] = gu32_EraseSectorsF280013x;
					packetLength = constructPacket(packet, ERASE_CPU1, 8, (uint8_t*)&gu32_EraseSectors);
				}
				else {
					packetLength = constructPacket(packet, ERASE_CPU1, 4, (uint8_t*)&gu32_EraseSectors1);
				}

				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				command = getPacket(&length, data);
				if (command != ERASE_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU1------------------------------//
			case 3:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z1------------------------------//
			case 4:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z2------------------------------//
			case 5:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------RUN_CPU1----------------------------------//
			case 6:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU1---------------------------------//
			case 7:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;
				//------------------------------------LIVE_DFU_CPU1---------------------------------//
			case 8:

				//
				// Ensure that an application is specified in the command arguments
				//
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1!" << endl;
					break;
				}

				packetLength = constructPacket(packet, (uint16_t)LIVE_DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));

				Sleep(500);

				//
				// Send command to device
				//
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(500);

				//
				// Load specified file to device
				//
				iRetCode = f021_DownloadImage(g_pszAppFile);
				break;

				//------------------------------------DONE-----------------------------------------//
			case 0:
				done = true;
				cout << "Exiting the Application." << endl;
				break;

				//------------------------------------DEFAULT-------------------------------------//
			default:
				done = true;
				cout << "Exiting the Application." << endl;
				break;
			}
		}

	}
	if (g_bf021 == true && (g_bf2838x == true)) //F021
	{
		//
		// Download the Kernel
		//
#ifdef kernel
		_tprintf(_T("\ncalling f021_DownloadKernel CPU1 Kernel\n"));
		iRetCode = f021_DownloadKernel(g_pszKernelFile);
#endif 

		// added for delay (diff repo/curr copy).
		Sleep(6);

		//
		// COM port is open
		//
		// Do AutoBaud
		VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
		autobaudLock();

		bool done = false;
		bool cpu1 = true;
		bool cpu2 = false;
		bool cm = false;
		uint16_t command = 0;
		uint16_t status = 0;
		uint16_t data[10];
		uint16_t length = 0;
		string sector;
		uint32_t branchAddress = 0;
		while (!done)
		{
			_tprintf(_T("\nWhat operation do you want to perform?\n"));
			_tprintf(_T("\t 1-DFU CPU1\n"));
			_tprintf(_T("\t 2-DFU CPU2\n"));
			_tprintf(_T("\t 3-DFU CM\n"));
			_tprintf(_T("\t 4-Erase CPU1\n"));
			_tprintf(_T("\t 5-Erase CPU2\n"));
			_tprintf(_T("\t 6-Erase CM\n"));
			_tprintf(_T("\t 7-Verify CPU1\n"));
			_tprintf(_T("\t 8-Verify CPU2\n"));
			_tprintf(_T("\t 9-Verify CM\n"));
			_tprintf(_T("\t10-Unlock CPU1 Zone 1\n"));
			_tprintf(_T("\t11-Unlock CPU1 Zone 2\n"));
			_tprintf(_T("\t12-Unlock CPU2 Zone 1\n"));
			_tprintf(_T("\t13-Unlock CPU2 Zone 2\n"));
			_tprintf(_T("\t14-CM Unlock Zone 1\n"));
			_tprintf(_T("\t15-CM Unlock Zone 2\n"));
			_tprintf(_T("\t16-Run CPU1\n"));
			_tprintf(_T("\t17-Reset CPU1\n"));
			_tprintf(_T("\t18-Run CPU1 and Boot CPU2\n"));
			_tprintf(_T("\t19-Reset CPU1 and Boot CPU2\n"));
			_tprintf(_T("\t20-Run CPU2\n"));
			_tprintf(_T("\t21-Reset CPU2\n"));
			_tprintf(_T("\t22-Run CPU1 and Load CM\n"));
			_tprintf(_T("\t23-Reset CPU1 and Load CM\n"));
			_tprintf(_T("\t24-Run CM\n"));
			_tprintf(_T("\t25-Reset CM\n"));
			_tprintf(_T("\t 0-DONE\n"));
			uint32_t answer;
			cin >> dec >> answer;

			switch (answer)
			{
				//------------------------------------DFU_CPU1------------------------------//
			case 1:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != DFU_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------DFU_CPU2------------------------------//
			case 2:
				if (!g_pszAppFile2)
				{
					cout << "ERROR: No flash application specified for CPU2 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile2);

				command = getPacket(&length, data);
				if (command != DFU_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------DFU_CM--------------------------------//
			case 3:
				if (!g_pszAppFileCM)
				{
					cout << "ERROR: No flash application specified for CM Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cm == false)
				{
					cout << "ERROR: You must Boot_CM before performing any operations on CM!" << endl;
					break;
				}
				g_bDFUCM = true;
				packetLength = constructPacket(packet, (uint16_t)DFU_CM, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFileCM);

				command = getPacketCM(&length, data);
				if (command != DFU_CM)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------ERASE_CPU1------------------------------//
			case 4:
				gu32_EraseSectors1 = 0;
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				_tprintf(_T("Please input which Sectors (number of the sector) you want to erase for CPU1. Type '*' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("*") && sector.compare(0, 3, "ALL"))
				{
					char* sectorChar = new char[sector.length() + 1];
					strcpy(sectorChar, sector.c_str());
					unsigned int sectorNumber = atoi(sectorChar);
					setEraseSector(1U, sectorNumber);
					delete[] sectorChar;
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectors1 = 0xFFFFFFFF & gu32_SectorMask;
				}
				packetLength = constructPacket(packet, ERASE_CPU1, 4, (uint8_t*)&gu32_EraseSectors1);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK	

				command = getPacket(&length, data);
				if (command != ERASE_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------ERASE_CPU2------------------------------//
			case 5:
				gu32_EraseSectors2 = 0;
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("Please input which Sectors (number of the sector) you want to erase for CPU1. Type '*' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("*") && sector.compare(0, 3, "ALL"))
				{
					char* sectorChar = new char[sector.length() + 1];
					strcpy(sectorChar, sector.c_str());
					unsigned int sectorNumber = atoi(sectorChar);
					setEraseSector(2U, sectorNumber);
					delete[] sectorChar;
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectors2 = 0xFFFFFFFF & gu32_SectorMask;
				}
				packetLength = constructPacket(packet, ERASE_CPU2, 4, (uint8_t*)&gu32_EraseSectors2);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK	

				command = getPacket(&length, data);
				if (command != ERASE_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------ERASE_CM------------------------------//
			case 6:
				gu32_EraseSectorsCM = 0;
				if (cm == false)
				{
					cout << "ERROR: You must Boot_CM before performing any operations on CM!" << endl;
					break;
				}
				_tprintf(_T("Please input which Sectors (number of the sector) you want to erase for CPU1. Type '*' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("*") && sector.compare(0, 3, "ALL"))
				{
					char* sectorChar = new char[sector.length() + 1];
					strcpy(sectorChar, sector.c_str());
					unsigned int sectorNumber = atoi(sectorChar);
					setEraseSector(3U, sectorNumber);
					delete[] sectorChar;
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectorsCM = 0xFFFFFFFF & gu32_SectorMask;
				}
				packetLength = constructPacket(packet, ERASE_CM, 4, (uint8_t*)&gu32_EraseSectorsCM);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK	

				command = getPacketCM(&length, data);
				if (command != ERASE_CM)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU1------------------------------//
			case 7:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU2------------------------------//
			case 8:
				if (!g_pszAppFile2)
				{
					cout << "ERROR: No flash application specified for CPU2 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile2);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CM--------------------------------//
			case 9:
				if (!g_pszAppFileCM)
				{
					cout << "ERROR: No flash application specified for CM Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cm == false)
				{
					cout << "ERROR: You must Boot_CM before performing any operations on CM!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CM, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFileCM);

				command = getPacketCM(&length, data);
				if (command != VERIFY_CM)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z1------------------------------//
			case 10:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z2------------------------------//				
			case 11:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU2_Z1------------------------------//
			case 12:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU2_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU2_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU2_Z2------------------------------//				
			case 13:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU2_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU2_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CM_Z1------------------------------//
			case 14:
				if (cm == false)
				{
					cout << "ERROR: You must Boot_CM before performing any operations on CM!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CM_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacketCM(&length, data);
				if (command != CM_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CM_Z2------------------------------//				
			case 15:
				if (cm == false)
				{
					cout << "ERROR: You must Boot_CM before performing any operations on CM!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CM_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacketCM(&length, data);
				if (command != CM_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------RUN_CPU1----------------------------------//			
			case 16:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU1---------------------------------//			
			case 17:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RUN_CPU1_BOOT_CPU2---------------------------------------//	
			case 18:
				if (!g_pszKernelFile2)
				{
					cout << "ERROR: No CPU2 flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted !" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1_BOOT_CPU2, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
			//#ifdef kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CPU2 Kernel\n"));
				iRetCode = f021_DownloadKernel_F2838x_CPU2_CM(g_pszKernelFile2);
				//iRetCode = f021_DownloadKernel(g_pszKernelFile2);
				//#endif
				   // added for delay (diff repo/curr copy).
				Sleep(6);


				// Do AutoBaud
				VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				//Sleep(30);
				autobaudLock();

				cpu2 = true;
				cpu1 = false;
				break;

				//------------------------------------RESET_CPU1_BOOT_CPU2---------------------------------------//	
			case 19:
				if (!g_pszKernelFile2)
				{
					cout << "ERROR: No CPU2 flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1_BOOT_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CPU2 Kernel\n"));
				iRetCode = f021_DownloadKernel_F2838x_CPU2_CM(g_pszKernelFile2);

				// added for delay (diff repo/curr copy).
				Sleep(6);

				// Do AutoBaud
				VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				autobaudLock();

				cpu2 = true;
				cpu1 = false;
				break;

				//------------------------------------RUN_CPU2----------------------------------//			
			case 20:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU2, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU2---------------------------------//			
			case 21:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;
				//------------------------------------RUN_CPU1_LOAD_CM---------------------------------------//	
			case 22:
				if (!g_pszKernelFileCM)
				{
					cout << "ERROR: No CM flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1_LOAD_CM, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
			//#ifdef kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CM Kernel\n"));
				iRetCode = f021_DownloadKernel_F2838x_CPU2_CM(g_pszKernelFileCM);
				//#endif
				   // added for delay (diff repo/curr copy).
				Sleep(6);


				// Do AutoBaud
				//VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				//Sleep(30);
				//autobaudLock();

				cm = true;
				cpu1 = false;
				break;

				//------------------------------------RESET_CPU1_LOAD_CM---------------------------------------//	
			case 23:
				if (!g_pszKernelFileCM)
				{
					cout << "ERROR: No CM flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1_LOAD_CM, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CM Kernel\n"));
				iRetCode = f021_DownloadKernel_F2838x_CPU2_CM(g_pszKernelFileCM);

				// added for delay (diff repo/curr copy).
				Sleep(6);

				// Do AutoBaud
				//VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				//autobaudLock();

				cm = true;
				cpu1 = false;
				break;

				//------------------------------------RUN_CM----------------------------------//			
			case 24:
				if (cm == false)
				{
					cout << "ERROR: You must Boot_CM before performing any operations on CM!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CM, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CM---------------------------------//			
			case 25:
				if (cm == false)
				{
					cout << "ERROR: You must Boot_CM before performing any operations on CM!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CM, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;
				//------------------------------------DONE-----------------------------------------//
			case 0:
				done = true;
				cout << "Exiting the Application." << endl;
				break;

				//------------------------------------DEFAULT-------------------------------------//
			default:
				done = true;
				cout << "Exiting the Application." << endl;
				break;
			}
		}

	}
	if (g_bf021 == true && g_bf2837xD == true) //F021
	{
		//
		// Download the Kernel
		//
#ifdef kernel
		_tprintf(_T("\ncalling f021_DownloadKernel CPU1 Kernel\n"));
		iRetCode = f021_DownloadKernel(g_pszKernelFile);
#endif 

		// added for delay (diff repo/curr copy).
		Sleep(6);

		//
		// COM port is open
		//
		// Do AutoBaud
		VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
		autobaudLock();

		bool done = false;
		bool cpu1 = true;
		bool cpu2 = false;
		uint16_t command = 0;
		uint16_t status = 0;
		uint16_t data[10];
		uint16_t length = 0;
		string sector;
		uint32_t branchAddress = 0;
		while (!done)
		{
			_tprintf(_T("\nWhat operation do you want to perform?\n"));
			_tprintf(_T("\t 1-DFU CPU1\n"));
			_tprintf(_T("\t 2-DFU CPU2\n"));
			_tprintf(_T("\t 3-Erase CPU1\n"));
			_tprintf(_T("\t 4-Erase CPU2\n"));
			_tprintf(_T("\t 5-Verify CPU1\n"));
			_tprintf(_T("\t 6-Verify CPU2\n"));
			_tprintf(_T("\t 7-Unlock CPU1 Zone 1\n"));
			_tprintf(_T("\t 8-Unlock CPU1 Zone 2\n"));
			_tprintf(_T("\t 9-Unlock CPU2 Zone 1\n"));
			_tprintf(_T("\t10-Unlock CPU2 Zone 2\n"));
			_tprintf(_T("\t11-Run CPU1\n"));
			_tprintf(_T("\t12-Reset CPU1\n"));
			_tprintf(_T("\t13-Run CPU1 and Boot CPU2\n"));
			_tprintf(_T("\t14-Reset CPU1 and Boot CPU2\n"));
			_tprintf(_T("\t15-Run CPU2\n"));
			_tprintf(_T("\t16-Reset CPU2\n"));
			_tprintf(_T("\t 0-DONE\n"));
			uint32_t answer;
			cin >> dec >> answer;

			switch (answer)
			{
				//------------------------------------DFU_CPU1------------------------------//
			case 1:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != DFU_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------DFU_CPU2------------------------------//
			case 2:
				if (!g_pszAppFile2)
				{
					cout << "ERROR: No flash application specified for CPU2 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile2);

				command = getPacket(&length, data);
				if (command != DFU_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------ERASE_CPU1------------------------------//
			case 3:
				gu32_EraseSectors1 = 0;
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("Please input which Sectors (Letter) you want to erase for CPU1. Type '0' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("0") && sector.compare(0, 3, "ALL"))
				{
					setEraseSector(1U, sector[0]);
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectors1 = 0xFFFFFFFF & gu32_SectorMask;
				}
				packetLength = constructPacket(packet, ERASE_CPU1, 4, (uint8_t*)&gu32_EraseSectors1);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK	

				command = getPacket(&length, data);
				if (command != ERASE_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------ERASE_CPU2------------------------------//
			case 4:
				gu32_EraseSectors2 = 0;
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("Please input which Sectors (Letter) you want to erase for CPU2. Type '0' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("0") && sector.compare(0, 3, "ALL"))
				{
					setEraseSector(2U, sector[0]);
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectors2 = 0xFFFFFFFF & gu32_SectorMask;
				}
				packetLength = constructPacket(packet, ERASE_CPU2, 4, (uint8_t*)&gu32_EraseSectors2);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK	

				command = getPacket(&length, data);
				if (command != ERASE_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU1------------------------------//
			case 5:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU2------------------------------//
			case 6:
				if (!g_pszAppFile2)
				{
					cout << "ERROR: No flash application specified for CPU2 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile2);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z1------------------------------//
			case 7:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z2------------------------------//				
			case 8:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU2_Z1------------------------------//
			case 9:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU2_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU2_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU2_Z2------------------------------//				
			case 10:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU2_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU2_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------RUN_CPU1----------------------------------//			
			case 11:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU1---------------------------------//			
			case 12:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RUN_CPU1_BOOT_CPU2---------------------------------------//	
			case 13:
				if (!g_pszKernelFile2)
				{
					cout << "ERROR: No CPU2 flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1_BOOT_CPU2, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CPU2 Kernel\n"));
				iRetCode = f021_DownloadKernel(g_pszKernelFile2);

				// added for delay (diff repo/curr copy).
				Sleep(6);


				// Do AutoBaud
				VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				autobaudLock();

				cpu2 = true;
				cpu1 = false;
				break;

				//------------------------------------RESET_CPU1_BOOT_CPU2---------------------------------------//	
			case 14:
				if (!g_pszKernelFile2)
				{
					cout << "ERROR: No CPU2 flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1_BOOT_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CPU2 Kernel\n"));
				iRetCode = f021_DownloadKernel(g_pszKernelFile2);

				// added for delay (diff repo/curr copy).
				Sleep(6);

				// Do AutoBaud
				VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				autobaudLock();

				cpu2 = true;
				cpu1 = false;
				break;

				//------------------------------------RUN_CPU2----------------------------------//			
			case 15:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU2, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU2---------------------------------//			
			case 16:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------DONE-----------------------------------------//
			case 0:
				done = true;
				cout << "Exiting the Application." << endl;
				break;

				//------------------------------------DEFAULT-------------------------------------//
			default:
				done = true;
				cout << "Exiting the Application." << endl;
				break;
			}
		}

	}
	else if (g_bf021 == true && (g_bf2807x || g_bf2837xS || g_bf28004x))
	{
		//
		// Download the Kernel
		//
#ifdef kernel
		_tprintf(_T("\ncalling f021_DownloadKernel CPU1 Kernel\n"));
		iRetCode = f021_DownloadKernel(g_pszKernelFile);
#endif 

		// added for delay (diff repo/curr copy).
		Sleep(6);

		//
		// COM port is open
		//
		// Do AutoBaud
		VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
		autobaudLock();

		bool done = false;
		bool cpu1 = true;
		bool cpu2 = false;
		uint16_t command = 0;
		uint16_t status = 0;
		uint16_t data[10];
		uint16_t length = 0;
		string sector;
		uint32_t branchAddress = 0;
		while (!done)
		{
			_tprintf(_T("\nWhat operation do you want to perform?\n"));
			_tprintf(_T("\t 1-DFU\n"));
			_tprintf(_T("\t 2-Erase\n"));
			_tprintf(_T("\t 3-Verify\n"));
			_tprintf(_T("\t 4-Unlock Zone 1\n"));
			_tprintf(_T("\t 5-Unlock Zone 2\n"));
			_tprintf(_T("\t 6-Run\n"));
			_tprintf(_T("\t 7-Reset\n"));
			_tprintf(_T("\t 8-Live DFU\n"));
			_tprintf(_T("\t 0-DONE\n"));
			uint32_t answer;
			cin >> dec >> answer;
			switch (answer)
			{
				//------------------------------------DFU_CPU1------------------------------//
			case 1:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != DFU_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					// format mem addr output.
					cout << endl << "Entry Point Address is: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------ERASE_CPU1------------------------------//
			case 2:
				gu32_EraseSectors1 = 0;
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}

				// (0~15 sectors instead of A~P and "END" to stop instead of "0")
				if (g_bf28004x == true) {
					_tprintf(_T("Please input which Sectors you want to erase for CPU1. Type '0' when finished.\n"));
					_tprintf(_T("A~P: Bank Zero sector 0 to 15. a~p: Bank One sector 0 to 15.\n"));
					_tprintf(_T("For example, you would put b for Bank One, sector 1.\n"));
					_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
					_tprintf(_T("First Sector: "));
					cin >> sector;
					while (sector.compare("0") && sector.compare(0, 3, "ALL"))
					{
						setEraseSector(1U, sector[0]);
						_tprintf(_T("Next Sector:  "));
						cin >> sector;
					}
				}
				else {
					_tprintf(_T("Please input which Sectors (Letter) you want to erase for CPU1. Type '0' when finished.\n"));
					_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
					_tprintf(_T("First Sector: "));
					cin >> sector;
					while (sector.compare("0") && sector.compare(0, 3, "ALL"))
					{
						// The pattern is A = 1, B = 2,.... Z = 26. To make AA = 27 and AB = 28, following the below approach
						if (!sector.compare(0, 2, "AA") || !sector.compare(0, 2, "AB"))
						{
							sector[0] = sector[0] + (sector[1] - 65) + 26;
						}

						setEraseSector(1U, sector[0]);
						_tprintf(_T("Next Sector:  "));
						cin >> sector;
					}
				}

				if (sector == "ALL")
				{
					gu32_EraseSectors1 = 0xFFFFFFFF & gu32_SectorMask;
				}
				packetLength = constructPacket(packet, ERASE_CPU1, 4, (uint8_t*)&gu32_EraseSectors1);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK	

				command = getPacket(&length, data);
				if (command != ERASE_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU1------------------------------//
			case 3:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z1------------------------------//
			case 4:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z2------------------------------//				
			case 5:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------RUN_CPU1----------------------------------//			
			case 6:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);

				break;

				//------------------------------------RESET_CPU1---------------------------------//			
			case 7:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------LIVE_DFU_CPU1---------------------------------//
			case 8:

				//
				// Ensure that an application is specified in the command arguments
				//
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1!" << endl;
					break;
				}

				packetLength = constructPacket(packet, (uint16_t)LIVE_DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));

				Sleep(500);

				//
				// Send command to device
				//
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(500);

				//
				// Load specified file to device
				//
				iRetCode = f021_DownloadImage(g_pszAppFile);

				break;
				//------------------------------------DONE-----------------------------------------//
			case 0:
				done = true;
				cout << "Exiting the Application." << endl;
				break;

				//------------------------------------DEFAULT-------------------------------------//
			default:
				done = true;
				cout << "Exiting the Application." << endl;
				break;
			}
		}
	}
	if (g_bf021 == true && (g_bf28p65x == true)) //F021
	{
		//
		// Download the Kernel
		//
#ifdef kernel
		_tprintf(_T("\ncalling f021_DownloadKernel CPU1 Kernel\n"));
		iRetCode = f021_DownloadKernel(g_pszKernelFile);
#endif

		// added for delay (diff repo/curr copy).
		Sleep(6);

		//
		// COM port is open
		//
		// Do AutoBaud
		VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
		autobaudLock();

		bool done = false;
		bool cpu1 = true;
		bool cpu2 = true;
		uint16_t command = 0;
		uint16_t status = 0;
		uint16_t data[10];
		uint16_t length = 0;
		string sector;
		uint32_t bank;
		uint32_t branchAddress = 0;
		while (!done)
		{
			_tprintf(_T("\nWhat operation do you want to perform?\n"));
			_tprintf(_T("\t 1-DFU CPU1\n"));
			_tprintf(_T("\t 2-DFU CPU2\n"));
			_tprintf(_T("\t 3-Erase CPU1\n"));
			_tprintf(_T("\t 4-Erase CPU2\n"));
			_tprintf(_T("\t 5-Verify CPU1\n"));
			_tprintf(_T("\t 6-Verify CPU2\n"));
			_tprintf(_T("\t 7-Unlock CPU1 Zone 1\n"));
			_tprintf(_T("\t 8-Unlock CPU1 Zone 2\n"));
			//_tprintf(_T("\t 9-Unlock CPU2 Zone 1\n"));
			//_tprintf(_T("\t 10-Unlock CPU2 Zone 2\n"));
			_tprintf(_T("\t 9-Run CPU1\n"));
			_tprintf(_T("\t 10-Reset CPU1\n"));
			//_tprintf(_T("\t 13-Run CPU1 and Boot CPU2\n"));
			//_tprintf(_T("\t 14-Reset CPU1 and Boot CPU2\n"));
			//_tprintf(_T("\t 15-Run CPU2\n"));
			//_tprintf(_T("\t 16-Reset CPU2\n"));
			_tprintf(_T("\t 0-DONE\n"));
			uint32_t answer;
			cin >> dec >> answer;

			switch (answer)
			{
				//------------------------------------DFU_CPU1------------------------------//
			case 1:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != DFU_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------DFU_CPU2------------------------------//
			case 2:
				if (!g_pszAppFile2)
				{
					cout << "ERROR: No flash application specified for CPU2 Flash Programming!" << endl;
					ExitApp(3);
				}
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile2);

				command = getPacket(&length, data);
				if (command != DFU_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------ERASE_CPU1------------------------------//
			case 3:
				gu32_EraseSectors1 = 0;
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				if (g_bf28p65x == true) {
					_tprintf(_T("Please input the number [0, 1, 2, 3, 4] of the bank which you want to erase.\n"));
					cin >> bank;
					if (bank > 4 || bank < 0) {
						_tprintf(_T("Please enter a valid bank number.\n"));
						break;
					}
				}

				gu32_BankSelection[0] = bank;
				packetLength = constructPacket(packet, BANK_SELECT, 8, (uint8_t*)&gu32_BankSelection);
				_tprintf(_T("\nSending Bank Selection\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != BANK_SELECT)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
					break;
				}

				_tprintf(_T("Please input which Sectors (number of the sector) you want to erase for CPU1. Type '*' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("*") && sector.compare(0, 3, "ALL"))
				{
					char* sectorChar = new char[sector.length() + 1];
					strcpy(sectorChar, sector.c_str());
					unsigned int sectorNumber = atoi(sectorChar);
					setEraseSector(1U, sectorNumber);
					delete[] sectorChar;
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectors1 = 0xFFFFFFFF & gu32_SectorMask;
				}
				if (g_bf28p65x == true)
				{
					uint32_t gu32_EraseSectors[2] = { 0xFFFFFFFF };
					gu32_EraseSectors[0] = gu32_EraseSectors1;
					gu32_EraseSectors[1] = gu32_EraseSectorsF280013x;
					packetLength = constructPacket(packet, ERASE_CPU1, 8, (uint8_t*)&gu32_EraseSectors);
				}
				else {
					packetLength = constructPacket(packet, ERASE_CPU1, 4, (uint8_t*)&gu32_EraseSectors1);
				}

				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				_tprintf(_T("\n"));
				command = getPacket(&length, data);
				if (command != ERASE_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------ERASE_CPU2------------------------------//
			case 4:
				gu32_EraseSectors2 = 0;
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				if (g_bf28p65x == true) {
					_tprintf(_T("Please input the number [0, 1, 2, 3, 4] of the bank which you want to erase.\n"));
					cin >> bank;
					if (bank > 4 || bank < 0) {
						_tprintf(_T("Please enter a valid bank number.\n"));
						break;
					}
				}

				gu32_BankSelection[0] = bank;
				packetLength = constructPacket(packet, BANK_SELECT, 8, (uint8_t*)&gu32_BankSelection);
				_tprintf(_T("\nSending Bank Selection\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != BANK_SELECT)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
					break;
				}

				_tprintf(_T("Please input which Sectors (number of the sector) you want to erase for CPU2. Type '*' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("*") && sector.compare(0, 3, "ALL"))
				{
					char* sectorChar = new char[sector.length() + 1];
					strcpy(sectorChar, sector.c_str());
					unsigned int sectorNumber = atoi(sectorChar);
					setEraseSector(2U, sectorNumber);
					delete[] sectorChar;
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}
				if (sector == "ALL")
				{
					gu32_EraseSectors2 = 0xFFFFFFFF & gu32_SectorMask;
				}
				if (g_bf28p65x == true)
				{
					uint32_t gu32_EraseSectors[2] = { 0xFFFFFFFF };
					gu32_EraseSectors[0] = gu32_EraseSectors2;
					gu32_EraseSectors[1] = gu32_EraseSectorsF280013x;
					packetLength = constructPacket(packet, ERASE_CPU2, 8, (uint8_t*)&gu32_EraseSectors);
				}
				else {
					packetLength = constructPacket(packet, ERASE_CPU2, 4, (uint8_t*)&gu32_EraseSectors2);
				}

				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				_tprintf(_T("\n"));
				command = getPacket(&length, data);
				if (command != ERASE_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU1------------------------------//
			case 5:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU2------------------------------//
			case 6:
				if (!g_pszAppFile2)
				{
					cout << "ERROR: No flash application specified for CPU2 Flash Verification!" << endl;
					ExitApp(3);
				}
				if (cpu2 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile2);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z1------------------------------//
			case 7:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z2------------------------------//
			case 8:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;
				/*
				//------------------------------------UNLOCK_CPU2_Z1------------------------------//
			case 9:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU2_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU2_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU2_Z2------------------------------//
			case 10:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU2_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU2_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;
				*/

				//------------------------------------RUN_CPU1----------------------------------//
			case 9:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU1---------------------------------//
			case 10:
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 is booted and given control of SCI!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;
				/*
				//------------------------------------RUN_CPU1_BOOT_CPU2---------------------------------------//
			case 13:
				if (!g_pszKernelFile2)
				{
					cout << "ERROR: No CPU2 flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted !" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1_BOOT_CPU2, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
			//#ifdef kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CPU2 Kernel\n"));
				iRetCode = f021_DownloadKernel_F2838x_CPU2_CM(g_pszKernelFile2);
				//iRetCode = f021_DownloadKernel(g_pszKernelFile2);
				//#endif
				   // added for delay (diff repo/curr copy).
				Sleep(6);


				// Do AutoBaud
				VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				//Sleep(30);
				autobaudLock();

				cpu2 = true;
				cpu1 = false;
				break;

				//------------------------------------RESET_CPU1_BOOT_CPU2---------------------------------------//
			case 14:
				if (!g_pszKernelFile2)
				{
					cout << "ERROR: No CPU2 flash kernel provided!" << endl;
					ExitApp(3);
				}
				if (cpu1 == false)
				{
					cout << "ERROR: Cannot perform operations on CPU1 after CPU2 or CM is booted!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1_BOOT_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				Sleep(1000);

				//no acknowledge packet
				//Send Kernel
				_tprintf(_T("\ncalling f021_DownloadKernel CPU2 Kernel\n"));
				iRetCode = f021_DownloadKernel_F2838x_CPU2_CM(g_pszKernelFile2);

				// added for delay (diff repo/curr copy).
				Sleep(6);

				// Do AutoBaud
				VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
				autobaudLock();

				cpu2 = true;
				cpu1 = false;
				break;

				//------------------------------------RUN_CPU2----------------------------------//
			case 15:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU2, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU2---------------------------------//
			case 16:
				if (cpu2 == false)
				{
					cout << "ERROR: You must Boot_CPU2 before performing any operations on CPU2!" << endl;
					break;
				}
				packetLength = constructPacket(packet, (uint16_t)RESET_CPU2, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;
				*/
				//------------------------------------DONE-----------------------------------------//
			case 0:
				done = true;
				cout << "Exiting the Application." << endl;
				break;

				//------------------------------------DEFAULT-------------------------------------//
			default:
				done = true;
				cout << "Exiting the Application." << endl;
				break;
			}
		}

	}
	if (g_bf021 == true && ((g_bf28p55x == true) || (g_bf28e12x == true)))
	{
		//
		// Download the Kernel
		//
#ifdef kernel
		_tprintf(_T("\ncalling f021_DownloadKernel CPU1 Kernel\n"));
		iRetCode = f021_DownloadKernel(g_pszKernelFile);
#endif

		// added for delay (diff repo/curr copy).
		Sleep(6);

		//
		// COM port is open
		//
		// Do AutoBaud
		VERBOSEPRINT(_T("\nAttempting autobaud to send function message..."));
		autobaudLock();

		bool done = false;
		bool cpu1 = true;
		uint16_t command = 0;
		uint16_t status = 0;
		uint16_t data[10];
		uint16_t length = 0;
		string sector;
		uint32_t bank;
		uint32_t branchAddress = 0;
		unsigned int fileStatus;
		uint32_t appFlashSectors[15];
		FILE* appFile;

		while (!done)
		{
			_tprintf(_T("\nWhat operation do you want to perform?\n"));
			_tprintf(_T("\t 1-DFU CPU1\n"));
			_tprintf(_T("\t 2-Erase CPU1\n"));
			_tprintf(_T("\t 3-Verify CPU1\n"));
			_tprintf(_T("\t 4-Unlock CPU1 Zone 1\n"));
			_tprintf(_T("\t 5-Unlock CPU1 Zone 2\n"));
			_tprintf(_T("\t 6-Run CPU1\n"));
			_tprintf(_T("\t 7-Reset CPU1\n"));
			_tprintf(_T("\t 0-DONE\n"));
			uint32_t answer;
			cin >> dec >> answer;

			switch (answer)
			{
				//------------------------------------DFU_CPU1------------------------------//
			case 1:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Programming!" << endl;
					ExitApp(3);
				}


				// If no input file provided to indicate which Flash Banks and Sectors need to be erased, erase all
				if (g_pszAppFlashBanksAndSectors == NULL) 
				{
					// Iterate through banks and erase those indicated by reserved words
					int num_of_banks = 5;
					if (g_bf28e12x == true) {
						num_of_banks = 1;
					}
					for (int i = 0; i < num_of_banks; i++)
					{

						packetLength = constructPacket(packet, BANK_SELECT, 8, (uint8_t*)&i);

						_tprintf(_T("\nPreparing to Erase Bank %i\n"), i);
						iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
						command = getPacket(&length, data);

						if (command != BANK_SELECT)
						{
							cout << "ERROR with Packet Command!" << endl;
						}
						if (data[0] != NO_COMMAND_ERROR)
						{
							printErrorStatus(data[0]);
							// format mem addr output.
							cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
							printFlashAPIError(data[3]);
							cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
							break;
						}

						// Mark all sectors for erase
						uint32_t gu32_EraseSectors[2];
						gu32_EraseSectors[0] = { 0xFFFFFFFF };
						gu32_EraseSectors[1] = { 0xFFFFFFFF };
						
						packetLength = constructPacket(packet, ERASE_CPU1, 8, (uint8_t*)&gu32_EraseSectors);

						_tprintf(_T("\nErasing Flash sectors marked for erase in Bank %i \n"), i);
						iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
						_tprintf(_T("\n"));
						command = getPacket(&length, data);
						if (command != ERASE_CPU1)
						{
							cout << "ERROR with Packet Command!" << endl;
						}
						if (data[0] != NO_COMMAND_ERROR)
						{
							printErrorStatus(data[0]);
							// format mem addr output.
							cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
							printFlashAPIError(data[3]);
							cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
						}

					}
				}
				else // If -t option is used, only erase banks/sectors marked by file
				{
					appFile = _tfopen(g_pszAppFlashBanksAndSectors, L"r");

					if (!appFile)
					{
						_tprintf(_T("\nError opening file: %s\n"), g_pszAppFlashBanksAndSectors);
						return(-1);
					}

					// Read in custom Flash Bank and Sector erase information
					for (int i = 0; i < 15; i++)
					{
						fileStatus = fscanf_s(appFile, "%x", &appFlashSectors[i]);
					}

					// Create array that stores the indexes of Flash Bank numbers within appFlashSectors
					// Creating this to avoid iterating over the entire array
					uint16_t flashBankIndexes[5] = { 0,3,6,9,12 };

					// Erase flash banks that have nonzero 32-bit sector words associated with them
					for (int i = 0; i < 5; i++) 
					{
						uint16_t currentBank;

						currentBank = appFlashSectors[flashBankIndexes[i]];

						// Make sure we're looking at a valid Flash Bank (0-4)
						if ((currentBank < 0) || (currentBank > 4))
						{
							_tprintf(_T("\nError with formatting of file: %s\n"), g_pszAppFlashBanksAndSectors);
							return(-1);
						}

						// If no Flash sectors are set to be used by the application in this bank, continue to the next flash bank
						if ((appFlashSectors[flashBankIndexes[i] + 1] == 0) && (appFlashSectors[flashBankIndexes[i] + 2] == 0)) 
						{
							continue;
						}
						else 
						{
							// Switch to current Bank
							packetLength = constructPacket(packet, BANK_SELECT, 8, (uint8_t*)&currentBank);
							_tprintf(_T("\nPreparing to Erase Bank %i\n"), i);
							iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
							command = getPacket(&length, data);
							if (command != BANK_SELECT)
							{
								cout << "ERROR with Packet Command!" << endl;
							}
							if (data[0] != NO_COMMAND_ERROR)
							{
								printErrorStatus(data[0]);
								// format mem addr output.
								cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
								printFlashAPIError(data[3]);
								cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
								break;
							}

							

							// Pass in Flash sectors designated by txt file to be erased
							uint32_t gu32_EraseSectors[2];

							// Flash sectors to be erased are offset by 1 and 2 indexes from the flash bank index
							gu32_EraseSectors[0] = appFlashSectors[flashBankIndexes[i] + 1];
							gu32_EraseSectors[1] = appFlashSectors[flashBankIndexes[i] + 2];

							// If Flash Bank 4 is marked for application and attempting to use invalid sectors, throw an error
							if ((currentBank == 4) && (gu32_EraseSectors[1] != 0)) 
							{
								_tprintf(_T("\nAttempting to erase sector that doesn't exist in Flash Bank 4, please reformat the sectors for Flash Bank 4 in %s\n"), g_pszAppFlashBanksAndSectors);
								return(-1);

							}

							packetLength = constructPacket(packet, ERASE_CPU1, 8, (uint8_t*)&gu32_EraseSectors);

							_tprintf(_T("\nErasing Flash sectors marked for erase in Bank %i \n"), i);
							iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
							_tprintf(_T("\n"));
							command = getPacket(&length, data);

							// Check for errors
							if (command != ERASE_CPU1)
							{
								cout << "ERROR with Packet Command!" << endl;
							}
							if (data[0] != NO_COMMAND_ERROR)
							{
								printErrorStatus(data[0]);
								// format mem addr output.
								cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
								printFlashAPIError(data[3]);
								cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
							}

						}
					}
				}

				// After erasing banks/sectors, begin the application load
				packetLength = constructPacket(packet, (uint16_t)DFU_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				// Check for errors
				command = getPacket(&length, data);
				if (command != DFU_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				else  //if NO_COMMAND_ERROR then statusCode.address or data[2]|data[1] is the EnrtyAddr
				{
					cout << endl << "Entry Point Address is: 0x" << hex << setw(4) << setfill('0') << data[2] << hex << setw(4) << setfill('0') << data[1] << endl;
				}
				break;

				//------------------------------------ERASE_CPU1------------------------------//
			case 2:


				// Reset sectors to be erased
				gu32_EraseSectors1 = 0;
				gu32_EraseSectorsF280013x = 0;


				if (g_bf28p55x == true) {
					_tprintf(_T("Please input the number [0, 1, 2, 3, 4] of the bank which you want to erase.\n"));
					cin >> bank;
					if (bank > 4 || bank < 0) {
						_tprintf(_T("Please enter a valid bank number.\n"));
						break;
					}
				}

				if (g_bf28e12x == true) {
					_tprintf(_T("Please input the number [0] for bank erase.\n"));
					cin >> bank;
					if (bank != 0) {
						_tprintf(_T("Please enter a valid bank number.\n"));
						break;
					}
				}

				gu32_BankSelection[0] = bank;
				packetLength = constructPacket(packet, BANK_SELECT, 8, (uint8_t*)&gu32_BankSelection);
				_tprintf(_T("\nSending Bank Selection\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != BANK_SELECT)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
					break;
				}

				_tprintf(_T("Please input which Sectors (number of the sector) you want to erase for CPU1. Type '*' when finished.\n"));
				_tprintf(_T("To Erase all of the Sectors type \"ALL\".\n"));
				_tprintf(_T("First Sector: "));
				cin >> sector;
				while (sector.compare("*") && sector.compare(0, 3, "ALL"))
				{
					char* sectorChar = new char[sector.length() + 1];
					strcpy(sectorChar, sector.c_str());
					unsigned int sectorNumber = atoi(sectorChar);

					if (bank == 4 && sectorNumber > 31) {
						_tprintf(_T("Invalid sector in Bank 4\n"));
					}
					else 
					{
						setEraseSector(1U, sectorNumber);
					}

					delete[] sectorChar;
					_tprintf(_T("Next Sector:  "));
					cin >> sector;
				}

				uint32_t gu32_EraseSectors[2];

				if (sector == "ALL")
				{
					gu32_EraseSectors[0] = 0xFFFFFFFF;
					gu32_EraseSectors[1] = 0xFFFFFFFF;
					packetLength = constructPacket(packet, ERASE_CPU1, 8, (uint8_t*)&gu32_EraseSectors);
				}
				else 
				{
					gu32_EraseSectors[0] = gu32_EraseSectors1;
					gu32_EraseSectors[1] = gu32_EraseSectorsF280013x;
					packetLength = constructPacket(packet, ERASE_CPU1, 8, (uint8_t*)&gu32_EraseSectors);
				}

				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				_tprintf(_T("\n"));
				command = getPacket(&length, data);
				if (command != ERASE_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------VERIFY_CPU1------------------------------//
			case 3:
				if (!g_pszAppFile)
				{
					cout << "ERROR: No flash application specified for CPU1 Flash Verification!" << endl;
					ExitApp(3);
				}

				packetLength = constructPacket(packet, (uint16_t)VERIFY_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK

				iRetCode = f021_DownloadImage(g_pszAppFile);

				command = getPacket(&length, data);
				if (command != VERIFY_CPU1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
					printFlashAPIError(data[3]);
					cout << "FMSTAT Register contents: " << data[5] << data[4] << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z1------------------------------//
			case 4:

				_tprintf(_T("\nPlease input the 128-bit password for Zone 1 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 1 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z1Password[0];
				_tprintf(_T("Zone 1 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z1Password[1];
				_tprintf(_T("Zone 1 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z1Password[2];
				_tprintf(_T("Zone 1 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z1Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z1, 16, (uint8_t*)gu32_Z1Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z1)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------UNLOCK_CPU1_Z2------------------------------//
			case 5:

				_tprintf(_T("\nPlease input the 128-bit password for Zone 2 as 4 32-bit hexadecimal numbers.\n"));
				_tprintf(_T("Zone 2 Password 1st 32-bits: "));
				cin >> hex >> gu32_Z2Password[0];
				_tprintf(_T("Zone 2 Password 2nd 32-bits: "));
				cin >> hex >> gu32_Z2Password[1];
				_tprintf(_T("Zone 2 Password 3rd 32-bits: "));
				cin >> hex >> gu32_Z2Password[2];
				_tprintf(_T("Zone 2 Password 4th 32-bits: "));
				cin >> hex >> gu32_Z2Password[3];

				packetLength = constructPacket(packet, (uint16_t)CPU1_UNLOCK_Z2, 16, (uint8_t*)gu32_Z2Password);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				command = getPacket(&length, data);
				if (command != CPU1_UNLOCK_Z2)
				{
					cout << "ERROR with Packet Command!" << endl;
				}
				if (data[0] != NO_COMMAND_ERROR)
				{
					printErrorStatus(data[0]);
					// format mem addr output.
					cout << "ERROR Address: 0x" << hex << formatMemAddr(data[2], data[1]) << endl;
				}
				break;

				//------------------------------------RUN_CPU1----------------------------------//
			case 6:

				_tprintf(_T("\nPlease input a hexadecimal address to branch to:  "));
				cin >> hex >> branchAddress;
				packetLength = constructPacket(packet, (uint16_t)RUN_CPU1, 4, (uint8_t*)&branchAddress);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

				//------------------------------------RESET_CPU1---------------------------------//
			case 7:

				packetLength = constructPacket(packet, (uint16_t)RESET_CPU1, 0, NULL);
				_tprintf(_T("\ncalling f021_SendPacket\n"));
				iRetCode = f021_SendPacket(packet, packetLength); //-1 means NACK, 0 means ACK
				ExitApp(5);
				break;

			case 0:
				done = true;
				cout << "Exiting the Application." << endl;
				break;

				//------------------------------------DEFAULT-------------------------------------//
			default:
				done = true;
				cout << "Exiting the Application." << endl;
				break;
			}
		}

	}
	/***********************************************************************/
	else if (g_bf05 == true)
	{
		//download kernel and application for F05 devices
		_tprintf(_T("\ncalling f05_DownloadImage\n"));
		iRetCode = f05_DownloadImage();
	}

	ExitApp(iExitCode);
}

//*****************************************************************************
//
// Exit the application, optionally pausing for a key press first.
//
//*****************************************************************************
void
ExitApp(int iRetcode)
{
	//
	// Has the caller asked us to pause before exiting?
	//
	if (g_bWaitOnExit)
	{
		_tprintf(_T("\nPress any key to exit...\n"));
		while (!_kbhit())
		{
			//
			// Wait for a key press.
			//
		}
	}

	exit(iRetcode);
}

//*****************************************************************************
//
// Display the welcome banner when the program is started.
//
//*****************************************************************************
void
PrintWelcome(void)
{
	if (g_bQuiet)
	{
		return;
	}

	_tprintf(_T("\nC2000 Serial Firmware Upgrader\n"));
	_tprintf(_T("Copyright (c) 2013 Texas Instruments Incorporated.  All rights reserved.\n\n"));
}

//*****************************************************************************
//
// Show help on the application command line parameters.
//
//*****************************************************************************
void
ShowHelp(void)
{
	//
	// Only print help if we are not in quiet mode.
	//
	if (g_bQuiet)
	{
		return;
	}

	_tprintf(_T("This application may be used to download images to a Texas Instruments\n"));
	_tprintf(_T("C2000 microcontroller in the SCI boot mode.\n\n"));
	_tprintf(_T("Supported parameters are:\n\n"));
	_tprintf(_T("-d <device>   - The name of the device to load to:\n"));
	_tprintf(_T("                f2802x, f2803x, f2805x, f2806x, f2833x, f2837xD, f2837xS, f2807x, f28004x, f2838x, f28002x, f28003x, f280013x, f280015x, f28p65x, f28p55x or f28e12x.\n"));
	_tprintf(_T("-k <file>     - The file name for flash kernel.\n"));
	_tprintf(_T("               This file must be in the SCI boot format.\n"));
	_tprintf(_T("-a <file>     - The file name for download use.\n"));
	_tprintf(_T("               This file must be in the SCI boot format.\n"));
	_tprintf(_T("-p COM<num>   - Set the COM port to be used for communications.\n"));
	_tprintf(_T("-b <num>      - Set the baud rate for the COM port.\n"));
	_tprintf(_T("               If device is f2837xD and is dual core, you can provide optional arguments for dual\n"));
	_tprintf(_T("                  core firmware upgrade\n"));
	_tprintf(_T("-m <file>     - The CPU02 file name for flash kernel in dual core operations.\n"));
	_tprintf(_T("              - This file must be in the ASCII SCI boot format.\n"));
	_tprintf(_T("-n <file>     - The CPU02 file name for download use in dual core operations.\n"));
	_tprintf(_T("              - This file must be in the ASCII SCI boot format.\n"));
	_tprintf(_T("-o <file>     - The CM file name for flash kernel in F2838x CM operations.\n"));
	_tprintf(_T("              - This file must be in the 8 bit ASCII GPIO boot format.\n"));
	_tprintf(_T("-r <file>     - The CM file name for download use in F2838x CM operations.\n"));
	_tprintf(_T("              - This file must be in the 8 bit ASCII GPIO boot format.\n"));
	_tprintf(_T("-t <file>     - The txt file for custom flash bank erase and protection mask configuration.\n"));
	_tprintf(_T("              - F28P55x and F28E12x only.\n"));
	_tprintf(_T("-? or -h      - Show this help.\n"));
	_tprintf(_T("-q            - Quiet mode. Disable output to stdout.\n"));
	_tprintf(_T("-w            - Wait for a key press before exiting.\n"));
	_tprintf(_T("-v            - Enable verbose output\n\n"));
	_tprintf(_T("-d -f, and -p are mandatory parameters.  If baud rate is omitted, \nthe communications will occur at 9600 baud.\n\n"));

	_tprintf(_T("Application and kernel files must be in the SCI8 ascii boot format. \nThese can be generated using the hex2000 utility.  An example of how to do \nthis follows:\nhex2000 application.out -boot -sci8 -a -o application.txt\n\n"));
}

//*****************************************************************************
//
// Parse the command line, extracting all parameters.
//
// Returns 0 on success. On failure, calls ExitApp(1).
//
//*****************************************************************************
int
ParseCommandLine(int argc, wchar_t* argv[])
{
	int iParm;
	bool bShowHelp;
	wchar_t* pcOptArg;

	//
	// By default, don't show the help screen.
	//
	bShowHelp = false;

	//
	// Set the default baud rate
	//
	g_pszBaudRate = L"9600";

	//
	// Walk through each of the parameters in the list, skipping the first one
	// which is the executable name itself.
	//
	for (iParm = 1; iParm < argc; iParm++)
	{
		//
		// Does this look like a valid switch?
		//
		if (!argv || ((argv[iParm][0] != L'-') && (argv[iParm][0] != L'/')) ||
			(argv[iParm][1] == L'\0'))
		{
			//
			// We found something on the command line that didn't look like a
			// switch so ExitApp.
			//
			_tprintf(_T("Unrecognized or invalid argument: %s\n"), argv[iParm]);
			ExitApp(1);
		}
		else
		{
			//
			// Get a pointer to the next argument since it may be used
			// as a parameter for the case statements 
			//
			pcOptArg = ((iParm + 1) < argc) ? argv[iParm + 1] : NULL;
		}

		switch (argv[iParm][1])
		{
		case 'd':
			g_pszDeviceName = pcOptArg;
			iParm++;
			setDeviceName();
			break;

		case 'k':
			g_pszKernelFile = pcOptArg;
			iParm++;
			break;

		case 'a':
			g_pszAppFile = pcOptArg;
			iParm++;
			break;

		case 't':
			g_pszAppFlashBanksAndSectors = pcOptArg;
			iParm++;
			break;

		case 'm':
			g_pszKernelFile2 = pcOptArg;
			iParm++;
			break;

		case 'n':
			g_pszAppFile2 = pcOptArg;
			iParm++;
			break;

		case 'o':
			g_pszKernelFileCM = pcOptArg;
			iParm++;
			break;

		case 'r':
			g_pszAppFileCM = pcOptArg;
			iParm++;
			break;

		case 'b':
			g_pszBaudRate = pcOptArg;
			iParm++;
			break;

		case 'p':
			g_pszComPort = pcOptArg;
			iParm++;
			break;

		case 'v':
			g_bVerbose = TRUE;
			break;

		case 'q':
			g_bQuiet = TRUE;
			break;

		case 'w':
			g_bWaitOnExit = TRUE;
			break;

		case '?':
		case 'h':
			bShowHelp = TRUE;
			break;

		default:
			_tprintf(_T("Unrecognized argument: %s\n\n"), argv[iParm]);
			ShowHelp();
			ExitApp(1);

		}
	}

	//
	// Show the welcome banner unless we have been told to be quiet.
	//
	PrintWelcome();

	//
	// Show the help screen if requested.
	//
	if (bShowHelp)
	{
		ShowHelp();
		ExitApp(0);
	}

	checkErrors();

	return(0);
}

void setDeviceName(void)
{
	//
	// if not a proper input device name
	// 0 == false, !false = !0 = true. strncmp && wcsncmp returns !0 = true if different.
	//
	if (wcsncmp(g_pszDeviceName, (wchar_t*)L"f2802x", 6) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f2803x", 6) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f2805x", 6)
		&& wcsncmp(g_pszDeviceName, (wchar_t*)L"f2806x", 6) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f2833x", 6) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f2837xD", 7)
		&& wcsncmp(g_pszDeviceName, (wchar_t*)L"f2837xS", 7) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f2807x", 6) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f28004x", 7)
		&& wcsncmp(g_pszDeviceName, (wchar_t*)L"f2838x", 6) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f28002x", 7) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f28003x", 7)
		&& wcsncmp(g_pszDeviceName, (wchar_t*)L"f280013x", 8) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f280015x", 8) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f28p65x", 7)
		&& wcsncmp(g_pszDeviceName, (wchar_t*)L"f28p55x", 7) && wcsncmp(g_pszDeviceName, (wchar_t*)L"f28e12x", 7))
	{
		_tprintf(_T("\nUnrecognized device name: X%sX\n\n"), g_pszDeviceName);
		ShowHelp();
		ExitApp(2);
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2802x", 6))
	{
		g_bf05 = true;
		g_bf2802x = true;
		gu32_SectorMask = 0xF; //4 sectors, D
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2803x", 6))
	{
		g_bf05 = true;
		g_bf2803x = true;
		gu32_SectorMask = 0xFF; //8 sectors, H
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2805x", 6))
	{
		g_bf05 = true;
		g_bf2805x = true;
		gu32_SectorMask = 0x3FF; //10 sectors, J
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2806x", 6))
	{
		g_bf05 = true;
		g_bf2806x = true;
		gu32_SectorMask = 0xFF; ///8 sectors, H
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2833x", 6))
	{
		g_bf05 = true;
		g_bf2833x = true;
		gu32_SectorMask = 0xFF; ///8 sectors, H
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2837xD", 7))
	{
		g_bf021 = true;
		g_bf2837xD = true;
		gu32_SectorMask = 0x3FFF; //14 sectors, N
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2837xS", 7))
	{
		g_bf021 = true;
		g_bf2837xS = true;
		gu32_SectorMask = 0xFFFFFFF; //28 sectors, A to AB
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2807x", 6))
	{
		g_bf021 = true;
		g_bf2807x = true;
		gu32_SectorMask = 0x3FFF; //14 sectors, M
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f28004x", 7))
	{
		g_bf021 = true;
		g_bf28004x = true;
		gu32_SectorMask = 0xFFFFFFFF; // 32 sectors, bank 0-sector 0~15, bank 1-sector 0~15
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f2838x", 6))
	{
		g_bf021 = true;
		g_bf2838x = true;
		gu32_SectorMask = 0x3FFF; //14 sectors, N
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f28002x", 7))
	{
		g_bf021 = true;
		g_bf28002x = true;
		gu32_SectorMask = 0xFFFF; // 16 sectors, 0-15
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f28003x", 7))
	{
		g_bf021 = true;
		g_bf28003x = true;
		gu32_SectorMask = 0xFFFF; // 48 sectors, bank0-sector0~15, bank1-sector0~15, bank2-sector0~15
		// Erase command will work on one bank at a time, user will erase each bank seperately. 
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f280013x", 8))
	{
		g_bf021 = true;
		g_bf280013x = true;
		gu32_SectorMask = 0xFFFFFFF; // 128 sectors, 0-31 are each represented by 1 bit, this sector mask is for the first 32
		gu32_SectorMask2 = 0xFFF;    // Sectors 32-127 are represented in groups of 8 by 1 bit each, 96/8 = 12 bits needed
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f280015x", 8))
	{
		g_bf021 = true;
		g_bf280015x = true;
		gu32_SectorMask = 0xFFFFFFF; // 128 sectors, 0-31 are each represented by 1 bit, this sector mask is for the first 32
		gu32_SectorMask2 = 0xFFF;    // Sectors 32-127 are represented in groups of 8 by 1 bit each, 96/8 = 12 bits needed
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f28p65x", 7))
	{
		g_bf021 = true;
		g_bf28p65x = true;
		gu32_SectorMask = 0xFFFFFFF; // 128 sectors, 0-31 are each represented by 1 bit, this sector mask is for the first 32
		gu32_SectorMask2 = 0xFFF;    // Sectors 32-127 are represented in groups of 8 by 1 bit each, 96/8 = 12 bits needed
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f28p55x", 7))
	{
		g_bf021 = true;
		g_bf28p55x = true;
		gu32_SectorMask = 0xFFFFFFF; // 128 sectors, 0-31 are each represented by 1 bit, this sector mask is for the first 32
		gu32_SectorMask2 = 0xFFF;    // Sectors 32-127 are represented in groups of 8 by 1 bit each, 96/8 = 12 bits needed
	}
	else if (!wcsncmp(g_pszDeviceName, (wchar_t*)L"f28e12x", 7))
	{
	g_bf021 = true;
	g_bf28e12x = true;
	gu32_SectorMask = 0xFFFFFFF; // 128 sectors, 0-31 are each represented by 1 bit, this sector mask is for the first 32
	gu32_SectorMask2 = 0xFFF;    // Sectors 32-127 are represented in groups of 8 by 1 bit each, 96/8 = 12 bits needed
	}
	else
	{
		QUIETPRINT(_T("ERROR: Device name is not recognized.\n"));
		ExitApp(7);
	}
	return;
}

void setEraseSector(unsigned int CPU, uint32_t Sector)
{
	//get the correct EraseSectors variable
	uint32_t* ptr_EraseSectors;
	uint32_t* ptr_EraseSectors2;

	//initialize the sector variable - a runtime exception will be thrown if the variable is written to without being initialized
	//set to 256 so that if an incorrect value is written for a sector value during the erase command, 
	//sector will remain as 256 and will be outside the bounds of acceptable sector numbers for any device, 
	//and as a result, will not be written to ptr_EraseSectors
	unsigned int sector = 256;
	unsigned int sector_f280013x = 256; // also applies to f280015x devices

	if (CPU == 1U)
	{
		ptr_EraseSectors = &gu32_EraseSectors1;

		if (g_bf280013x == true || g_bf280015x == true || g_bf28p65x == true || g_bf28p55x == true)
		{
			ptr_EraseSectors2 = &gu32_EraseSectorsF280013x;
		}
	}
	else if (CPU == 2U)
	{
		ptr_EraseSectors = &gu32_EraseSectors2;

		if (g_bf28p65x == true)
		{
			ptr_EraseSectors2 = &gu32_EraseSectorsF280013x;
		}
		else
		{
			ptr_EraseSectors2 = 0;
		}
	}
	else if (CPU == 3U)
	{
		ptr_EraseSectors = &gu32_EraseSectorsCM;
		ptr_EraseSectors2 = 0;
	} 
	else 
	{
		ptr_EraseSectors = &gu32_EraseSectors1;
		ptr_EraseSectors2 = &gu32_EraseSectors2;
	}
	//assign the Sector be erased to the de-referenced pointer
	// A : P / a : p to 1 : 32 mapping for Flash sectors.

	if (g_bf28004x == true) {
		// ASCII 65~80 is A~P, 97~112 is a~p.
		if (Sector >= 97 && Sector <= 112) {
			// lower case. a, 97 maps to 17.
			sector = Sector - 80;
		}
		else if (Sector >= 65 && Sector <= 80) {
			sector = Sector - 64;
		}
		else {
			// user has put something else than A~P/a~p
			sector = 0;
		}
	}
	else if (g_bf2838x == true || g_bf28002x == true || g_bf28003x == true || g_bf280013x == true || g_bf280015x == true || g_bf28p65x == true || g_bf28p55x == true || g_bf28e12x == true) {
		if (g_bf2838x == true && Sector >= 0 && Sector < 14) {
			sector = Sector;
		}
		else if ((g_bf28002x == true || g_bf28003x == true) && Sector >= 0 && Sector < 16) {
			sector = Sector;
		}
		else if ((g_bf280013x == true || g_bf280015x == true || g_bf28p65x == true || g_bf28p55x == true || g_bf28e12x == true) && Sector >= 0 && Sector < 128)
		{
			if (Sector >= 0 && Sector < 32)
			{
				sector = Sector;
			}
			else
			{
				sector_f280013x = (Sector - 32) / 8;
			}
		}
		else {
			sector = 256;
		}
	}
	else {
		// "A" ASCII value = 65.
		sector = Sector - 64;
	}

	if (g_bf2838x == true && sector >= 0 && sector < 14) {
		// setting which sector to erase.
		unsigned int shift = sector;
		*ptr_EraseSectors |= 1U << shift;
		*ptr_EraseSectors = *ptr_EraseSectors & gu32_SectorMask; //this eliminates any invalid sectors.
	}
	else if ((g_bf28002x == true || g_bf28003x == true) && sector >= 0 && sector < 16) {
		// setting which sector to erase.
		unsigned int shift = sector;
		*ptr_EraseSectors |= 1U << shift;
		*ptr_EraseSectors = *ptr_EraseSectors & gu32_SectorMask; //this eliminates any invalid sectors.
	}
	else if (g_bf280013x == true || g_bf280015x == true || g_bf28p65x == true || g_bf28p55x == true || g_bf28e12x == true)
	{
		if (sector >= 0 && sector < 32)
		{
			unsigned int shift = sector;
			*ptr_EraseSectors |= 1U << shift;
			*ptr_EraseSectors = *ptr_EraseSectors & gu32_SectorMask; //this eliminates any invalid sectors.
		}
		if (sector_f280013x >= 0 && sector_f280013x < 12)
		{
			unsigned int shift = sector_f280013x;
			*ptr_EraseSectors2 |= 1U << shift;
			*ptr_EraseSectors2 = *ptr_EraseSectors2 & gu32_SectorMask2; //this eliminates any invalid sectors.
		}
	}

	else if (sector >= 1 && sector <= 32) //the Capital Letter: A-P // 1~32 
	{
		// setting which sector to erase.
		unsigned int shift = sector - 1;
		*ptr_EraseSectors |= 1U << shift;
		*ptr_EraseSectors = *ptr_EraseSectors & gu32_SectorMask; //this eliminates any invalid sectors.
	}
	else
	{
		if (g_bf28004x == true) {
			QUIETPRINT(_T("ERROR: Sector is out of range.  Please use <A-P>(Bank Zero 0~15) or <a-p>(Bank One 0~15) to specify which sectors to erase.\n"));
		}
		else if (g_bf2838x == true) {
			QUIETPRINT(_T("ERROR: Sector is out of range.  Please use numbers from 0-13 to specify which sectors to erase.\n"));
		}
		else if (g_bf28002x == true || g_bf28003x == true) {
			QUIETPRINT(_T("ERROR: Sector is out of range.  Please use numbers from 0-15 to specify which sectors to erase.\n"));
		}
		else if (g_bf280013x == true || g_bf280015x == true || g_bf28p65x == true || g_bf28p55x == true || g_bf28e12x == true) {
			QUIETPRINT(_T("ERROR: Sector is out of range.  Please use numbers from 0-127 to specify which sectors to erase.\n"));
		}
		else {
			QUIETPRINT(_T("ERROR: Sector is out of range.  Please use a capital letter <A-Z> to specify which sectors to erase.\n"));
		}

	}
	return;
}

void checkErrors(void)
{
	//
	// Catch no ComPort
	//
	if (!g_pszComPort)
	{
		//
		// No Com Port inputed.
		//
		ShowHelp();
		QUIETPRINT(_T("ERROR: No COM port number was specified. Please use -p to provide one.\n"));

	}
	//
	// Catch no CPU1 Kernel (non-AppIn version)
	//
#ifdef kernel
	if (!g_pszKernelFile)
	{
		//
		// No CPU1 Kernel inputed.
		//
		ShowHelp();
		QUIETPRINT(_T("ERROR: No kernel file was specified. Please use -k to provide one.\n"));
	}
#endif
}

void printErrorStatus(uint16_t status)
{
	switch (status)
	{
	case BLANK_ERROR:
		cout << "ERROR Status: BLANK_ERROR" << endl;
		break;
	case VERIFY_ERROR:
		cout << "ERROR Status: VERIFY_ERROR" << endl;
		break;
	case PROGRAM_ERROR:
		cout << "ERROR Status: PROGRAM_ERROR" << endl;
		break;
	case COMMAND_ERROR:
		cout << "ERROR Status: COMMAND_ERROR" << endl;
		break;
	case UNLOCK_ERROR:
		cout << "ERROR Status: UNLOCK_ERROR" << endl;
		break;
	default:
		cout << "ERROR Status: Not Recognized Error" << endl;
		break;
	}
}

void printFlashAPIError(uint16_t error) {
	switch (error)
	{
	case INCORRECT_DATA_BUFFER_LENGTH:
		cout << "Flash API Error: Incorrect Data Buffer Length" << endl;
		break;
	case INCORRECT_ECC_BUFFER_LENGTH:
		cout << "Flash API Error: Incorrect ECC Buffer Length" << endl;
		break;
	case DATA_ECC_BUFFER_LENGTH_MISMATCH:
		cout << "Flash API Error: Data ECC Buffer Length Mismatch" << endl;
		break;
	case FLASH_REGS_NOT_WRITABLE:
		cout << "Flash API Error: Flash Registers not Writable" << endl;
		break;
	case FEATURE_NOT_AVAILABLE:
		cout << "Flash API Error: Feature not Available" << endl;
		break;
	case INVALID_ADDRESS:
		cout << "Flash API Error: Invalid Address" << endl;
		break;
	case INVALID_CPUID:
		cout << "Flash API Error: Invalid CPUID" << endl;
		break;
	case FAILURE:
		cout << "Flash API Error: Failure" << endl;
		break;
	default:
		cout << "Error not recognized" << endl;
	}

	cout << "Please refer to the Flash API documentation for further explanation of the error." << endl;

}

//*****************************************************************************
//
// Memory address output bug fix. ex) 80 -> 0x80000
//
//*****************************************************************************
uint32_t formatMemAddr(uint16_t firstHalf, uint16_t secondHalf) {
	uint32_t formatted = 0;

	formatted |= (firstHalf << 16);
	formatted |= secondHalf;

	return formatted;
}
