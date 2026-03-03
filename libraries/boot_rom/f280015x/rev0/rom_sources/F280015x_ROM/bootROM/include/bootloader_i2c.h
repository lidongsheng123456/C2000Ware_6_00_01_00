//###########################################################################
//
// FILE:   bootloader_i2c.h
//
// TITLE:  I2C Bootloader Header
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################

#ifndef BOOTLOADER_I2C_H
#define BOOTLOADER_I2C_H

//
// Includes
//
#include <stdint.h>
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "gpio.h"
#include "pin_map.h"
#include "sysctl.h"
#include "i2c.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_escape_point_table.h"

//
// Defines
//
#define MODULE_CLOCK    BOOTROM_SYSCLK    //Frequency of I2C module operation
#define I2CA_SCL_CLOCK  100000U           //I2C bit rate frequency
#define SLAVE_ADDRESS   0x0050U
#define NUM_DATA_BYTES  0x02U

#define I2C_ERROR       1U
#define I2C_NO_ERROR    0U

//
//Function Prototype
//
extern uint32_t I2C_Boot(uint32_t  bootMode);

#endif // BOOTLOADER_I2C_H
