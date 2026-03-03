//###########################################################################
//
// FILE:   bootloader_parallel.h
//
// TITLE:  Parallel Port I/O Bootloader Header
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################

#ifndef BOOTLOADER_PARALLEL_H
#define BOOTLOADER_PARALLEL_H

//
// Includes
//
#include <stdint.h>
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "gpio.h"
#include "pin_map.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_escape_point_table.h"

//
//Function Prototype
//
extern uint32_t Parallel_Boot(uint32_t  BootMode);

#endif // BOOTLOADER_PARALLEL_H
