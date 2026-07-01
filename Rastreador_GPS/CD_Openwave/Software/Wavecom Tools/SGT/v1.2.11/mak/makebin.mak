#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:38:46  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makebin.mak  $       $Revision:   1.7  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Manage the binary creation                                  *
# *                                                                          *
# *  Contents:                                                               *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makebin.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.7            | Improve 'make_wpb_from_file rule'  
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.6            | Manage CPP extension files as C fil
#           |        |                | es.  Improve the temporary binary f
#           |        |                | iles management                    
# ----------+--------+----------------+-------------------------------------
#  14.01.04 | gde    | 1.5            | rename MODE_THUMB variable to CONVE
#           |        |                | RT_SYMBOL                          
# ----------+--------+----------------+-------------------------------------
#  15.10.03 | gde    | 1.4            | Update copy_lib rule : do not remov
#           |        |                | e old lib                          
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.3            | Improve binary log files           
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.2            | Archive output AXF files in order t
#           |        |                | o free some disk space Create hard 
#           |        |                | link instead of copy libraries (WAV
#           |        |                | ECOM usage only on Linux server)   
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.1            | Create a binary file just with obje
#           |        |                | cts and libraries files Remove redu
#           |        |                | ndant lines in symbol files        
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# 
# ****************************************************************************




#------------------------------------------------------------------------------
#	Edition des liens et génération du binaire
#	Links and generate the binary file
#------------------------------------------------------------------------------

# Default value for binary creation
# X-modem binary file is created from pro-64k.bin
MAKE_PRO64K=ON
MAKE_DWL_FROM_TARGET=OFF

ZIP_AXF_FILE=ON

# Binary log files
STATUS_BIN_LOG = $(TARGET)_bin.log
STATUS_64k_LOG = pro-64k_bin.log

#---------------------------------------
# Copy all libraries and objects files
#---------------------------------------
copy_lib :
	echo "    Copy all needed library and object files";\
	echo " ";\
	echo "    Copy all needed library and object files" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
ifneq ($(EXTERNAL_OBJ_LIST),)
	for I in $(EXTERNAL_OBJ_LIST);do\
		for J in $(PATH_EXT_OBJ); do\
			if [ -f $$J/$$I ];then\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I";\
				$(CP) $$J/$$I $(OUT_DIR)/$$I;\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
				break;\
			fi\
		done\
	done
endif
ifneq ($(EXTERNAL_LIB_LIST),)
	for I in $(EXTERNAL_LIB_LIST);do\
		for J in $(PATH_EXT_LIB); do\
			if [ -f $$J/$$I ];then\
				echo " Make links $$J/$$I $(OUT_DIR)/$$I";\
				$(CP_LN) $$J/$$I $(OUT_DIR)/$$I;\
				echo " Make links $$J/$$I $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
				break;\
			fi\
		done\
	done
endif
	# Notify on screen
	echo "---------------------------------------";\
	echo " "
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


make_single_bin :
	# Notify on screen
	echo "... Link step in progress ...";\
	echo " ";\
	# Notify in log file
	echo "... Link step in progress ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	#---------------------------------------
	# Create temporary list of files
	#---------------------------------------
	$(RM) $(TARGET)_link.tmp
ifneq ($(SRC_C_LIST),)
	for I in $(OBJ_LIST);do\
		echo $$I >> $(TARGET)_link.tmp;\
	done
else
ifneq ($(SRC_ASM_LIST),)
		for I in $(OBJ_LIST);do\
			echo $$I >> $(TARGET)_link.tmp;\
		done
else
ifneq ($(SRC_C_LIST_FROM_CSN),)
			for I in $(OBJ_LIST);do\
				echo $$I >> $(TARGET)_link.tmp;\
			done
else
ifneq ($(SRC_CPP_LIST),)
				for I in $(OBJ_LIST);do\
					echo $$I >> $(TARGET)_link.tmp;\
				done
endif
endif
endif
endif
ifneq ($(EXTERNAL_OBJ_LIST),)
		for I in $(EXTERNAL_OBJ_LIST);do\
			echo $$I >> $(TARGET)_link.tmp;\
		done
endif
ifneq ($(EXTERNAL_LIB_LIST),)
		for I in $(EXTERNAL_LIB_LIST);do\
			echo $$I >> $(TARGET)_link.tmp;\
		done
endif
	#---------------------------------------
	# Make $(TARGET).bin
	#---------------------------------------
	echo " "
	echo "... Link $(TARGET).bin ...";\
	echo " ";\
	echo " " >> $(STATUS_FILE);\
	echo "... Link $(TARGET).bin ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	$(RM) $(TARGET).bin;\
	export $(COMPILER_LICENSE);\
	$(LINK_PROLIB)
	if [ $(ELF_COMPLIANT) = ON ];then\
		echo "    Extract $(TARGET).bin from $(TARGET).axf (or from $(TARGET).elf if Gcc ARM compiler is used)";\
		echo "    Extract $(TARGET).bin from $(TARGET).axf (or from $(TARGET).elf if Gcc ARM compiler is used)" >> $(STATUS_FILE);\
		export $(COMPILER_LICENSE);\
		$(PROLIB_TO_BIN);\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
	fi;\
	if [ $(MAKE_BACKTRACE_FILE) = ON ];then\
		echo "    Extract backtraces.axf from $(TARGET).axf";\
		echo "    Extract backtraces.axf from $(TARGET).axf" >> $(STATUS_FILE);\
		$(ELF_TO_BACKTRACE) $(TARGET).axf backtraces.axf;\
	fi;\
	if [ $(CONVERT_SYMBOL) = ON ];then\
		echo "    Update symbol file -> $(OUT_DIR)/s";\
		echo "    Update symbol file -> $(OUT_DIR)/s" >> $(STATUS_FILE);\
		$(RM) $(OUT_DIR)/s;\
		$(NM_CMD);\
		$(MV) $(OUT_DIR)/s $(OUT_DIR)/s.tmp;\
		$(AWK) $(SGT_DIR)/cmd/sort.awk $(OUT_DIR)/s.tmp > $(OUT_DIR)/s;\
	fi;\
	# Compress binary file for DWLWIN app
	echo "    Compress $(TARGET).bin to $(TARGET).wpb for DWLWIN application";\
	echo "    Compress $(TARGET).bin to $(TARGET).wpb for DWLWIN application" >> $(STATUS_FILE)
ifneq ($(PACK_BIN_OPTIONS),)
	$(PACK_BIN) $(PACK_BIN_OPTIONS) $(TARGET).bin
else
	$(PACK_BIN) $(TARGET).bin
endif
ifeq ($(ZIP_AXF_FILE),ON)
	# Compress AXF file in ZIP format
	echo "    Compress $(TARGET).axf to $(TARGET)_axf.zip in ZIP format"
	echo "    Compress $(TARGET).axf to $(TARGET)_axf.zip in ZIP format" >> $(STATUS_FILE);\
	$(ZIP_TOOL) -j $(TARGET)_axf.zip $(TARGET).axf
endif
	# Make sure that symbol file is in dos mode
	$(CRLF) -d $(OUT_DIR)/s
	$(CAT) $(TARGET)_err_lnk.tmp >> $(STATUS_BIN_LOG);\
	echo " " >> $(STATUS_BIN_LOG);\
	echo "---------------------------------------" >> $(STATUS_BIN_LOG);\
	echo " Generation done with SGT $(SGT_VER)" >> $(STATUS_BIN_LOG);\
	echo "---------------------------------------" >> $(STATUS_BIN_LOG);\
	#---------------------------------------
	# Delete tmp file
	#---------------------------------------
	$(RM) $(TMP_STATUS_FILE);\
	$(RM) $(TARGET)_link.tmp;\
	$(RM) $(TARGET)_err_lnk.tmp
ifeq ($(ZIP_AXF_FILE),ON)
	$(RM) $(TARGET).axf
endif
	# Notify on screen
	echo " "
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


pro64k_bin :
ifeq ($(MAKE_PRO64K),ON)
	#---------------------------------------
	# Make pro-64k.bin
	#---------------------------------------
	echo " ";\
	echo "... Link pro-64k.bin ...";\
	echo " ";\
	echo " " >> $(STATUS_FILE);\
	echo "... Link pro-64k.bin ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	#---------------------------------------
	# Create temporary list of files
	#---------------------------------------
	$(RM) $(TARGET)_link.tmp
ifneq ($(SRC_C_LIST),)
	for I in $(OBJ_LIST);do\
		echo $$I >> $(TARGET)_link.tmp;\
	done
else
ifneq ($(SRC_ASM_LIST),)
		for I in $(OBJ_LIST);do\
			echo $$I >> $(TARGET)_link.tmp;\
		done
else
ifneq ($(SRC_C_LIST_FROM_CSN),)
			for I in $(OBJ_LIST);do\
				echo $$I >> $(TARGET)_link.tmp;\
			done
else
ifneq ($(SRC_CPP_LIST),)
				for I in $(OBJ_LIST);do\
					echo $$I >> $(TARGET)_link.tmp;\
				done
endif
endif
endif
endif
ifneq ($(EXTERNAL_OBJ_LIST),)
		for I in $(EXTERNAL_OBJ_LIST);do\
			echo $$I >> $(TARGET)_link.tmp;\
		done
endif
ifneq ($(EXTERNAL_LIB_LIST),)
		for I in $(EXTERNAL_LIB_LIST);do\
			echo $$I >> $(TARGET)_link.tmp;\
		done
endif
	#---------------------------------------
	# Make temporary pro-64k.bin
	#---------------------------------------
	$(RM) pro-64k.bin;\
	export $(COMPILER_LICENSE);\
	$(LINK_PRO64K)
	if [ $(ELF_COMPLIANT) = ON ];then\
		echo "    Extract pro-64k.bin from pro-64k.axf";\
		echo "    Extract pro-64k.bin from pro-64k.axf" >> $(STATUS_FILE);\
		export $(COMPILER_LICENSE);\
		$(PRO64K_TO_BIN);\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
	fi;\
	if [ $(MAKE_BACKTRACE_FILE) = ON ];then\
		echo "    Extract backtraces64k.axf from pro-64k.axf";\
		echo "    Extract backtraces64k.axf from pro-64k.axf" >> $(STATUS_FILE);\
		$(ELF_TO_BACKTRACE) pro-64k.axf backtraces64k.axf;\
	fi;\
	if [ $(CONVERT_SYMBOL) = ON ];then\
		echo "    Update symbol file -> $(OUT_DIR)/s64k";\
		echo "    Update symbol file -> $(OUT_DIR)/s64k" >> $(STATUS_FILE);\
		$(RM) $(OUT_DIR)/s64k;\
		$(NM_CMD_64K);\
		$(MV) $(OUT_DIR)/s64k $(OUT_DIR)/s64k.tmp;\
		$(AWK) $(SGT_DIR)/cmd/sort.awk $(OUT_DIR)/s64k.tmp > $(OUT_DIR)/s64k;\
	fi
ifeq ($(ZIP_AXF_FILE),ON)
	# Compress AXF file in ZIP format
	echo "    Compress pro-64k.axf to pro-64k_axf.zip in ZIP format"
	echo "    Compress pro-64k.axf to pro-64k_axf.zip in ZIP format" >> $(STATUS_FILE);\
	$(ZIP_TOOL) -j pro-64k_axf.zip pro-64k.axf
endif
	# Make sure that symbol file is in dos mode
	$(CRLF) -d $(OUT_DIR)/s64k
	$(CAT) $(OUT_DIR)/64k_err_lnk.tmp >> $(STATUS_64k_LOG);\
	echo " " >> $(STATUS_64k_LOG);\
	echo "---------------------------------------" >> $(STATUS_64k_LOG);\
	echo " Generation done with SGT $(SGT_VER)" >> $(STATUS_64k_LOG);\
	echo "---------------------------------------" >> $(STATUS_64k_LOG)
	#---------------------------------------
	# Delete tmp file
	#---------------------------------------
ifeq ($(ZIP_AXF_FILE),ON)
	$(RM) pro-64k.axf
endif
	$(RM) $(TARGET)_link.tmp
	$(RM) $(TARGET)_err_lnk.tmp;\
	$(RM) $(OUT_DIR)/64k_err_lnk.tmp
endif


#------------------------------------------------------------------------------
#	Génération du fichier pro-dwl.bin
#	Genrate pro-dwl.bin file
#------------------------------------------------------------------------------
make_bin_with_dwl : pro64k_bin
ifeq ($(MAKE_PRO64K),ON)
	#---------------------------------------
	# Make pro-dwl.bin
	#---------------------------------------
	# Get the XMODEM downloader utility (dwl.bin) and make it grown to 64 Kb
	echo "    Get dwl.bin and make it grown up to 64 Kb";\
	echo "    Get dwl.bin and make it grown up to 64 Kb" >> $(STATUS_FILE);\
	echo "    Copy $(PATH_X_MODEM_DWL)/dwl.bin $(OUT_DIR)/dwl.bin";\
	$(CP) $(PATH_X_MODEM_DWL)/dwl.bin $(OUT_DIR)/dwl.bin;\
	echo "    Copy $(PATH_X_MODEM_DWL)/dwl.bin $(OUT_DIR)/dwl.bin" >> $(STATUS_FILE);\
	$(GROW64K);\
	# Add a checksum to pro-64k.bin before create pro-dwl.bin
	$(CP) pro-64k.bin pro-64k.sgt;\
	$(ADDCHK) pro-64k.sgt;\
	# Create pro-dwl.bin
	echo " ";\
	echo "---------------------------------------";\
	echo "... Build pro-dwl.bin ...";\
	echo " ";\
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo "... Build pro-dwl.bin ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	$(RM) pro-dwl.bin;\
	$(CAT) dwl.bin pro-64k.sgt > pro-dwl.bin;\
	# Compress binary file for DWLWIN app
	echo "    Compress pro-dwl.bin to pro-dwl.wpb for DWLWIN application";\
	echo "    Compress pro-dwl.bin to pro-dwl.wpb for DWLWIN application" >> $(STATUS_FILE)
ifneq ($(PACK_BIN_OPTIONS),)
	$(PACK_BIN) $(PACK_BIN_OPTIONS) pro-dwl.bin
else
	$(PACK_BIN) pro-dwl.bin
endif
	#---------------------------------------
	# Delete tmp file
	#---------------------------------------
	echo " "
	echo "    Remove $(OUT_DIR)/dwl.bin";\
	$(RM) $(OUT_DIR)/dwl.bin;\
	echo " " >> $(STATUS_FILE);\
	echo "    Remove $(OUT_DIR)/dwl.bin" >> $(STATUS_FILE);\
	$(RM) 64k_err_lnk.tmp;\
	$(RM) dwl.bin;\
	$(RM) pro-64k.sgt;\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
endif


make_all_bin : make_single_bin make_bin_with_dwl


make_bin_to_dwl : make_bin_to_dwl_from_target make_bin_to_dwl_from_pro64k


#------------------------------------------------------------------------------
#	Génération du fichier $(TARGET).dwl (format XMODEM de $(TARGET).bin)
#	Genrate $(TARGET).dwl file (XMODEM form of $(TARGET).bin)
#------------------------------------------------------------------------------
make_bin_to_dwl_from_target :
ifeq ($(MAKE_DWL_FROM_TARGET),ON)
	# Notify on screen
	echo " ";\
	echo "... Create binary in X-MODEM format from $(TARGET).bin ...";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Create binary in X-MODEM format from $(TARGET).bin ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	#---------------------------------------
	# Build $(TARGET).dwl
	#---------------------------------------
	$(RM) genBin.trc;\
	# Add a checksum to $(TARGET).bin before create $(TARGET).dwl
	$(CP) $(TARGET).bin $(TARGET).sgt;\
	$(ADDCHK) $(TARGET).sgt;\
	echo " ";\
	echo "---------------------------------------";\
	echo "... Build $(TARGET).dwl ...";\
	echo " ";\
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo "... Build $(TARGET).dwl ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	$(GENBIN) -bin $(TARGET).sgt -dwl $(TARGET).dwl $(GENBIN_OPTIONS);\
	$(CAT) genBin.trc >> $(STATUS_FILE);\
	#---------------------------------------
	# Delete tmp file
	#---------------------------------------
	$(RM) $(TMP_STATUS_FILE);\
	$(RM) $(TARGET).sgt;\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
endif


make_bin_to_dwl_from_pro64k : pro64k_bin
ifeq ($(MAKE_DWL_FROM_TARGET),OFF)
ifeq ($(MAKE_PRO64K),ON)
	# Notify on screen
	echo " ";\
	echo "... Create binary in X-MODEM format from pro-64k.bin ...";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Create binary in X-MODEM format from pro-64k.bin ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	#---------------------------------------
	# Build $(TARGET).dwl
	#---------------------------------------
	$(RM) genBin.trc;\
	# Add a checksum to pro-64k.bin before create pro-64k.dwl
	$(CP) pro-64k.bin pro-64k.sgt;\
	$(ADDCHK) pro-64k.sgt;\
	$(GENBIN) -bin pro-64k.sgt -dwl pro-64k.dwl $(GENBIN_OPTIONS);\
	$(CAT) genBin.trc >> $(STATUS_FILE);\
	echo " ";\
	echo "... Build $(TARGET).dwl ...";\
	echo " " >> $(STATUS_FILE);\
	echo "... Build $(TARGET).dwl ..." >> $(STATUS_FILE);\
	$(RM) $(TARGET).dwl;\
	$(CAT) pro-64k.dwl w.dwl > $(TARGET).dwl;\
	#---------------------------------------
	# Delete tmp file
	#---------------------------------------
	$(RM) $(TMP_STATUS_FILE);\
	$(RM) pro-64k.dwl;\
	$(RM) pro-64k.sgt;\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
endif
endif


# Variable defined in create_bin script (-wpb option)
PACK_BIN_FILE=
PACK_BIN_BASE=
PACK_BIN_KEY=
PACK_BIN_NOFOOTER=

	# Compress binary file for DWLWIN app
make_wpb_from_file:
	# Notify on screen
	echo " ";\
	echo "... Compress $(PACK_BIN_FILE) to WPB format for DWLWIN application ...";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Compress $(PACK_BIN_FILE) to WPB format for DWLWIN application ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	$(PACK_BIN) -b $(PACK_BIN_BASE) -t $(PACK_BIN_KEY) $(PACK_BIN_NOFOOTER) $(PACK_BIN_FILE);\
	echo "$(PACK_BIN) -b $(PACK_BIN_BASE) -t $(PACK_BIN_KEY) $(PACK_BIN_NOFOOTER) $(PACK_BIN_FILE)";\
	echo "$(PACK_BIN) -b $(PACK_BIN_BASE) -t $(PACK_BIN_KEY) $(PACK_BIN_NOFOOTER) $(PACK_BIN_FILE)" >> $(STATUS_FILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


# Variable defined in create_bin script (-fdwl option)
GENBIN_DWL_FILE=
GENBIN_DWL_HEADER=
GENBIN_DWL_ADDRESS=

make_bin_to_dwl_from_any_file:
	# Notify on screen
	echo " ";\
	echo "... Convert $(GENBIN_DWL_FILE) in X-MODEM format ...";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Convert $(GENBIN_DWL_FILE) in X-MODEM format ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	#---------------------------------------
	# Build $(TARGET).dwl
	#---------------------------------------
	$(RM) genBin.trc
ifneq ($(GENBIN_DWL_ADDRESS),)
	$(GENBIN) -bin $(GENBIN_DWL_FILE) -dwl $(GENBIN_DWL_FILE).dwl -header $(GENBIN_DWL_HEADER) -adr $(GENBIN_DWL_ADDRESS)
else
	$(GENBIN) -bin $(GENBIN_DWL_FILE) -dwl $(GENBIN_DWL_FILE).dwl -header $(GENBIN_DWL_HEADER)
endif
	$(CAT) genBin.trc >> $(STATUS_FILE);\
	echo " ";\
	echo "... Build $(GENBIN_DWL_FILE).dwl ...";\
	echo " " >> $(STATUS_FILE);\
	echo "... Build $(GENBIN_DWL_FILE).dwl ..." >> $(STATUS_FILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)

