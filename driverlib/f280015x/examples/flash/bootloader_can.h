//###########################################################################
//
// FILE:   bootloader_can.h
//
// TITLE:  CAN Bootloader Header
//
//###########################################################################
// $TI Release: F280015x Support Library v6.00.01.00 $
// 
//###########################################################################

#ifndef BOOTLOADER_CAN_H
#define BOOTLOADER_CAN_H

//
// Includes
//
#include <stdint.h>
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_can.h"
#include "gpio.h"
#include "pin_map.h"
#include "sysctl.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_utils.h"
#include "bootloader_can_timing.h"

//
// Defines
//
#define CAN_BOOT_DEFAULT_BIT_TIMING     0x0U
#define CAN_BOOT_USE_XTAL               0x1U

#endif // BOOTLOADER_CAN_H
