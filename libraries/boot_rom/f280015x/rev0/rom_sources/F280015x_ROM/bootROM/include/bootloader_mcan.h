//###########################################################################
//
// FILE:   bootloader_mcan.h
//
// TITLE:  MCAN Bootloader Header
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################

#ifndef BOOTLOADER_MCAN_H
#define BOOTLOADER_MCAN_H

//
// Includes
//

#include <stdint.h>
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_mcan.h"
#include "mcan.h"
#include "gpio.h"
#include "pin_map.h"
#include "sysctl.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_utils.h"
#include "cpu1brom_escape_point_table.h"
#include "cpu1bootrom.h"


//
// Defines
//
#define MCAN_BOOT_XTAL_FREQ             20U   // 20MHz
#define MCAN_BOOT_MCAN_DIVIDE_BY_1      0U    // divide by 1
#define MCAN_BOOT_MCAN_DIVIDE_BY_6      5U    // divide by 6

//
//Function Prototype
//
extern uint32_t MCAN_Boot(uint32_t bootMode, uint32_t nominalBitTiming,
                          uint32_t dataBitTiming, uint16_t deviceSystemFreq,
                          uint16_t mcanDivider, uint16_t clockSelection);

#endif // BOOTLOADER_CAN_H
