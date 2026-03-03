;;###########################################################################
;;
;; FILE:    cpu2brom_init_boot.asm
;;
;; TITLE:   CPU2 Boot Initialization and Exit routines.
;;
;; Functions:
;;
;;     InitBoot
;;     ExitBoot
;;
;;###########################################################################
;; $TI Release: $
;; $Release Date: $
;; 
;// C2000Ware v6.00.01.00
;//Copyright (C) 2024 Texas Instruments Incorporated - http://www.ti.com
;//
;// Redistribution and use in source and binary forms, with or without 
;// modification, are permitted provided that the following conditions 
;// are met:
;// 
;//   Redistributions of source code must retain the above copyright 
;//   notice, this list of conditions and the following disclaimer.
;// 
;//   Redistributions in binary form must reproduce the above copyright
;//   notice, this list of conditions and the following disclaimer in the 
;//   documentation and/or other materials provided with the   
;//   distribution.
;// 
;//   Neither the name of Texas Instruments Incorporated nor the names of
;//   its contributors may be used to endorse or promote products derived
;//   from this software without specific prior written permission.
;// 
;// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
;// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
;// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
;// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
;// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
;// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
;// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
;// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
;// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
;// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
;// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
;// $
;;###########################################################################

;
; Globals
;
    .global InitBoot
    .global ExitBoot
    .def    ExitBoot
    .ref    CPU2BROM_startSystemBoot    ; Declared in cpu2brom_system_boot
    .ref    CPU2BROM_setupDeviceSystems ; Declared in cpu2brom_system_boot
    .ref    CPU2BROM_verifyBootCommand  ; Declared in cpu2brom_system_boot
    .ref    CPU2BROM_bootStatus         ; Declared in cpu2brom_system_boot
    
;
; Test Signature
;
     .sect ".test_signature1"
     .long   0xFFFFFF81                          ;~(*(0x3FFFFE)) - used for production testing

;
; CPU2 Boot Revision and release date
;
    .sect ".CPU2Version"
    .global cpu2brom_version
cpu2brom_version:
    .word 0x0100                                 ; CPU2 Boot ROM Version v1.0
    .word 0x0722                                 ; Month/Year: (ex: 0x0418 = 4/18 = April 2018)
    
;
; Function: InitBoot
;
; This function performs the initial boot routine
; for the CPU2 boot ROM.
;
; This module performs the following actions:
;
;     1) Initializes the stack pointer
;     2) Sets the device for C28x operating mode
;     3) Setup device systems
;     4) Run RAM initialization and call the main boot function
;
; /// Design: \ref did_build_info_algo_cpu2 did_version_and_date_algo_cpu2 did_reset_non_por_algo_cpu2
; ///              did_rom_signature_resource_cpu2 did_reset_por_algo_cpu2
; ///
; /// Requirement: REQ_TAG(C2000BROM-192), REQ_TAG(C2000BROM-255), REQ_TAG(C2000BROM-153), REQ_TAG(C2000BROM-193),
; ///			   REQ_TAG(C2000BROM-142), REQ_TAG(C2000BROM-152)
    .sect ".InitBoot"
InitBoot:

;
; Initialize the stack pointer.
;
__stack:    .usect ".stack",0
    MOV     SP, #__stack                         ;Initialize the stack pointer

;
; Initialize the device for running in C28x mode.
;
    C28OBJ                                       ;Select C28x object mode
    C28ADDR                                      ;Select C27x/C28x addressing
    C28MAP                                       ;Set blocks M0/M1 for C28x mode
    CLRC    PAGE0                                ;Always use stack addressing mode
    MOVW    DP, #0                               ;Initialize DP to point to the low 64 K
    CLRC    OVM                                  ;Clear overflow mode bit
;
; Set Product Mode shift to 0
;
    SPM     0

;
; Disable watchdog
;
cpu2brom_disable_wdog:
    EALLOW
    MOVW    DP, #0x1c0                           ;Set DP to Watchdog Register
    MOVB    @0x29, #0x68, UNC                    ;Disable Watchdog
    EDIS

;
; Check IPCBOOTMODE for valid values
; Note: Make sure RAM isn't accessed in this function since RAM isn't
;       initialized and available yet
;    
    LCR     CPU2BROM_verifyBootCommand
    
;
; Check if reset cause is from POR or XRS
;
    MOVW    DP, #0x174D                          ;Set DP to CpuSysRegs.RESC
    MOVL    ACC, @0x36                           ;Load ACC with CpuSysRegs.RESC
    MOV     AH, #0x0                             ;Clear upper 16-bit of ACC
    ANDB    AL, #0x3                             ;Mask to only include POR and XRS RESC bits
    TEST    ACC
    SBF     stack_init, EQ                       ;Branch if ACC is zero (Not a POR or XRS reset) to stack init,
                                                 ;else continue on with device setup/config

;
; For POR/XRS only - initialize 32 locations of M0 RAM can be used for stack
;
    MOV     AL, #0x20                            ;Load value for initializing 32 locations
    MOV     AH, #0
por_xrs_ram_zero_loop:
    MOV     *SP++, #0                            ;Write zeros to all 32 locations
    SUBB    ACC, #1
    BF      por_xrs_ram_zero_loop,GEQ
    MOV     SP, #__stack                         ;Re-Initialize the stack pointer

;
; For POR/XRS only - Setup Device Systems - Power up flash
;
    LCR     CPU2BROM_setupDeviceSystems

;
; RAM Initialization
;
cpu2brom_perform_ram_inits:
;
; Check if reset cause is from POR
; if((CpuSysRegs.RESC & 0x1) == 1)
;
    MOVW    DP, #0x174D                          ;Set DP to CpuSysRegs.RESC
    MOVL    ACC, @0x36                           ;Load ACC with CpuSysRegs.RESC
    MOV     AH, #0x0                             ;Clear upper 16-bit of ACC
    ANDB    AL, #0x1                             ;Mask to only include POR RESC bits
    TEST    ACC
    SBF     stack_init, EQ                       ;Branch if ACC is zero (Not a POR reset) to stack init,
                                                 ;else continue on with RAM init

;
; POR Only - Initialize All RAMS M0, M1, PIEVECTRAM
;
    EALLOW

    MOVW    DP, #0x17d0                          ;Set DP to MemCfgRegs    
    
;
;   MemCfgRegs.DxINIT.all = 0x0003 (RAMs M0, M1)
;
    MOV    ACC, #0x103
    MOVL    @0x12, ACC

;
;   RAM Initialization delay - Wait for all RAM inits to complete
;                              (Largest is 2KB)
;
    MOV     @T,#544                             ;Wait 512 + 32(=buffer)cycles
    RPT     @T
    ||NOP

    SB      cpu2brom_perform_ram_inits_complete, UNC

;
; Not POR or XRS - Initialize the stack used for boot to zero
;
stack_init:
    MOV     AL, #0x150                           ;Size of stack
    MOV     AH, #0
stack_ram_zero_loop:
    MOV     *SP++, #0                            ;Zero out RAM for stack
    SUBB    ACC, #1
    BF      stack_ram_zero_loop, GEQ
stack_ram_init_done:
    MOV     SP, #__stack                         ;Re-Initialize the stack pointer

;
; RAM Init or Stack Init is complete, prepare to begin system initialization
;
cpu2brom_perform_ram_inits_complete:
    MOVW    DP,#0                                ;Initialize DP to point to the low 64 K
    CLRC    OVM                                  ;Clear overflow mode bit
    SPM     0                                    ;Set Product Mode shift to 0
;
; Branch to system initialization to run final initializations and execute boot mode
;
    LCR    CPU2BROM_startSystemBoot

;
; Function: ExitBoot
;
; This module cleans up after boot
;
; 1) Make sure the stack is re-initialized.
; 2) Push 0 onto the stack so RPC will be
;    0 after using LRETR to jump to the
;    entry point
; 2) Load RPC with the entry point
; 3) Clear all XARn registers
; 4) Clear ACC, P and XT registers
; 5) LRETR - this will also clear the RPC
;    register since 0 was on the stack
;
ExitBoot:
;
;   Insure that the stack is re-initialized
;
    MOV     SP,#__stack

;
; Clear the bottom of the stack.  This will endup
; in RPC when we are finished
;
    MOV     *SP++,#0
    MOV     *SP++,#0

;
; Load RPC with the entry point as determined
; by the boot mode.  This address will be returned
; in the ACC register.
;
    PUSH    ACC
    POP     RPC

;
; Put registers back in their reset state.
;
; Clear all the XARn, ACC, XT, and P and DP
; registers
;
; NOTE: Leave the device in C28x operating mode
;       (OBJMODE = 1, AMODE = 0)
;
    ZAPA
    MOVL    XT,ACC
    MOVZ    AR0,AL
    MOVZ    AR1,AL
    MOVZ    AR2,AL
    MOVZ    AR3,AL
    MOVZ    AR4,AL
    MOVZ    AR5,AL
    MOVZ    AR6,AL
    MOVZ    AR7,AL
    MOVW    DP, #0

;
;   Restore ST0 and ST1.  Note OBJMODE is
;   the only bit not restored to its reset state.
;   OBJMODE is left set for C28x object operating
;   mode.
;
;  ST0 = 0x0000     ST1 = 0x0A0B
;  15:10 OVC = 0    15:13      ARP = 0
;   9: 7  PM = 0       12       XF = 0
;      6   V = 0       11  M0M1MAP = 1
;      5   N = 0       10  reserved
;      4   Z = 0        9  OBJMODE = 1
;      3   C = 0        8    AMODE = 0
;      2  TC = 0        7 IDLESTAT = 0
;      1 OVM = 0        6   EALLOW = 0
;      0 SXM = 0        5     LOOP = 0
;                       4      SPA = 0
;                       3     VMAP = 1
;                       2    PAGE0 = 0
;                       1     DBGM = 1
;                       0     INTM = 1
;
    MOV     *SP++,#0
    MOV     *SP++,#0x0A0B
    POP     ST1
    POP     ST0

;
;   Jump to the EntryAddr as defined by the
;   boot mode selected and continue execution
;
    LRETR

;
; End of file.
;
