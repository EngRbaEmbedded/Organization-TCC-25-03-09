#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:43:20  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makerte.mak  $       $Revision:   1.8  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Create DSP and DSW files for Remote Tasks Environment       *
# *                                                                          *
# *  Contents:   this makefile is called by makegen.mak when REMOTASKS=ON    *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makerte.mak-arc $   
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.8            | minor syntax correction            
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.7            | Manage CPP extension files as C fil
#           |        |                | es                                 
# ----------+--------+----------------+-------------------------------------
#  11.08.03 | gde    | 1.6            | Add -fopt option in order to create
#           |        |                |  an option file for paths and flags
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.5            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.4            | Analyze PLG files Set 8bits alignme
#           |        |                | nt for lib_rte                     
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.3            | Unify 'Crlf' command for CYGWIN and
#           |        |                |  LINUX Update the output display   
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.2            | Support RTE library compilation on 
#           |        |                | command line                       
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.1   Jun 14 2002 18:04:42   gde
# Creation of SGT v1.1.1
# 
#    Rev 1.0   Apr 22 2002 19:03:18   gde
# Initial revision.
# 
# ****************************************************************************


DSP_PATH = ../rte


DSPFILE=$(DSP_PATH)/$(TARGET)/$(TARGET).dsp
DSWFILE=$(DSP_PATH)/$(TARGET)/$(TARGET).dsw

TMP_DSPFILE=$(DSP_PATH)/$(TARGET)/$(TARGET).tmp
RTE_STATUS_FILE	= $(DSP_PATH)/$(TARGET)/$(TARGET)_status.log


#------------------------------------------------------------------------------
# Define some variables for RTE template
#------------------------------------------------------------------------------
ifeq ($(USE_FILE_OPTION),ON)
	# Options for DSP file
	DSP_OPTIONS = 

	# Complete some paths for VisualStudio project syntax
	RTE_INCLUDE_PATH = 
	
	# Variables for options file for DSP
	RTE_FILE_OPTION = option.rte
	RTE_FULL_FILE_OPTION = @RTE_TREE$(RTE_FILE_OPTION)
	DSP_FILE_OPTION = $(PP_OPT_COMMON:%=/D \"%\")
	DSP_FILE_OPTION += $(PP_OPT_RTE:%=/D \"%\")
else
	# Options for DSP file
	DSP_OPTIONS = $(PP_OPT_COMMON:%=\\/D \"%\")
	DSP_OPTIONS += $(PP_OPT_RTE:%=\\/D \"%\")

	# Complete some paths for VisualStudio project syntax
	RTE_INCLUDE_PATH	= $(PATH_H_RTE:%=\\/I \"RTE_TREE%\")

	# Variables for options file for DSP
	RTE_FILE_OPTION = option.rte
	RTE_FULL_FILE_OPTION = 
	DSP_FILE_OPTION =
endif


ifeq ($(PROCESS),lib)
	DSP_TEMPLATE=$(SGT_DIR)/template/rte/lib.dsp
	DSP_RULE=make_dsp_for_lib
endif

ifeq ($(PROCESS),lib_rte)
	DSP_TEMPLATE=$(SGT_DIR)/template/rte/lib_rte.dsp
	DSP_RULE=make_dsp_for_lib
	# Set default compiler options
	C_OPTIONS_RTE = /Zp8
endif

ifeq ($(PROCESS),exe_rte)
	DSP_TEMPLATE=$(SGT_DIR)/template/rte/exe.dsp
	DSP_RULE=make_dsp_for_exe_rte
endif

RTE_RESOURCES_LIST_PATH = $(PATH_RTE_RESOURCES_LIST:%=\\/libpath:\"RTE_TREE%\")

# The separator character isn't understood by SED.
# So we redefine some paths with a specific separator : "SEP_DIR"
RTE_C_OPTIONS_SEP = $(subst /,SEP_DIR,$(C_OPTIONS_RTE))
RTE_RESOURCES_LIST_PATH_SEP = $(subst /,SEP_DIR,$(RTE_RESOURCES_LIST_PATH))
RTE_INCLUDE_PATH_SEP = $(subst /,SEP_DIR,$(RTE_INCLUDE_PATH))


#------------------------------------------------------------------------------
#	Création du fichier d'option pour Visual C++
#	Creation of option file for Visual C++
#------------------------------------------------------------------------------

make_option_file:
ifeq ($(USE_FILE_OPTION),ON)
	echo "$(PP_OPT_COMMON:%=/D \"%\")" > $(DSP_PATH)/$(RTE_FILE_OPTION)
	echo "$(PP_OPT_RTE:%=/D \"%\")" >> $(DSP_PATH)/$(RTE_FILE_OPTION);\
	echo "$(PATH_H_RTE:%=/I \"../%\")" >> $(DSP_PATH)/$(RTE_FILE_OPTION)
else
	$(RM) $(DSP_PATH)/$(RTE_FILE_OPTION)
endif

#------------------------------------------------------------------------------
#	Création du fichier projet (*.dsp) pour Visual C++
#	Creation of project file (*.dsp) for Visual C++
#------------------------------------------------------------------------------

make_dsp: make_option_file $(DSP_RULE)
		# Add sources files sections in dsp files
		echo "# Begin Group \"Source Files\"" >> $(DSPFILE);\
		echo " " >> $(DSPFILE);\
		echo "# PROP Default_Filter \"cpp;c;cxx;rc;def;r;odl;idl;hpj;bat\"" >> $(DSPFILE);\
		for I in $(SRC_C_LIST); do\
			for J in $(PATH_C_RTE); do\
				if [ -f $$J/$$I ];then\
					echo "# Begin Source File" >> $(DSPFILE);\
					echo " " >> $(DSPFILE);\
					echo "SOURCE= RTE_TREE$$J/$$I" >> $(DSPFILE);\
					echo "# End Source File" >> $(DSPFILE);\
					break;\
				fi\
			done\
		done
		for I in $(SRC_CPP_LIST); do\
			for J in $(PATH_C_RTE); do\
				if [ -f $$J/$$I ];then\
					echo "# Begin Source File" >> $(DSPFILE);\
					echo " " >> $(DSPFILE);\
					echo "SOURCE= RTE_TREE$$J/$$I" >> $(DSPFILE);\
					echo "# End Source File" >> $(DSPFILE);\
					break;\
				fi\
			done\
		done
		echo "# End Group" >> $(DSPFILE);\
		# Add header section
		echo "# Begin Group \"Header Files\"" >> $(DSPFILE);\
		echo " " >> $(DSPFILE);\
		# Add scenarii section
		echo "# PROP Default_Filter \"h;hpp;hxx;hm;inl\"" >> $(DSPFILE)
ifneq ($(SRC_MMI_SCENARIO_LIST),)
		echo "# End Group" >> $(DSPFILE)
		echo "# Begin Group \"Header Scenarii\"" >> $(DSPFILE);\
		echo " " >> $(DSPFILE);\
		echo "# PROP Default_Filter \"sce\"" >> $(DSPFILE)
		for I in $(SRC_MMI_SCENARIO_LIST);do\
			echo "# Begin Source File" >> $(DSPFILE);\
			echo " " >> $(DSPFILE);\
			echo "SOURCE= RTE_TREE$(OUT_DIR)/$$I" >> $(DSPFILE);\
			echo "# End Source File" >> $(DSPFILE);\
		done
endif
		echo "# End Group" >> $(DSPFILE);\
		echo "# End Target" >> $(DSPFILE);\
		echo "# End Project" >> $(DSPFILE);\
		echo " " >> $(DSPFILE);\
		$(SED) $(SGT_DIR)/cmd/rte_tree.sed $(DSPFILE) > $(TMP_DSPFILE);\
		sed -e"s/\(.\)\(RTE_TREE\)/\1..\//g" $(TMP_DSPFILE) > $(DSPFILE);\
		# Make sure that DSPFILE is in dos mode
		$(CRLF) -d $(DSPFILE);\
		# Clean environment
		$(RM) $(TMP_DSPFILE)


#------------------------------------------------------------------------------
#	Création du fichier projet (*.dsp) pour Visual C++
#	Creation of project file (*.dsp) for Visual C++
#------------------------------------------------------------------------------
make_dsp_for_lib :
		# Create TARGET directory if not exist
		$(MD) $(DSP_PATH)/$(TARGET)
ifeq ($(USE_ONLY_STACK_FOR_RTE),ON)
		echo "... Generate $(TARGET).dsp for RTE application (include only stack options)"
		echo "... Generate $(TARGET).dsp for RTE application (include only stack options)" >> $(RTE_STATUS_FILE)
else
		echo "... Generate $(TARGET).dsp RTE application"
		echo "... Generate $(TARGET).dsp RTE application" >> $(RTE_STATUS_FILE)
endif
		echo " "
		date >> $(RTE_STATUS_FILE);\
		echo " " >> $(RTE_STATUS_FILE);\
		# Start process
		$(RM) $(TMP_DSPFILE);\
		$(RM) $(DSPFILE);\
		# Complete some variables
		sed -e "s/MSVCDSP_TARGET/$(TARGET)/g" -e "s/MSVCDSP_INC_PATH/$(RTE_INCLUDE_PATH_SEP)/g" \
		-e "s/MSVCDSP_RTE_PP_OPTIONS/$(DSP_OPTIONS)/g" -e "s/MSVCDSP_C_OPTIONS/$(RTE_C_OPTIONS_SEP)/g" \
		-e "s/MSVCDSP_RTE_FILE_OPTIONS/$(RTE_FULL_FILE_OPTION)/g" $(DSP_TEMPLATE) > $(TMP_DSPFILE);\
		# Restore the separator character
		sed -e "s/SEP_DIR/\//g" $(TMP_DSPFILE) > $(DSPFILE)


#------------------------------------------------------------------------------
#	Création du fichier projet (*.dsp et *.dsw) pour Visual C++
#	Creation of project file (*.dsp and *.dsw) for Visual C++
#------------------------------------------------------------------------------
make_dsp_for_exe_rte :
		# Create TARGET directory if not exist
		$(MD) $(DSP_PATH)/$(TARGET)
ifeq ($(USE_ONLY_STACK_FOR_RTE),ON)
		echo "... Generate $(TARGET).dsp and $(TARGET).dsw for RTE application (include only stack options)"
		echo "... Generate $(TARGET).dsp and $(TARGET).dsw for RTE application (include only stack options)" >> $(RTE_STATUS_FILE)
else
		echo "... Generate $(TARGET).dsp and $(TARGET).dsw RTE application"
		echo "... Generate $(TARGET).dsp and $(TARGET).dsw RTE application" >> $(RTE_STATUS_FILE)
endif
		echo " "
		date >> $(RTE_STATUS_FILE);\
		echo " " >> $(RTE_STATUS_FILE);\
		# Start process
		$(RM) $(TMP_DSPFILE);\
		$(RM) $(DSPFILE);\
		$(RM) $(DSWFILE);\
		# Complete some variables
		sed -e "s/MSVCDSP_TARGET/$(TARGET)/g" -e "s/MSVCDSP_INC_PATH/$(RTE_INCLUDE_PATH_SEP)/g" \
		-e "s/MSVCDSP_RTE_PP_OPTIONS/$(DSP_OPTIONS)/g" -e "s/MSVCDSP_INPUT_PATH_LIB/$(RTE_RESOURCES_LIST_PATH_SEP)/g" \
		-e "s/MSVCDSP_INPUT_LIB/$(RTE_RESOURCES_LIST)/g" -e "s/MSVCDSP_C_OPTIONS/$(RTE_C_OPTIONS_SEP)/g" \
		-e "s/MSVCDSP_RTE_FILE_OPTIONS/$(RTE_FULL_FILE_OPTION)/g" $(DSP_TEMPLATE) > $(TMP_DSPFILE);\
		# Restore the separator character
		sed -e "s/SEP_DIR/\//g" $(TMP_DSPFILE) > $(DSPFILE);\
		# Build the DSW file
		echo "Microsoft Developer Studio Workspace File, Format Version 6.00" >> $(DSWFILE);\
		echo "# WARNING: DO NOT EDIT OR DELETE THIS WORKSPACE FILE!" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "###############################################################################" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "Project: \"$(TARGET)\"=..\\$(TARGET)\\$(TARGET).dsp - Package Owner=<4>" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "Package=<5>" >> $(DSWFILE);\
		echo "{{{" >> $(DSWFILE);\
		echo "}}}" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "Package=<4>" >> $(DSWFILE);\
		echo "{{{" >> $(DSWFILE)
ifeq ($(DSW_DEPENDENCIES),)
		echo "}}}" >> $(DSWFILE)
		echo " " >> $(DSWFILE);\
		echo "###############################################################################" >> $(DSWFILE)
else
		for I in $(DSW_DEPENDENCIES);do\
			echo "    Begin Project Dependency" >> $(DSWFILE);\
			echo "    Project_Dep_Name $$I" >> $(DSWFILE);\
			echo "    End Project Dependency" >> $(DSWFILE);\
		done;\
		echo "}}}" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "###############################################################################" >> $(DSWFILE);\
		for I in $(DSW_DEPENDENCIES);do\
			echo " " >> $(DSWFILE);\
			echo "Project: \"$$I\"=..\\$$I\\$$I.dsp - Package Owner=<4>" >> $(DSWFILE);\
			echo " " >> $(DSWFILE);\
			echo "Package=<5>" >> $(DSWFILE);\
			echo "{{{" >> $(DSWFILE);\
			echo "}}}" >> $(DSWFILE);\
			echo " " >> $(DSWFILE);\
			echo "Package=<4>" >> $(DSWFILE);\
			echo "{{{" >> $(DSWFILE);\
			echo "}}}" >> $(DSWFILE);\
			echo " " >> $(DSWFILE);\
			echo "###############################################################################" >> $(DSWFILE);\
		done
endif
		echo " " >> $(DSWFILE);\
		echo "Global:" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "Package=<5>" >> $(DSWFILE);\
		echo "{{{" >> $(DSWFILE);\
		echo "}}}" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "Package=<4>" >> $(DSWFILE);\
		echo "{{{" >> $(DSWFILE);\
		echo "}}}" >> $(DSWFILE);\
		echo " " >> $(DSWFILE);\
		echo "###############################################################################" >> $(DSWFILE);\
		# Make sure that DSWFILE is in dos mode
		$(CRLF) -d $(DSWFILE)

#------------------------------------------------------------------------------
#	Compilation d'une bibliothèque ou d'un binaire pour RTE
#	Compilation of a library or a binary for RTE
#------------------------------------------------------------------------------
build_lib_rte :
	# Create TARGET directory if not exist
	$(MD) $(DSP_PATH)/$(TARGET);\
	# Check if the dsp file exist and launch the compilation
	if ! [ -f $(DSPFILE) ];then\
		echo " Error : $(DSPFILE) is compulsory for the $(TARGET) compilation";\
		echo " Call 'make_rte $(TARGET) -dsp' SGT command to create it";\
		echo " ";\
		echo " Error : $(DSPFILE) is compulsory for the $(TARGET) compilation" >> $(RTE_STATUS_FILE);\
		echo " Call 'make_rte $(TARGET) -dsp' SGT command to create it" >> $(RTE_STATUS_FILE);\
		echo " " >> $(RTE_STATUS_FILE);\
	else\
		if [ $(MSDEV_OPT2) = /BUILD ];then\
			echo "... Creating $(TARGET_DSP) library for Remote Task Environment (mode : $(MSDEV_OPT))";\
			echo "... Creating $(TARGET_DSP) library for Remote Task Environment (mode : $(MSDEV_OPT)" >> $(RTE_STATUS_FILE);\
		else\
			if [ $(MSDEV_OPT2) = /REBUILD ];then\
				$(RM) $(DSP_PATH)/$(TARGET)/$(TARGET).plg;\
				echo "... Cleaning and compiling $(TARGET_DSP) library for Remote Task Environment (mode : $(MSDEV_OPT))";\
				echo "... Cleaning and compiling $(TARGET_DSP) library for Remote Task Environment (mode : $(MSDEV_OPT))" >> $(RTE_STATUS_FILE);\
			else\
				$(RM) $(DSP_PATH)/$(TARGET)/$(TARGET).plg;\
				echo "... Cleaning the $(TARGET_DSP) environment for Remote Task Environment (mode : $(MSDEV_OPT))";\
				echo "... Cleaning the $(TARGET_DSP) environment for Remote Task Environment (mode : $(MSDEV_OPT))" >> $(RTE_STATUS_FILE);\
			fi;\
		fi;\
		echo " ";\
		date >> $(RTE_STATUS_FILE);\
		echo " " >> $(RTE_STATUS_FILE);\
		if [ $(MSDEV_OPT) = ALL ];then\
			$(MSDEV_TOOL) $(DSPFILE) /MAKE "$(TARGET) - $(MSDEV_OPT)" $(MSDEV_OPT2);\
		else\
			$(MSDEV_TOOL) $(DSPFILE) /MAKE "$(TARGET) - Win32 $(MSDEV_OPT)" $(MSDEV_OPT2);\
		fi;\
	fi

#------------------------------------------------------------------------------
#	point d'entrée pour la gestion du déport de tâche (RTE)
#	start rule for remote task environment (RTE) management
#------------------------------------------------------------------------------
manage_rte: $(RTE_RULE)
	#---------------------------------------
	# Start process
	#---------------------------------------
	# Notify on screen
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(RTE_STATUS_FILE);\
	echo " " >> $(RTE_STATUS_FILE);\
	# Make sure that RTE_STATUS_FILE is in dos mode
	$(CRLF) -d $(RTE_STATUS_FILE)
