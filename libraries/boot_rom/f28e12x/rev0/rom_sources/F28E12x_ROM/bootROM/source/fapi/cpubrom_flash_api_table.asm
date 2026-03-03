;;###########################################################################
;;
;; FILE:    rom_flash_api_table.asm
;;
;; TITLE:   Defines the FLash ROM API tables
;;
;;###########################################################################
;; $TI Release:  $
;; $Release Date:  $
;;###########################################################################


    .def    _rom_flash_ApiTable_start
    .def    __romApi_Fapi_getLibraryInfo						
    .def    __romApi_Fapi_initializeAPI						
    .def    __romApi_Fapi_setupBankSectorEnable				
    .def    __romApi_Fapi_issueBankEraseCommand				
    .def    __romApi_Fapi_doBlankCheck						
    .def    __romApi_Fapi_issueProgrammingCommand				
    .def    __romApi_Fapi_issueAutoEcc512ProgrammingCommand	
    .def    __romApi_Fapi_doVerify							
    .def    __romApi_Fapi_issueAsyncCommand					
    .def    __romApi_Fapi_checkFsmForReady					
    .def    __romApi_Fapi_getFsmStatus						
    .def    __romApi_Fapi_calculateFletcherChecksum			
    .def    __romApi_Fapi_flushPipeline						
    .def    _rom_flash_ApiTable_end

    .ref    Fapi_getLibraryInfo						
    .ref    Fapi_initializeAPI						
    .ref    Fapi_setupBankSectorEnable				
    .ref    Fapi_issueBankEraseCommand				
    .ref    Fapi_doBlankCheck						
    .ref    Fapi_issueProgrammingCommand				
    .ref    Fapi_issueAutoEcc512ProgrammingCommand	
    .ref    Fapi_doVerify							
    .ref    Fapi_issueAsyncCommand					
    .ref    Fapi_checkFsmForReady					
    .ref    Fapi_getFsmStatus						
    .ref    Fapi_calculateFletcherChecksum			
    .ref    Fapi_flushPipeline						

    .sect ".romFlashApiTable"
_rom_flash_ApiTable_start:
__romApi_Fapi_getLibraryInfo:
    LB Fapi_getLibraryInfo						

__romApi_Fapi_initializeAPI:
    LB Fapi_initializeAPI						

__romApi_Fapi_setupBankSectorEnable:
    LB Fapi_setupBankSectorEnable				

__romApi_Fapi_issueBankEraseCommand:
    LB Fapi_issueBankEraseCommand				

__romApi_Fapi_doBlankCheck:
    LB Fapi_doBlankCheck						

__romApi_Fapi_issueProgrammingCommand:
    LB Fapi_issueProgrammingCommand			

__romApi_Fapi_issueAutoEcc512ProgrammingCommand:
    LB Fapi_issueAutoEcc512ProgrammingCommand	

__romApi_Fapi_doVerify:
    LB Fapi_doVerify							

__romApi_Fapi_issueAsyncCommand:
    LB Fapi_issueAsyncCommand					

__romApi_Fapi_checkFsmForReady:
    LB Fapi_checkFsmForReady					

__romApi_Fapi_getFsmStatus:
    LB Fapi_getFsmStatus						

__romApi_Fapi_calculateFletcherChecksum:
    LB Fapi_calculateFletcherChecksum			

__romApi_Fapi_flushPipeline:
    LB Fapi_flushPipeline	
    
_rom_flash_ApiTable_end:


