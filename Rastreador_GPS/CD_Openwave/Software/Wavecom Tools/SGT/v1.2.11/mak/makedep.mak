# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:40:52  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makedep.mak  $       $Revision:   1.13  $          
# *--------------------------------------------------------------------------*
# *  Scope   :   Construction of dependencies                                *
# *                                                                          *
# *  Contents:   Manage ASM and C dependence                                 *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                 *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makedep.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.13           | Fixe cpp with asm dependency proble
#           |        |                | m                                  
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.12           | Manage CPP extension files as C fil
#           |        |                | es                                 
# ----------+--------+----------------+-------------------------------------
#  05.11.03 | gde    | 1.11           | Make the output scenario C file gen
#           |        |                | eric via the SCE_MMI_FILE variable 
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.10           | Support GCC ARM for Open AT        
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.9            | Add Fastdep support (not active yet
#           |        |                | )                                  
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.8            | Unify 'Crlf' command for CYGWIN and
#           |        |                |  LINUX                             
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.7            | Add TARGET.mak variables in environ
#           |        |                | ment                               
# ----------+--------+----------------+-------------------------------------
#  15.11.02 | gde    | 1.6            | Corrects CSN mangement             
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.5            | Check and update CSN rules         
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.4            | Add CSN dependancies               
# ----------+--------+----------------+-------------------------------------
#  15.07.02 | gde    | 1.3            | Correction of ASM dependancies with
#           |        |                |  Linux and ADS ans JS 3.51         
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.2   Jun 14 2002 18:04:42   gde
# Creation of SGT v1.1.1
# 
#    Rev 1.1   Apr 22 2002 19:03:48   gde
# Coeur de SGT. Makefile au standard GNU
# 
#    Rev 1.0   Jan 29 2002 12:01:06   gde
# Initial revision.
# 
# 8     23/07/01 16:45 Gde
# Mise à jour de la procedure d'archive
# Mise à jour de l'édition des liens
# 
# 7     16/07/01 10:49 Gde
# Creation of the new generation chain for the WAVECOM embeded soft
# 
# 6     16/07/01 10:37 Gde
# ****************************************************************************




.SUFFIXES : .asm .s .c .cpp .o .i .h .dep .csn

MAK_DIR = ../mak
OUT_DIR = ../out
CSN_OUT = ../csn_out

#------------------------------------------------------------------------------
# Fichiers MakeFile utilisateurs
# Users Makefile files
#------------------------------------------------------------------------------
# include some paths
include $(MAK_DIR)/$(TYPE).mak

# Flags for C compiler
include $(MAK_DIR)/options.mak

# Library/Binary module name
ifneq ($(USE_TARGET_FILE),OFF)
	include ../mak/$(TARGET).mak
endif

#------------------------------------------------------------------------------
# Fichiers MakeFile non utilisateurs
# None users Makefile files
#------------------------------------------------------------------------------
include $(SGT_DIR)/mak/tools.mak

#------------------------------------------------------------------------------
# Declaration des variables communes
# Common variables declaration 
#------------------------------------------------------------------------------
DEPFILE		= $(OUT_DIR)/$(TARGET).dep
ASM_DEPFILE	= $(OUT_DIR)/$(TARGET)_asm.dep
CPP_DEPFILE	= $(OUT_DIR)/$(TARGET)_cpp.dep
C_FROM_CSN_DEPFILE	= $(OUT_DIR)/$(TARGET)_csn.tmp

TMP_DEPFILE	= $(OUT_DIR)/depend.tmp
ERR_DEPFILE	= $(OUT_DIR)/depend_err.tmp

STATUS_FILE	= $(OUT_DIR)/$(TARGET)_status.log

MAKEDEP		= $(MAKE_DEP) $(DEP_OPTIONS)

ifeq ($(COMPILER_LICENSE),)
	COMPILER_LICENSE=none
endif

# VPATH configuration

    # ASM dependencies
ifeq ($(DEP_RULE),depend_asm)
	VPATH = $(PATH_ASM:%=:%)
endif

    # C dependencies
ifeq ($(DEP_RULE),depend_c)
ifneq ($(SRC_C_LIST_FROM_CSN),)
		VPATH = $(PATH_C:%=:%) $(CSN_OUT:%=:%)
else
		VPATH = $(PATH_C:%=:%)
endif

	# Manage scenario parameters
ifeq ($(SCE_MMI_FILE),)
		SCE_MMI_FILE=mmi_scen.c
endif
ifneq ($(SRC_MMI_SCENARIO_LIST),)
		SRC_C_LIST += $(SCE_MMI_FILE)
endif
endif

    # CPP dependencies
ifeq ($(DEP_RULE),depend_cpp)
		VPATH = $(PATH_C:%=:%)
endif

    # C from CSN dependencies
ifeq ($(DEP_RULE),depend_c_from_csn)
	# add csn out directory to PATH_C and PATH_H for the dependancies CSN1 process
	VPATH = $(PATH_C:%=:%) $(CSN_OUT:%=:%)
endif

#------------------------------------------------------------------------------
# Declare some variables for depend_asm rule
#------------------------------------------------------------------------------
ifeq ($(OS_TYPE),$(OS_SGT))
	# ASM include path (dos syntax)
	INC_ASM = `echo $(PATH_I) | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed | sed -e "s/  */,/g"`
else
ifeq ($(COMPILER),oneca_35)
	INC_TMP = $(PATH_I:$(DEV_REF)%=$(DRIVE_LETTER_FOR_ASM_PATH):$(DEV_REF)%)
	INC_ASM = `echo $(INC_TMP) | sed -e "s/  */,/g"`
else
ifeq ($(COMPILER),onecat35)
	INC_TMP = $(PATH_I:$(DEV_REF)%=$(DRIVE_LETTER_FOR_ASM_PATH):$(DEV_REF)%)
	INC_ASM = `echo $(INC_TMP) | sed -e "s/  */,/g"`
else
		INC_TMP = $(PATH_I)
		INC_ASM = `echo $(INC_TMP) | sed -e "s/  */,/g"`
endif
endif
endif

ASM_OBJ = $(SRC_ASM_LIST:.asm=.o) $(SRC_ASM_LIST:.s=.o)

ifeq ($(OS_TYPE),$(OS_SGT))
	ASM_LIST = `echo $^ | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed`
else
ifeq ($(COMPILER),oneca_35)
		ASM_LIST_TMP = `echo $^`
		ASM_LIST = $(ASM_LIST_TMP:$(DEV_REF)%=$(DRIVE_LETTER_FOR_ASM_PATH):$(DEV_REF)%)
else
		ASM_LIST_TMP = `echo $^`
		ASM_LIST = $(ASM_LIST_TMP)
endif
endif

#------------------------------------------------------------------------------
# Declare some variables for depend_c rule
#------------------------------------------------------------------------------
# Used by GCC in CYGWIN
C_LIST = `echo $^ | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed`
CPP_LIST = `echo $^ | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed`

# Used by FASTDEP in CYGWIN
#C_LIST = `echo $^`

ifeq ($(OS_TYPE),$(OS_SGT))
	# Cygwin process
	CRLF_OS = $(CRLF) -d
else
	# Linux process
	CRLF_OS = $(CRLF) -u
endif


#------------------------------------------------------------------------------
#	Recherche des dépendances
#	Search dependencies
#------------------------------------------------------------------------------
depend : $(DEP_RULE)
	# Notify on screen
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


#------------------------------------------------------------------------------
#	Dépendances pour les fichiers *.asm
#	Dependencies for *.asm files
#------------------------------------------------------------------------------
depend_asm : $(SRC_ASM_LIST)
	# Remove some temporary and output files if exist
	$(RM) $(ASM_DEPFILE)
ifeq ($(SRC_C_LIST),)
ifeq ($(SRC_CPP_LIST),)
	$(RM) $(DEPFILE)
endif
endif
	$(RM) $(TMP_DEPFILE)
	# Notify on screen
	echo "... Dependency graph on assembler files is being built ...";\
	echo "    $(ASM_DEPFILE)";\
	# Notify in log file
	echo "... Creation of assembler dependency graph : $(ASM_DEPFILE)" >> $(STATUS_FILE);\
	echo "    $(ASM_DEPFILE)" >> $(STATUS_FILE);\
	date >> $(STATUS_FILE)
	# Start process
	# Create dependencies for each asm file
ifeq ($(COMPILER),gcc_arm)
	# Specific Gcc ARM compiler
	for I in $(ASM_LIST); do\
		export $(COMPILER_LICENSE);\
		$(COMPILER_DIR)/arm-elf-as -W -I $(INC_ASM) --MD $(ASM_DEPFILE) $$I -o /dev/null -Z;\
		$(CRLF_OS) $(ASM_DEPFILE);\
		$(AWK) $(SGT_DIR)/cmd/update_dep_asm.awk $(ASM_DEPFILE) >> $(TMP_DEPFILE);\
	done
else
	# ADS / JS compiler
	for I in $(ASM_LIST); do\
		export $(COMPILER_LICENSE);\
		$(AS) $(ASFLAGS) -i $(INC_ASM) -d $(ASM_DEPFILE) -e $(ERR_DEPFILE) $$I;\
		$(CAT) $(ERR_DEPFILE) >> $(STATUS_FILE);\
		$(CRLF_OS) $(ASM_DEPFILE);\
		$(SED) $(SGT_DIR)/cmd/asm_dep_ux.sed $(ASM_DEPFILE) | $(SED) $(SGT_DIR)/cmd/rm_last_slash.sed >> $(TMP_DEPFILE);\
	done
endif
	# Delete multiple object declarations and create asm dependencies file.
	# Then add it to main dependencies file.
	$(CRLF_OS) $(TMP_DEPFILE)
	$(AWK) $(SGT_DIR)/cmd/sort_asm.awk $(TMP_DEPFILE) > $(ASM_DEPFILE)
ifneq ($(OS_TYPE),$(OS_SGT))
ifeq ($(COMPILER),oneca_35)
		# Substitute letter drive by the real linux directory
		$(MV) $(ASM_DEPFILE) $(TMP_DEPFILE)
		sed -e "s/$(DRIVE_LETTER_FOR_ASM_PATH)://g" $(TMP_DEPFILE) > $(ASM_DEPFILE)
endif
endif
	$(CRLF_OS) $(ASM_DEPFILE)
	$(CAT) $(ASM_DEPFILE) >> $(DEPFILE);\
	echo "    Add $(ASM_DEPFILE) to $(DEPFILE)";\
	echo "    Add $(ASM_DEPFILE) to $(DEPFILE)" >> $(STATUS_FILE);\
	# Delete temporary files
	$(RM) $(ERR_DEPFILE);\
	$(RM) $(TMP_DEPFILE);\
	$(RM) $(ASM_DEPFILE);\
	# Delete object files which have been made from .asm files
	# They will be created after the filtering process
	for I in $(ASM_OBJ); do\
		$(RM) $$I;\
	done


#------------------------------------------------------------------------------
#	Dépendances pour les fichiers *.c
#	Dependencies for *.c files
#------------------------------------------------------------------------------
depend_c : $(SRC_C_LIST)
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo "... Dependency graph is being built ...";\
	echo "    $(DEPFILE)";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	echo "... Creation of dependency graph : $(DEPFILE)" >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Start process
	$(MAKEDEP) $(CPPFLAGS) $(C_LIST) > $(DEPFILE)
ifeq ($(OS_TYPE),$(OS_SGT))
	$(SED) $(SGT_DIR)/cmd/dos2ux.sed $(DEPFILE) > $(TMP_DEPFILE)
	$(MV) $(TMP_DEPFILE) $(DEPFILE)
endif


#------------------------------------------------------------------------------
#	Dépendances pour les fichiers *.cpp
#	Dependencies for *.cpp files
#------------------------------------------------------------------------------
depend_cpp : $(SRC_CPP_LIST)
	# Remove temporary file if exist
	$(RM) $(CPP_DEPFILE);\
	$(RM) $(TMP_DEPFILE);\
	# Notify on screen
	echo " ";\
	echo "... Dependency graph on CPP files is being built ...";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Dependency graph on CPP files is being built ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	# Start process
	$(MAKEDEP) $(CPPFLAGS) $(CPP_LIST) > $(CPP_DEPFILE)
ifeq ($(OS_TYPE),$(OS_SGT))
	$(SED) $(SGT_DIR)/cmd/dos2ux.sed $(CPP_DEPFILE) > $(TMP_DEPFILE)
	$(MV) $(TMP_DEPFILE) $(CPP_DEPFILE)
endif
	$(CAT) $(CPP_DEPFILE) >> $(DEPFILE)
	echo "    Add $(CPP_DEPFILE) to $(DEPFILE)";\
	echo "    Add $(CPP_DEPFILE) to $(DEPFILE)" >> $(STATUS_FILE);\
	# Delete temporary files
	$(RM) $(TMP_DEPFILE);\
	$(RM) $(CPP_DEPFILE)


#------------------------------------------------------------------------------
#	Dépendances pour les fichiers *.c issu des *.csn
#	Dependencies for *.c files from csn files generation
#------------------------------------------------------------------------------
depend_c_from_csn : $(SRC_C_LIST_FROM_CSN)
	# Remove temporary file if exist
	$(RM) $(C_FROM_CSN_DEPFILE);\
	$(RM) $(TMP_DEPFILE);\
	# Notify on screen
	echo " ";\
	echo "... Dependency graph on C files from CSN files is being built ...";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Dependency graph on C files from CSN files is being built ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	# Start process
	$(MAKEDEP) $(CPPFLAGS) $(C_LIST) > $(C_FROM_CSN_DEPFILE)
ifeq ($(OS_TYPE),$(OS_SGT))
	$(SED) $(SGT_DIR)/cmd/dos2ux.sed $(C_FROM_CSN_DEPFILE) > $(TMP_DEPFILE)
	$(MV) $(TMP_DEPFILE) $(C_FROM_CSN_DEPFILE)
endif
	$(CAT) $(C_FROM_CSN_DEPFILE) >> $(DEPFILE)
	echo "    Add $(C_FROM_CSN_DEPFILE) to $(DEPFILE)";\
	echo "    Add $(C_FROM_CSN_DEPFILE) to $(DEPFILE)" >> $(STATUS_FILE);\
	# Delete temporary files
	$(RM) $(TMP_DEPFILE);\
	$(RM) $(C_FROM_CSN_DEPFILE)
