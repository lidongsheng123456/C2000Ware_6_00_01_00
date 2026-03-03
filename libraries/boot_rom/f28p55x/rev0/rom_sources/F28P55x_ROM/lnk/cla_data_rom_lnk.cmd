//###########################################################################
//
// FILE:    cla_data_rom_lnk.cmd
//
// TITLE:   CLA data rom linker command file
//
//###########################################################################
// $TI Release:  $ 
// $Release Date:   $ 
// 
// C2000Ware v6.00.01.00
//
// Copyright (C) 2024 Texas Instruments Incorporated - http://www.ti.com
//
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions 
// are met:
// 
//   Redistributions of source code must retain the above copyright 
//   notice, this list of conditions and the following disclaimer.
// 
//   Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the 
//   documentation and/or other materials provided with the   
//   distribution.
// 
//   Neither the name of Texas Instruments Incorporated nor the names of
//   its contributors may be used to endorse or promote products derived
//   from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// $ 
//###########################################################################

--retain '(CLA1fftTables)'
--retain '(CLA1mathTables)'
--retain '(CROMVersion)'

MEMORY
{

   CLA1_DATAROM_RESERVED		: origin = 0x1001000, length = 0x000070 //, fill = 0xFFFF
   CLA1_FFT_TABLES				: origin = 0x1001070, length = 0x000800  //, fill = 0xFFFF
   CLA1_DATAROM         		: origin = 0x1001870, length = 0x00078a //, fill = 0xFFFF
   CROM_VERSION    				: origin = 0x1001FFA, length = 0x000006 //, fill = 0xFFFF

   CLA1_DATAROM_RESERVED_RUN	: origin = 0x0000F000, length = 0x000070
   CLA1_FFT_TABLES_RUN			: origin = 0x0000F070, length = 0x000800
   CLA1_DATAROM_RUN         	: origin = 0x0000F870, length = 0x00078a
   CROM_VERSION_RUN    			: origin = 0x0000FFFA, length = 0x000006

   
/*   CLA1_DATAROM         : origin = 0x01001000, length = 0x001000*/
}


SECTIONS
{
	CLA1fftTables		: load = CLA1_FFT_TABLES, ALIGN(2) //, run = CLA1_FFT_TABLES_RUN , ALIGN(2)
	CLA1mathTables		: load = CLA1_DATAROM//, run = CLA1_DATAROM_RUN
	CROMVersion    		: load = CROM_VERSION//, run = CROM_VERSION_RUN

}

/*
//===========================================================================
// End of file.
//===========================================================================
*/
