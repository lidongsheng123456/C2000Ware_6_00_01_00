% // TI File $Revision: /main/3 $
% // Checkin $Date: November 09, 2010   13:05:07 $
% // =====================================================================================
% //  This software is licensed for use with Texas Instruments C28x
% //  family DSCs.  This license was provided to you prior to installing
% //  the software.  You may review this license by consulting a copy of
% //  the agreement in the doc directory of this library.
% //======================================================================================
% /* ==============================================================================
% 
% System Name:    Signal Generator Module demo 
% 
% File Name:      SGENTI3D.m
% 
% Description:    Primary System file for demonstrating the Signal Generator module
% 
% Originator:     Digital control systems Group - Texas Instruments
% 
% Target dependency:  C28x
% 
% Description:
% ============
% 
%    The "C" frame work, for demonstrating the signal generator module is given below
%                              ___________________                     __________________
%                             |                   |     x11=OUT11     |                  |
%                             |                   |------o----------->|                  |
%                             |                   |     x12=OUT12     |                  |
%         phase   o---------->|                   |------o----------->|                  |
%                             |                   |     x13=OUT13     |   PWMDAC         |
%         gain    o---------->|                   |------o----------->|                  |
%                             |                   |                   |   EVMDAC         |
%         offset  o---------->|     SGENTI_3D     |     x21=OUT21     |                  |
%                             |                   |----o------------->|   DLOG_4CH       |
%         freq    o---------->|                   |     x22=OUT22     |                  |
%                             |                   |----o------->      |                  |
%                             |                   |     x23=OUT23     |                  |
%                             |                   |----o------->      |                  |
%                             |                   |                   |                  |
%                             |___________________|                   |__________________|
% 
% */
% //######################################################################################
% // $TI Release: C28x SGEN Library v1.00 $
% // $Release Date: November 09, 2011 $
% // 
%// C2000Ware v6.00.01.00
%//Copyright (C) 2024 Texas Instruments Incorporated - http://www.ti.com
%//
%// Redistribution and use in source and binary forms, with or without 
%// modification, are permitted provided that the following conditions 
%// are met:
%// 
%//   Redistributions of source code must retain the above copyright 
%//   notice, this list of conditions and the following disclaimer.
%// 
%//   Redistributions in binary form must reproduce the above copyright
%//   notice, this list of conditions and the following disclaimer in the 
%//   documentation and/or other materials provided with the   
%//   distribution.
%// 
%//   Neither the name of Texas Instruments Incorporated nor the names of
%//   its contributors may be used to endorse or promote products derived
%//   from this software without specific prior written permission.
%// 
%// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
%// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
%// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
%// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
%// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
%// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
%// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
%// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
%// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
%// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
%// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
%//$
% //######################################################################################

close all
clear all

N=input('Please enter signal length N =');

t=1:N;

step_max=1000;

gain=1;
f=50;
fs=20000;

fmax=step_max*fs/65536
freq=2^15*f/fmax

f_norm=163.84;             %f_norm is normalized frequency in Q16 format, f/fs*2^16
phase_norm=0;        %normalized phase offset phase_norm=(pi/4/(2*pi))*2^16=8192
                        %here phase offset=pi/4
                        
phase=16384/2^15;

output13=gain*sin(2*pi*(f_norm*t/2^16+phase_norm/2^16)+4*pi/3);
                        
output12=gain*sin(2*pi*(f_norm*t/2^16+phase_norm/2^16)+2*pi/3);

output11=gain*sin(2*pi*(f_norm*t/2^16+phase_norm/2^16));

output12=output12*2^15;     %Q15 format

output11=output11*2^15;     %Q15 format

output13=output13*2^15;     %Q15 format

plot(output11)
hold on
plot(output12,'r')
plot(output13,'g')

output23=gain*sin(2*pi*(f_norm*t/2^16+phase_norm/2^16)+4*pi/3+phase*pi);
                        
output22=gain*sin(2*pi*(f_norm*t/2^16+phase_norm/2^16)+2*pi/3+phase*pi);

output21=gain*sin(2*pi*(f_norm*t/2^16+phase_norm/2^16)+phase*pi);

output23=output23*2^15;     %Q15 format

output22=output22*2^15;     %Q15 format

output21=output21*2^15;     %Q15 format

plot(output21,'c')
plot(output22,'y')
plot(output23,'k')
