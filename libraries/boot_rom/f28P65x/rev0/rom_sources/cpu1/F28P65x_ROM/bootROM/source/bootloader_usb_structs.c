//###########################################################################
//
// FILE:    bootloader_usb_structs.c
//
// TITLE:   CPU1 USB Bootloader - Descriptor Implementations
//
// Functions for USB bootloader descriptors
//
//###########################################################################
// $TI Release: $
// $Release Date:   $ 
// 
// C2000Ware v6.00.01.00
//
// Copyright (C) 2024 Texas Instruments Incorporated - http://www.ti.com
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

//
// Included Files
//
#include "bootloader_usb_structs.h"

//
// Globals
//
const char langID = (char)0x0409U;    //US English
const char manufacturerString[] = "Texas Instruments";
const char productString[] = "TMS320F28006x USB Boot Loader";
const char serialString[] = "2";
const char loaderString[] = "C2000-BOOT";

const sUsbDeviceDescriptor loaderDeviceDescriptor =
{
    ((USB_DTYPE_DEVICE<<8U) | (2U*sizeof(sUsbDeviceDescriptor))),   //Device descriptor type & descriptor length 18
    0x0110U,                                                        //USB specification in BCD - USB1.1
    ((0x00U<<8U) | 0xFFU),                                          //Vendor specific device class & sub-class NA
    ((64U<<8U) | 0x00U),                                            //64B max packet size & device protocol NA
    0x1CBEU,                                                        //TI Stellaris Vendor ID 7358U
    0x00FFU,                                                        //TI assigned product ID
    0x0001U,                                                        //Device release 1
    ((2U<<8U) | 1U),                                                //Indices of product string descriptor (2) & manufacture string descriptor (1)
    ((1U<<8U) | 3U)                                                 //Number of configurations - 1 & Index of serial number string descriptor (3)
};

//
// Configuration, interface, and functional descriptors for the loader.
// The wTotalLength must be set in software based on the total set of
// descriptors sent to the host.
//
const sUsbConfigDescriptor loaderConfigDescriptor =
{
    ((USB_DTYPE_CONFIG<<8U) | ((2U*sizeof(sUsbConfigDescriptor)) - 1U)),    //Configuration descriptor & descriptor length 9
    0U,                                                                     //Total length of data including config, interface and endpoint - Calculated in SW
    ((1U<<8U) | 1U),                                                        //Configuration ID 1 & 1 interface supported
    ((0xC0U<<8U) | 0U),                                                     //Attribute - self powered & index of config string descriptor (0)
    150U                                                                    //Maximum power consumption is 300mA (Each unit is 2mA)
};

const sUsbInterfaceDescriptor loaderInterfaceDescriptor =
{
    ((USB_DTYPE_INTERFACE<<8U) | ((2U*sizeof(sUsbInterfaceDescriptor)) - 1U)),  //Interface descriptor & descriptor length 9
    ((0U<<8U) | 0U),                                                            //Interface index 0 & interface number 0
    ((0xFFU<<8U) | 1U),                                                         //Vendor specific interface class & number of endpoints used excluding Ep0 - 1 (Ep1RX)
    ((0x00U<<8U) | 0x00U),                                                      //Protocol 0 (does not use class specific) & interface subclass 0
    4U                                                                          //Index of string descriptor (4)
};

const sUsbEndpointDescriptor loaderEndpointDescriptor =
{
    ((USB_DTYPE_ENDPOINT<<8U) | ((2U*sizeof(sUsbEndpointDescriptor)) - 1U)),    //Endpoint descriptor & descriptor length 7
    {
        1U, 0U, 0U,                                                             //Endpoint 1, reserved, OUT type
        2U, 0U, 0U, 0U                                                          //Bulk transfers, reserved, reserved, reserved
    },
    64U,                                                                        //Max packet size in bytes (64 is max for bulk transfers)
    0U                                                                          //Interval for polling data transfer - ignored for LS/FS bulk
};

//
// String descriptor structures. Each consists of a header followed by a
// pointer to the actual string. The full descriptor must be constructed
// at run-time by copying the header and the string into a temporary buffer.
//
const sUsbStringDescriptor langDescriptor =
{
    ((USB_DTYPE_STRING<<8U) | (2U + (2U*sizeof(langID)))),
    &langID
};

const sUsbStringDescriptor mfgDescriptor =
{
    ((USB_DTYPE_STRING<<8U) | (2U + (2U*sizeof(manufacturerString)))),
    manufacturerString
};

const sUsbStringDescriptor prodDescriptor =
{
    ((USB_DTYPE_STRING<<8U) | (2U + (2U*sizeof(productString)))),
    productString
};

const sUsbStringDescriptor serialDescriptor =
{
    ((USB_DTYPE_STRING<<8U) | (2U + (2U*sizeof(serialString)))),
    serialString
};

const sUsbStringDescriptor loaderStringDescriptor =
{
    ((USB_DTYPE_STRING<<8U) | (2U + (2U*sizeof(loaderString)))),
    loaderString
};

//
// String descriptor array. Used to provide indexing for descriptor requests.
// This needs to be a constant array of constant pointers to keep it out of
// the .cinit section.
//
const sUsbStringDescriptor * const stringDescriptors[] =
{
    &langDescriptor,
    &mfgDescriptor,
    &prodDescriptor,
    &serialDescriptor,
    &loaderStringDescriptor
};

//
// CombineUsbDescriptors - Combine the configuration, interface, and functional
//                         descriptors into a single block, stripping out the
//                         16-bit alignment padding in the process.
//
void CombineUsbDescriptors(uint16_t *buffer)
{
    uint16_t b, d, byteLength;

    b = 0U;
    d = 0U;
    byteLength = loaderConfigDescriptor.bDescriptorType_bLength & 0xFFU;

    while(byteLength--)
    {
        __byte((int *)buffer, b) = __byte((int *)&loaderConfigDescriptor, d);
        b += 1U;
        d += 1U;
    }

    d = 0U;
    byteLength = loaderInterfaceDescriptor.bDescriptorType_bLength & 0xFFU;

    while(byteLength--)
    {
        __byte((int *)buffer, b) = __byte((int *)&loaderInterfaceDescriptor, d);
        b += 1U;
        d += 1U;
    }

    d = 0U;
    byteLength = loaderEndpointDescriptor.bDescriptorType_bLength & 0xFFU;

    while(byteLength--)
    {
        __byte((int *)buffer, b) = __byte((int *)&loaderEndpointDescriptor, d);
        b += 1U;
        d += 1U;
    }

    //
    // Set wTotalLength
    //
    buffer[1] = (loaderConfigDescriptor.bDescriptorType_bLength & 0xFFU) +
                (loaderInterfaceDescriptor.bDescriptorType_bLength & 0xFFU) +
                (loaderEndpointDescriptor.bDescriptorType_bLength & 0xFFU);
}

//
// End of file
//

