include Makefile.defs

.PHONY: all clean
default: all
build_rom_cpu2: all
all: clean build

BRANCH = $(shell git branch | grep \* | cut -d ' ' -f2) # BRANCH is provided by Jenkinsfile for nightly and release builds.
BRANCH := $(strip $(BRANCH))
MODIFIED_BRANCH_NAME = $(shell echo "$(BRANCH)" | sed -e 's|\/|_|') # Substitute "/" after branch type with "_".
MODIFIED_BRANCH_NAME := $(strip $(MODIFIED_BRANCH_NAME))
BRANCH_TYPE = $(shell echo "$(MODIFIED_BRANCH_NAME)" | cut -d '_' -f 1) # Extract text before first "_" as branch type.
BRANCH_TYPE := $(strip $(BRANCH_TYPE))

clean:
	@echo "Cleaning build directory..."
	@rm -rf $(SOURCE_BUILD_DIR_CPU2)
	@echo "Cleaning Klocwork files..."
	@rm -rf ./.kwps
	@rm -rf ./.kwlp
	@rm -rf $(KLOCWORK_TRACE_CPU2)
	@rm -rf $(KLOCWORK_BUILD_SPEC_TEMPLATE_CPU2)

$(EXECUTABLE_CPU2): $(OBJECTS) $(ASM_OBJECTS)
	@echo "Linking..."
	$(CC) $(LDFLAGS) $(LINKOBJS) -o"$(SOURCE_BUILD_DIR_CPU2)/$(EXECUTABLE_CPU2).out"
	$(HEX) -o "$(SOURCE_BUILD_DIR_CPU2)/$(EXECUTABLE_CPU2).hex" "$(SOURCE_BUILD_DIR_CPU2)/$(EXECUTABLE_CPU2).out"
	$(HEX) "$(SOURCE_BUILD_DIR_CPU2)/$(EXECUTABLE_CPU2).out" -o "$(SOURCE_BUILD_DIR_CPU2)/$(FULL_ROM_CPU2).out" "$(LINKER_FILES_DIR_CPU2)/F28006x_CPU2_full_rom_lnk.cmd" > "$(SOURCE_BUILD_DIR_CPU2)/merge_log.txt"

$(OBJECTS): %.$(OBJSUFFIX):%.c
	@echo "Compiling $@..."
	@mkdir -p $(BUILD_DIR)
	@mkdir -p temp_build/$(dir $@)
    ifeq ($(MAKECMDGOALS), code_analysis_local)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE_CPU2) $(CC) $(CFLAGS) -fr$(SOURCE_BUILD_DIR_CPU2)/$(dir $@) $<
    else ifeq ($(MAKECMDGOALS), code_analysis_server)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE_CPU2) $(CC) $(CFLAGS) -fr$(SOURCE_BUILD_DIR_CPU2)/$(dir $@) $<
    else
		$(CC) $(CFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR_CPU2)/$(dir $@) $<
    endif

$(DRIVERLIB_DIR)/%.$(OBJSUFFIX): CFLAGS += --gen_func_subsections=on

$(ASM_OBJECTS): %.$(OBJSUFFIX):%.asm
	@echo "Compiling $@..."
	@mkdir -p $(BUILD_DIR)
	@mkdir -p temp_build/$(dir $@)
    ifeq ($(MAKECMDGOALS), code_analysis_local)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE_CPU2) $(CC) $(CFLAGS) $(ASMFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR_CPU2)/$(dir $@) $<
    else ifeq ($(MAKECMDGOALS), code_analysis_server)
		$(KLOCWORK_INSTALL_DIR)/bin/kwwrap -o $(KLOCWORK_TRACE_CPU2) $(CC) $(CFLAGS) $(ASMFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR_CPU2)/$(dir $@) $<
    else
		$(CC) $(CFLAGS) $(ASMFLAGS) -eo=.$(OBJSUFFIX) -fr$(SOURCE_BUILD_DIR_CPU2)/$(dir $@) $<
    endif

build: clean $(EXECUTABLE_CPU2)
	@echo "Finished build."

setup_kw:
	@echo "Setting up Klocwork environment and project..."
	rm -rf /home/developer/.klocwork
	mkdir -p /home/developer/.klocwork
	rm -rf $(SA_OUTPUT_DIR_CPU2)
	mkdir -p $(SA_OUTPUT_DIR_CPU2)
	cp ../../../tools/ltoken /home/developer/.klocwork/ltoken
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck create --url https://klocwork.india.ti.com:8095/GattinoBootROM_CPU2


code_analysis_local: clean setup_kw $(EXECUTABLE_CPU2)
	$(KLOCWORK_INSTALL_DIR)/bin/kwinject -t $(KLOCWORK_TRACE_CPU2) -o $(KLOCWORK_BUILD_SPEC_TEMPLATE_CPU2)
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck run --build-spec $(KLOCWORK_BUILD_SPEC_TEMPLATE_CPU2)
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --no-system --local -F xml --report $(SA_OUTPUT_DIR_CPU2)/localKWIssues.xml
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --no-system --local -F detailed --report $(SA_OUTPUT_DIR_CPU2)/localKWIssues.txt
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --no-system --local -F scriptable --report $(SA_OUTPUT_DIR_CPU2)/localKWIssues.csv
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --system --no-local -F xml --report $(SA_OUTPUT_DIR_CPU2)/systemKWIssues.xml
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --system --no-local -F detailed --report $(SA_OUTPUT_DIR_CPU2)/systemKWIssues.txt
	$(KLOCWORK_INSTALL_DIR)/bin/kwcheck list --system --no-local -F scriptable --report $(SA_OUTPUT_DIR_CPU2)/systemKWIssues.csv
	@echo "See '$(SA_OUTPUT_DIR_CPU2)' directory for Klocwork results:"

	@echo "localKWIssues represent issues detected in your local project since last integration build analysis."
	@echo "systemKWIssues represent all issues that exist in the integration build which are not fixed in your local project."

code_analysis_server: code_analysis_local
	@echo "Deploying KW results to server..."
    ifeq ("$(BRANCH_TYPE)", "feature")
		@# Truncate branch name after the JIRA ID number. Only 64-char build names are supported by kwadmin.
		$(eval MODIFIED_BRANCH_NAME := $(shell echo "$(MODIFIED_BRANCH_NAME)" | sed -e 's/\([0-9]\+\).*/\1/'))
    endif
	$(KLOCWORK_SERVER_INSTALL_DIR)/bin/kwdeploy sync --url https://klocwork.india.ti.com:8095
	$(KLOCWORK_SERVER_INSTALL_DIR)/bin/kwbuildproject --classic --url https://klocwork.india.ti.com:8095/GattinoBootROM_CPU2 --tables-directory temp_build/tables --force $(KLOCWORK_BUILD_SPEC_TEMPLATE_CPU2) --replace-path /developer/project/f28006x_ROM_dev_PG1.0/cpu2/f28006x_ROM=/f28006x_ROM
	$(eval STORED_BUILD_NAME := $(MODIFIED_BRANCH_NAME)_$(VERSION)_$(DATE))
	$(KLOCWORK_SERVER_INSTALL_DIR)/bin/kwadmin --url https://klocwork.india.ti.com:8095 load GattinoBootROM_CPU2 temp_build/tables --force --name "$(STORED_BUILD_NAME)"
	# @if [ "$(BRANCH_TYPE)" = "release" ] || [ "$(BRANCH_TYPE)" = "support" ]; then \
	#	python3 ../../../tools/markABuildToKeep.py -u $(KW_BUILD_USER_ID) -s India -p GattinoBootROM_CPU2 -b "${STORED_BUILD_NAME}";\
	#fi;\

update_version:
	@echo "Pushing incremented version to BitBucket..."
	$(ROOT)/tools/update_release.sh push_incremented_release_branch $(MAJOR_VERSION).$(MINOR_VERSION).$(PATCH_VERSION).xx $(VERSION_HEADER)

increment_version:
	$(ROOT)/tools/update_release.sh setVersionNumber ROM_BUILD_VERSION version.h $(NEXT_BUILD_VERSION)
