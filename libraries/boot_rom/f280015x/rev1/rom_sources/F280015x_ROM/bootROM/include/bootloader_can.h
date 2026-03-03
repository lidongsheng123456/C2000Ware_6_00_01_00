//###########################################################################
//
// FILE:   bootloader_can.h
//
// TITLE:  CAN Bootloader Header
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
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
#include "cpu1brom_escape_point_table.h"
#include "../include/bootloader_can_timing.h"

//
// Defines
//
#define CAN_BOOT_DEFAULT_BIT_TIMING     0x0U
#define CAN_BOOT_USE_XTAL               0x1U

//
//Function Prototype
//
extern uint32_t DCAN_Boot(uint32_t bootMode,
                          uint32_t bitTimingRegValue,
                          uint16_t switchToXTAL);

#endif // BOOTLOADER_CAN_H
