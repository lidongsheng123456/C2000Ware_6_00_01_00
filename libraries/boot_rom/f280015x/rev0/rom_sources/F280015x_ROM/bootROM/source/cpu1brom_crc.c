//###########################################################################
//
// FILE:    cpu1brom_crc.c
//
// TITLE:   CRC routine for Boot ROM integrity test
//
//
//
//###########################################################################
// $TI Release: $
// $Release Date: $
//###########################################################################

#include "cpu1brom_crc.h"
#include <stdint.h>


//*****************************************************************************
//
// This macro executes one iteration of the CRC-32.
//
//*****************************************************************************




/**
* \brief CRC
*
* Design: \ref did_software_crc_usecase did_sw_crc_interface
* Requirement: REQ_TAG(C2000BROM-230)
*
*
* SW CRC
*
*/
uint32_t CPU1BROM_crcCheck(uint32_t startAddress,
                           uint16_t blockLength,
                           uint32_t seed)
{
    uint32_t crc = 0UL;

    //
    //Object of the structure CRC_Obj
    //
    CRC_Obj    CRC;

    CRC_Handle handleCRC = &CRC;

    //
    //Initialise CRC object
    //
    CRC.seedValue    = seed;
    CRC.nMsgBytes    = blockLength;
    CRC.parity       = CRC_parity_even;
    CRC.crcResult    = 0UL;
    CRC.pMsgBuffer   = startAddress;
    CRC.init         = (void (*)(void *))CRC_init32Bit;
    CRC.run          = (void (*)(void *))CRC_run32BitPoly1;

    CRC.init(handleCRC);

    CRC.run(handleCRC);

    crc = CRC.crcResult;

    return crc;
}
