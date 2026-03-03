include Makefile.defs

.PHONY: all clean
default: all
build_rom: all
all: clean build

BRANCH = $(shell git branch | grep \* | cut -d ' ' -f2) # BRANCH is provided by Jenkinsfile for nightly and release builds.
BRANCH := $(strip $(BRANCH))
MODIFIED_BRANCH_NAME = $(shell echo "$(BRANCH)" | sed -e 's|\/|_|') # Substitute "/" after branch type with "_".
MODIFIED_BRANCH_NAME := $(strip $(MODIFIED_BRANCH_NAME))
BRANCH_TYPE = $(shell echo "$(MODIFIED_BRANCH_NAME)" | cut -d '_' -f 1) # Extract text before first "_" as branch type.
BRANCH_TYPE := $(strip $(BRANCH_TYPE))

clean:
	@echo "Cleaning build directory..."
	@rm -rf $(SOURCE_BUILD_DIR)
	@echo "Cleaning Klocwork files..."
	@rm -rf ./.kwps
	@rm -rf ./.kwlp
	@rm -rf $(KLOCWORK_TRACE)
	@rm -rf $(KLOCWORK_BUILD_SPEC_TEMPLATE)

$(EXECUTABLE): $(OBJECTS) $(ASM_OBJECTS)
	@echo "Linking..."
	$(CC) $(LDFLAGS) $(LINKOBJS) -o"$(SOURCE_BUILD_DIR)/$(EXECUTABLE).out"
	$(HEX) -o "$(SOURCE_BUILD_DIR)/$(EXECUTABLE).hex" "$(SOURCE_BUILD_DIR)/$(EXECUTABLE).out"
	$(HEX) "$(SOURCE_BUILD_DIR)/$(EXECUTABLE).out" -o "$(SOURCE_BUILD_DIR)/$(FULL_ROM).out" "$(LINKER_FILES_DIR)/F28006x_CPU1_full_rom_lnk.cmd" > "$(SOURCE_BUILD_DIR)/merge_log.txt"

$(OBJECTS): %.$(OBJSUFFIX):%.c
	@echo "Compiling $@..."
	@mkdir -p $(BUILD_DIR)
	@mkdir -p temp_build/$(dir $@)
    ifeq ($(MAKECMDGOALS), code_analysis_local)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE) $(CC) $(CFLAGS) -fr$(SOURCE_BUILD_DIR)/$(dir $@) $<
    else ifeq ($(MAKECMDGOALS), code_analysis_server)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE) $(CC) $(CFLAGS) -fr$(SOURCE_BUILD_DIR)/$(dir $@) $<
    else
		$(CC) $(CFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR)/$(dir $@) $<
    endif

$(DRIVERLIB_DIR)/%.$(OBJSUFFIX): CFLAGS += --gen_func_subsections=on

$(ASM_OBJECTS): %.$(OBJSUFFIX):%.asm
	@echo "Compiling $@..."
	@mkdir -p $(BUILD_DIR)
	@mkdir -p temp_build/$(dir $@)
    ifeq ($(MAKECMDGOALS), code_analysis_local)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE) $(CC) $(CFLAGS) $(ASMFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR)/$(dir $@) $<
    else ifeq ($(MAKECMDGOALS), code_analysis_server)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE) $(CC) $(CFLAGS) $(ASMFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR)/$(dir $@) $<
    else
		$(CC) $(CFLAGS) $(ASMFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR)/$(dir $@) $<
    endif

build: clean $(EXECUTABLE)
	@echo "Finished build."

setup_kw:
	@echo "Setting up Klocwork environment and project..."
	rm -rf /home/developer/.klocwork
	mkdir -p /home/developer/.klocwork
	rm -rf $(SA_OUTPUT_DIR)
	mkdir -p $(SA_OUTPUT_DIR)
	cp ../../../tools/ltoken /home/developer/.klocwork/ltoken
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck create --url https://klocwork.india.ti.com:8095/GattinoBootROM

code_analysis_local: clean setup_kw $(EXECUTABLE)
	$(KLOCWORK_INSTALL_DIR)/bin/kwinject -t $(KLOCWORK_TRACE) -o $(KLOCWORK_BUILD_SPEC_TEMPLATE)
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck run --build-spec $(KLOCWORK_BUILD_SPEC_TEMPLATE)
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --no-system --local -F xml --report $(SA_OUTPUT_DIR)/localKWIssues.xml
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --no-system --local -F detailed --report $(SA_OUTPUT_DIR)/localKWIssues.txt
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --no-system --local -F scriptable --report $(SA_OUTPUT_DIR)/localKWIssues.csv
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --system --no-local -F xml --report $(SA_OUTPUT_DIR)/systemKWIssues.xml
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --system --no-local -F detailed --report $(SA_OUTPUT_DIR)/systemKWIssues.txt
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --system --no-local -F scriptable --report $(SA_OUTPUT_DIR)/systemKWIssues.csv
	@echo "See '$(SA_OUTPUT_DIR)' directory for Klocwork results:"
	@echo "localKWIssues represent issues detected in your local project since last integration build analysis."
	@echo "systemKWIssues represent all issues that exist in the integration build which are not fixed in your local project."

code_analysis_server: code_analysis_local
	@echo "Deploying KW results to server..."
    ifeq ("$(BRANCH_TYPE)", "feature")
		@# Truncate branch name after the JIRA ID number. Only 64-char build names are supported by kwadmin.
		$(eval MODIFIED_BRANCH_NAME := $(shell echo "$(MODIFIED_BRANCH_NAME)" | sed -e 's/\([0-9]\+\).*/\1/'))
    endif
	$(KLOCWORK_SERVER_INSTALL_DIR)/bin/kwdeploy sync --url https://klocwork.india.ti.com:8095
	$(KLOCWORK_SERVER_INSTALL_DIR)/bin/kwbuildproject --classic --url https://klocwork.india.ti.com:8095/GattinoBootROM --tables-directory temp_build/tables --force $(KLOCWORK_BUILD_SPEC_TEMPLATE) --replace-path /developer/project/f28006x_ROM_dev_PG1.0/f28006x_ROM=/f28006x_ROM
	$(eval STORED_BUILD_NAME := $(MODIFIED_BRANCH_NAME)_$(VERSION)_$(DATE))
	$(KLOCWORK_SERVER_INSTALL_DIR)/bin/kwadmin --url https://klocwork.india.ti.com:8095 load GattinoBootROM temp_build/tables --force --name "$(STORED_BUILD_NAME)"
	#@if [ "$(BRANCH_TYPE)" = "release" ] || [ "$(BRANCH_TYPE)" = "support" ]; then \
	#	python3 ../../../tools/markABuildToKeep.py -u $(KW_BUILD_USER_ID) -s India -p GattinoBootROM -b "${STORED_BUILD_NAME}";\
	#fi;\

update_version:
	@echo "Pushing incremented version to BitBucket..."
	$(ROOT)/tools/update_release.sh push_incremented_release_branch $(MAJOR_VERSION).$(MINOR_VERSION).$(PATCH_VERSION).xx $(VERSION_HEADER)

increment_version:
	$(ROOT)/tools/update_release.sh setVersionNumber ROM_BUILD_VERSION version.h $(NEXT_BUILD_VERSION)


