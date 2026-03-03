/*
//###########################################################################
//
// FILE:    cpu01_secure_rom_lnk.cmd
//
// TITLE:   CPU1 secure rom linker command file
//
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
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
*/
--retain '(SUSRBRNCHZ1_1)'
--retain '(SCCLSFZ1)'
--retain '(SCCLZ1)'

/**
* Design: \ref  did_c28x_instaspin_resource did_cla_instaspin_resource
*				did_secure_rom_size_resource
* Requirement: REQ_TAG(C2000BROM-472), REQ_TAG(C2000BROM-222), REQ_TAG(C2000BROM-223)
**/

MEMORY
{
       Z1_USER_BRANCH           : origin = 0x3F8000,                  length = 0x000010 //, fill = 0xFFFF     /* Zone 1 user callable function branches */
       Z1_SCC_ROM_SFW           : origin = 0x3F8010,                  length = 0x000900 //, fill = 0xFFFF     /* Zone 1 Secure Flash Boot */
       Z1_SCC_ROM               : origin = end(Z1_SCC_ROM_SFW),       length = 0x000600 //, fill = 0xFFFF     /* Zone 1 Secure-Copy/CRC Code Secure ROM */
}

SECTIONS
{
       SUSRBRNCHZ1_1:   load = Z1_USER_BRANCH
       SCCLSFZ1:        load = Z1_SCC_ROM_SFW
       SCCLZ1:          load = Z1_SCC_ROM
}
