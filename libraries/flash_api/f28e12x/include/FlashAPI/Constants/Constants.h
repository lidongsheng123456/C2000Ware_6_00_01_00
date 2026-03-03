/*--------------------------------------------------------*/
/* F65\Constants\Constants.h                              */
/* F65 Flash API v5.00.00                                 */
/*                                                        */
/* Copyright (c) 2024-2025 Texas Instruments Incorporated */
/*                                                        */
/*--------------------------------------------------------*/

/*!
    \file F65\Constants\Constants.h
    \brief A set of Constant Values.
*/
#ifndef F65_CONSTANTS_H_
#define F65_CONSTANTS_H_

#include "F28E1xx.h"	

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
	\brief Define to map the direct access to the NW registers.
*/
#define Flash_CPU0_BASE_ADDRESS ((Fapi_FmcRegistersType *)FAPI_FLASHNW_BASE)
	
//*****************************************************************************
//
// Mark the end of the C bindings section for C++ compilers.
//
//*****************************************************************************
#ifdef __cplusplus
}
#endif

#endif /* F65_CONSTANTS_H_ */
