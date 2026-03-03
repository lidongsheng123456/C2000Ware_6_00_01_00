--retain '(Fapi_getLibraryInfo)'
--retain '(Fapi_initializeAPI)'
--retain '(Fapi_setupBankSectorEnable)'
--retain '(Fapi_issueBankEraseCommand)'
--retain '(Fapi_doBlankCheck)'
--retain '(Fapi_issueProgrammingCommand)'
--retain '(Fapi_issueAutoEcc512ProgrammingCommand)'
--retain '(Fapi_doVerify)'
--retain '(Fapi_issueAsyncCommand)'
--retain '(Fapi_checkFsmForReady)'
--retain '(Fapi_getFsmStatus)'
--retain '(Fapi_calculateFletcherChecksum)'
--retain '(Fapi_flushPipeline)'


-u Fapi_getLibraryInfo						/* Info.obj: */  
-u Fapi_initializeAPI						/* Init.obj: */ 
-u Fapi_setupBankSectorEnable				/* FlashStateMachine.obj: */ 
-u Fapi_issueBankEraseCommand				/* Async.obj: */ 
-u Fapi_doBlankCheck						/* BlankCheck.obj: */ 
-u Fapi_issueProgrammingCommand				/* Program.obj: */ 
-u Fapi_issueAutoEcc512ProgrammingCommand	/* Program.obj: */ 
-u Fapi_doVerify							/* Verify.obj: */ 
-u Fapi_issueAsyncCommand					/* Async.obj: */ 
-u Fapi_checkFsmForReady					/* FlashStateMachine.obj: */ 
-u Fapi_getFsmStatus						/* FlashStateMachine.obj: */ 
-u Fapi_calculateFletcherChecksum			/* Utilities.obj: */ 
-u Fapi_flushPipeline						/* Read.obj: */ 

