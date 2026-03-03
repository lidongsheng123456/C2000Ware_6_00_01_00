//###########################################################################
//
// FILE:   bootloader_sci.h
//
// TITLE:  SCI Bootloader Header
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################

#ifndef BOOTLOADER_SCI_H
#define BOOTLOADER_SCI_H

//
// Includes
//
#include <stdint.h>
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "gpio.h"
#include "sci.h"
#include "sysctl.h"
#include "pin_map.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_escape_point_table.h"

//
//Function Prototype
//
extern uint32_t SCI_Boot(uint32_t bootMode);

#endif // BOOTLOADER_SCI_H
