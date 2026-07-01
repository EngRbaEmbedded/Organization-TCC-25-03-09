# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:43:44  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makesce.mak  $       $Revision:   1.8  $          
# *--------------------------------------------------------------------------*
# *  Scope   :   Construction of dependencies                                *
# *                                                                          *
# *  Contents:   Manage SCE dependancies                                     *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makesce.mak-arc $   
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.8            | Add 'clean_sce_resources' rule     
# ----------+--------+----------------+-------------------------------------
#  05.11.03 | gde    | 1.7            | Make the output scenario C file gen
#           |        |                | eric via the SCE_MMI_FILE variable 
# ----------+--------+----------------+-------------------------------------
#  04.07.03 | gde    | 1.6            | Update compile_mmi_scen rule Move S
#           |        |                | CE_OPTIONS variable to customer.mak
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.5            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.4            | Improve dependancies on scenario   
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.3            | Update 'Date' field in header file 
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.2            | Add TARGET.mak variables in environ
#           |        |                | ment Support YSC compiler in Linux 
#           |        |                | native                             
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.1            | Rename the dependancy scenarii file
#           |        |                | name                               
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.0   Jun 14 2002 18:03:54   gde
# Initial revision.
# 
# 
# ****************************************************************************




.SUFFIXES : .sce .c

MAK_DIR = ../mak
OUT_DIR = ../out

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
SCE_DEPFILE = $(OUT_DIR)/$(TARGET)_sce.dep
TMP_DEPFILE = $(OUT_DIR)/depend.tmp
ERR_DEPFILE = $(OUT_DIR)/depend_err.tmp
STATUS_FILE = $(OUT_DIR)/$(TARGET)_status.log


ifeq ($(SCE_RULE),depend_sce)
	VPATH = $(PATH_SCE:%=:%)
endif

ifeq ($(SCE_RULE),compile_scenarii)
	VPATH = $(OUT_DIR:%=:%)
	SCE_LIST_REF =
	-include $(SCE_DEPFILE)
endif

ifeq ($(SCE_MMI_FILE),)
	SCE_MMI_FILE=mmi_scen.c
endif

OBJ_SCE_MMI_FILE = $(SCE_MMI_FILE:.c=.o)

#------------------------------------------------------------------------------
#	Recherche des dépendances
#	Search dependencies
#------------------------------------------------------------------------------
make_sce : $(SCE_RULE)
	# Notify on screen
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE)


#------------------------------------------------------------------------------
#	Dépendances pour les fichiers *.sce
#	Dependencies for *.sce files
#------------------------------------------------------------------------------

SCE_LIST = `echo $^`

depend_sce : $(SRC_MMI_SCENARIO_LIST)
	# Remove temporary file if exist
	$(RM) $(TMP_DEPFILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo "... Dependency graph on scenarii files is being built ...";\
	echo "    $(SCE_DEPFILE)";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	echo "... Creation of scenarii dependency graph : $(SCE_DEPFILE)" >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	# list of scenarii construction
	for I in $(SCE_LIST);do \
		echo "$$I" >> $(TMP_DEPFILE);\
	done
	$(SED) $(SGT_DIR)/cmd/sce_rules.sed $(TMP_DEPFILE) | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed > $(SCE_DEPFILE);\
	$(SED) $(SGT_DIR)/cmd/sce_list.sed $(TMP_DEPFILE) | $(SED) $(SGT_DIR)/cmd/rm_last_slash.sed >> $(SCE_DEPFILE);\
	$(RM) $(TMP_DEPFILE)


#------------------------------------------------------------------------------
#	Compilation des fichiers scénarii
#	Compile scenarii files
#------------------------------------------------------------------------------
get_sce_resources :
	# Notify on screen
	echo "... Get SCE configuration and SCE Compiler ...";\
	echo " ";\
	# Notify in log file
	echo "... Get SCE configuration and SCE Compiler ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Get the ysc.cfg file for sce compilation
	for I in $(PATH_SCE); do\
		if [ -f $$I/ysc.cfg ];then\
			$(CP) $$I/ysc.cfg $(OUT_DIR)/ysc.cfg;\
			echo " Copy $$I/ysc.cfg $(OUT_DIR)/ysc.cfg";\
			echo " Copy $$I/ysc.cfg $(OUT_DIR)/ysc.cfg" >> $(STATUS_FILE);\
			break;\
		fi\
	done
	# Get the downloader utility
	$(CP) $(PATH_SCE_COMPILER)/$(SCE_COMPILER) $(OUT_DIR)/$(SCE_COMPILER);\
	echo " Copy $(PATH_SCE_COMPILER)/$(SCE_COMPILER) $(OUT_DIR)/$(SCE_COMPILER)";\
	echo " Copy $(PATH_SCE_COMPILER)/$(SCE_COMPILER) $(OUT_DIR)/$(SCE_COMPILER)" >> $(STATUS_FILE)



#------------------------------------------------------------------------------
#	Nettoyage des fichiers scénarii
#	Clean scenarii files
#------------------------------------------------------------------------------
clean_sce_resources :
	# Notify on screen
	echo "... Clean SCE resources and SCE compiler ...";\
	echo " ";\
	# Notify in log file
	echo "... Clean SCE resources and SCE compiler ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	$(RM) $(SCE_MMI_FILE);\
	$(RM) $(SRC_MMI_SCENARIO_LIST);\
	$(RM) $(OUT_DIR)/ysc;\
	$(RM) $(OUT_DIR)/ysc.exe;\
	$(RM) $(OUT_DIR)/ysc.cfg;\
	$(RM) $(OUT_DIR)/ysc.tmp

#------------------------------------------------------------------------------
#	Compilation des fichiers scénarii
#	Compile scenarii files
#------------------------------------------------------------------------------
compile_scenarii :  $(SCE_LIST_REF)
	# Notify on screen
	echo "... Compilation of MMI scenarii ...";\
	echo " ";\
	# Notify in log file
	echo "... Compilation of MMI scenarii ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	$(RM) $(OBJ_SCE_MMI_FILE);\
	$(RM) $(SCE_MMI_FILE);\
	$(OUT_DIR)/$(SCE_COMPILER) $(SCE_OPTIONS) -o$(SCE_MMI_FILE) $(SRC_MMI_SCENARIO_LIST);\
	$(CAT) ysc.lst >> $(STATUS_FILE);\
	$(RM) ysc.lst

