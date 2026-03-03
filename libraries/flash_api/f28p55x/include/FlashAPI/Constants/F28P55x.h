/*--------------------------------------------------------*/
/* F65\Constants\F28P55x.h                                */
/*                                                        */
/* Copyright (c) 2023-2024 Texas Instruments Incorporated */
/*                                                        */
/*--------------------------------------------------------*/

/*!
    \file F65\Constants\F28P55x.h
    \brief A set of Constant Values for the F28P55x Family.
*/
#ifndef CONSTANTS_F28P55x_H_
#define CONSTANTS_F28P55x_H_

#ifdef __cplusplus
extern "C"
{
#endif

/*!
 *  FMC memory map defines
 */
#if defined (_F28P55x) 
	#define BANK0_START                    (uint32)(0x80000)
	#define BANK4_END                      (uint32)(0x107FFF)
	#define BANK4_END_PLUS1                (uint32)(0x108000)

	#define FLASHECC_MAP_BEGIN             (uint32)(0x1080000)
    #define FLASHECC_MAP_END_PLUS1         (uint32)(0x1091000)	
	
	#define Bank0OTP_MAP_BEGIN         (uint32)(0x78000)
	#define Bank0OTP_MAP_END           (uint32)(0x783FF)
	#define Bank0OTP_MAP_ENDPLUS1      (uint32)(0x78400)
	#define Bank1OTP_MAP_BEGIN         (uint32)(0x78800)
	#define Bank1OTP_MAP_END           (uint32)(0x78BFF)
	#define Bank1OTP_MAP_ENDPLUS1      (uint32)(0x78C00)
	#define Bank2OTP_MAP_BEGIN         (uint32)(0x79000)
	#define Bank2OTP_MAP_END           (uint32)(0x793FF)
	#define Bank2OTP_MAP_ENDPLUS1      (uint32)(0x79400)
	#define Bank3OTP_MAP_BEGIN         (uint32)(0x79800)
	#define Bank3OTP_MAP_END           (uint32)(0x79BFF)
	#define Bank3OTP_MAP_ENDPLUS1      (uint32)(0x79C00)
	#define Bank4OTP_MAP_BEGIN         (uint32)(0x7A000)
	#define Bank4OTP_MAP_END           (uint32)(0x7A3FF)
    #define Bank4OTP_MAP_ENDPLUS1      (uint32)(0x7A400)
	
	#define Bank0OTPECC_MAP_BEGIN          (uint32)(0x1071000)
    #define Bank0OTPECC_MAP_END_PLUS1      (uint32)(0x1071080)
	#define Bank1OTPECC_MAP_BEGIN          (uint32)(0x1071080)
    #define Bank1OTPECC_MAP_END_PLUS1      (uint32)(0x1071100)
	#define Bank2OTPECC_MAP_BEGIN          (uint32)(0x1071100)
    #define Bank2OTPECC_MAP_END_PLUS1      (uint32)(0x1071180)
	#define Bank3OTPECC_MAP_BEGIN          (uint32)(0x1071180)
    #define Bank3OTPECC_MAP_END_PLUS1      (uint32)(0x1071200)
	#define Bank4OTPECC_MAP_BEGIN          (uint32)(0x1071200)
    #define Bank4OTPECC_MAP_END_PLUS1      (uint32)(0x1071280)
	
#endif

/*!
    \brief Define to map the direct access to the FMC registers.
*/
	#define CPU0_REGISTER_ADDRESS    0x0005F800

#ifdef __cplusplus
}
#endif /* extern "C" */
#endif /* CONSTANTS_F28P55x_H_ */
