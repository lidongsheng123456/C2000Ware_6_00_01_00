//###########################################################################
//
// FILE:   bootloader_spi.h
//
// TITLE:  SPI Bootloader Header
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################

#ifndef BOOTLOADER_SPI_H
#define BOOTLOADER_SPI_H

//
// Includes
//
#include <stdint.h>
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "gpio.h"
#include "spi.h"
#include "sysctl.h"
#include "pin_map.h"
#include "cpu1brom_utils.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_escape_point_table.h"

//
// Defines
//
#define SPI_CHARACTER_LENGTH 8

//
// SPI Bitrate
// Based on 2.5MHz LSPCLK and SPIBRR = 127. Baud Rate = LSPCLK/(SPIBRR + 1)
//
#define SPI_BIT_RATE         19531U

//
//Function Prototype
//
extern uint32_t SPI_Boot(uint32_t bootMode);

#endif // BOOTLOADER_SPI_H
