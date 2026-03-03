/*--------------------------------------------------------*/
/* F65\Constants\_F28E1xx.h                                */
/*                                                        */
/* Copyright (c) 2024-2025 Texas Instruments Incorporated */
/*                                                        */
/*--------------------------------------------------------*/

/*!
    \file F65\Constants\_F28E1xx.h
    \brief A set of Constant Values for the _F28E1xx Family.
*/
#ifndef CONSTANTS__F28E1xx_H_
#define CONSTANTS__F28E1xx_H_
//*****************************************************************************
//
// If building with a C++ compiler, make all of the definitions in this header
// have a C binding.
//
//*****************************************************************************
#ifdef __cplusplus
extern "C"
{
#endif

/*!
 *  FMC memory map defines
 */
#if defined (_F28E1xx)
	#define FLASH_MAP_BEGIN            (uint32)(0x80000)
	#define FLASH_MAP_END              (uint32)(0x08FFFF)
	#define OTP_MAP_BEGIN              (uint32)(0x78000) //Customer OTP start
	#define OTP_MAP_END                (uint32)(0x783FF) //Customer OTP End
    #define BANK0_OTP_START            (uint32)(0x78000)
    #define BANK0_OTP_END              (uint32)(0x783FF)
   	#define OTPECC_MAP_BEGIN           (uint32)(0x1071000)
	#define OTPECC_MAP_END             (uint32)(0x107107F)
    #define OTPECC_MAP_END_PLUS1       (uint32)(0x1071080)
    #define BANK0_OTPECC_START         (uint32)(0x1071000)
    #define BANK0_OTPECC_END_PLUS1     (uint32)(0x1071080)
  	#define FLASHECC_MAP_BEGIN         (uint32)(0x1080000)
	#define FLASHECC_MAP_END           (uint32)(0x1081FFF)
    #define FLASHECC_MAP_END_PLUS1     (uint32)(0x1082000)
    #define BANK0_START                (uint32)(0x80000)
    #define BANK0_END_PLUS1            (uint32)(0x090000)
    #define BANK0_DCSMOTP_START        (uint32)(0x78000)
    #define BANK0_DCSMOTP_END_PLUS1    (uint32)(0x78400)
	
#endif

//*****************************************************************************
//
// Mark the end of the C bindings section for C++ compilers.
//
//*****************************************************************************
#ifdef __cplusplus
}
#endif

#endif /* CONSTANTS__F28E1xx_H_ */
