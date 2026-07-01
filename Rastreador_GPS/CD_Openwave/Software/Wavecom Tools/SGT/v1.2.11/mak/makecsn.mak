# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:39:14  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makecsn.mak  $       $Revision:   1.7  $          
# *--------------------------------------------------------------------------*
# *  Scope   :   Construction of dependencies                                *
# *                                                                          *
# *  Contents:   Manage CSN dependancies                                     *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makecsn.mak-arc $   
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.7            | Add 'clean_csn_resources' rule     
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.6            | Swap PATH_H and CSN_OUT variables p
#           |        |                | ath for CSN files management. PATH_
#           |        |                | H has now priority                 
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.5            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.4            | Force GCC for the dependance of CSN
#           |        |                |  files                             
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.3            | Update 'Date' field in header file 
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.2            | Add TARGET.mak variables in environ
#           |        |                | ment                               
# ----------+--------+----------------+-------------------------------------
#  15.11.02 | gde    | 1.1            | Corrects CSN mangement             
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.0   Oct 14 2002 11:14:56   gde
# Initial revision.
# 
# 
# ****************************************************************************




.SUFFIXES : .c .csn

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
CSN_DEPFILE	= $(OUT_DIR)/$(TARGET)_csn.dep
CSN_SOURCE_FILE	= $(OUT_DIR)/$(TARGET)_csn.src
CSN_RULES_FILE = $(MAK_DIR)/$(TARGET)_csn_rules.mak

TMP_DEPFILE	= $(OUT_DIR)/depend.tmp

STATUS_FILE	= $(OUT_DIR)/$(TARGET)_status.log

MAKEDEP_CSN	= gcc -w -E -MM -nostdinc -Uunix -x c -traditional

SAVE_ERROR_CSN=echo " ";\$(CAT) csn_err;\$(CAT) csn_err >> $(STATUS_FILE);\$(RM) csn_err

ifeq ($(CSN_RULE),depend_csn)
	VPATH = $(PATH_CSN:%=:%)
endif

ifeq ($(CSN_RULE),copy_csn_files)
	VPATH = $(OUT_DIR:%=:%)
	CSN_LIST_REF =

	# include all csn dependency files
	-include $(CSN_DEPFILE)
	-include $(CSN_SOURCE_FILE)

	SRC_C_LIST += $(SRC_C_LIST_FROM_CSN)
endif

ifeq ($(CSN_RULE),build_csn_files_files)
	VPATH = $(OUT_DIR:%=:%)
	CSN_LIST_REF =

	# include all csn dependency files
	-include $(CSN_DEPFILE)
	-include $(CSN_SOURCE_FILE)
	-include $(CSN_RULES_FILE)

	SRC_C_LIST += $(SRC_C_LIST_FROM_CSN)
endif

#------------------------------------------------------------------------------
#	Recherche des dépendances
#	Search dependencies
#------------------------------------------------------------------------------
make_csn : $(CSN_RULE)
	# Notify on screen
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE)


#------------------------------------------------------------------------------
#	Dépendances pour les fichiers *.csn
#	Dependencies for *.csn files
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Declare some variables for depend_csn rule
#------------------------------------------------------------------------------
#CSN_LIST = `echo $^ | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed`
CSN_LIST = `echo $^`
CSN_INC = $(PATH_CSN:%=-I%) -I-

depend_csn : $(SRC_CSN_LIST)
	# Remove temporary file if exist
	$(RM) $(CSN_DEPFILE);\
	$(RM) $(CSN_SOURCE_FILE);\
	$(RM) $(TMP_DEPFILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo "... Dependency graph on csn files is being built ...";\
	echo "    $(CSN_DEPFILE)";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	echo "... Creation of csn dependency graph : $(CSN_DEPFILE)" >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	# list of csn construction.
	# "-traditional" option ignore some characters like "'" (cf comment in csn files like "...don't...")
	$(MAKEDEP_CSN) $(CSN_INC) $(CSN_LIST) > $(TMP_DEPFILE);\
	# Extract list of CSN files into CSN_SOURCE_FILE
	$(SED) $(SGT_DIR)/cmd/csn_list.sed $(TMP_DEPFILE) |  $(AWK) $(SGT_DIR)/cmd/sort.awk | $(SED) $(SGT_DIR)/cmd/rm_last_slash.sed >> $(CSN_SOURCE_FILE)
	# list of csn construction
ifeq ($(OS_TYPE),$(OS_SGT))
		$(SED) $(SGT_DIR)/cmd/dos2ux.sed $(TMP_DEPFILE) | $(SED) $(SGT_DIR)/cmd/pp_dep.sed > $(CSN_DEPFILE)
else
		$(SED) $(SGT_DIR)/cmd/pp_dep.sed $(TMP_DEPFILE) > $(CSN_DEPFILE)
endif
	$(MV) $(CSN_DEPFILE) $(TMP_DEPFILE)
ifeq ($(OS_TYPE),$(OS_SGT))
		$(SED) $(SGT_DIR)/cmd/rm_slash.sed $(TMP_DEPFILE) | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed | $(AWK) $(SGT_DIR)/cmd/sort.awk | $(SED) $(SGT_DIR)/cmd/csn_rules.sed > $(CSN_DEPFILE)
else
		$(SED) $(SGT_DIR)/cmd/rm_slash.sed $(TMP_DEPFILE) | $(AWK) $(SGT_DIR)/cmd/sort.awk | $(SED) $(SGT_DIR)/cmd/csn_rules.sed > $(CSN_DEPFILE)
endif
	# Generate the csn dependencies rules into CSN_DEPFILE
	$(SED) $(SGT_DIR)/cmd/csn_tmp_rules.sed $(TMP_DEPFILE) >> $(CSN_DEPFILE)
	$(RM) $(TMP_DEPFILE)


#------------------------------------------------------------------------------
#	Récupération des fichiers csn
#	Get csn files
#------------------------------------------------------------------------------

TMP_CSN_LIST_REF=$(CSN_LIST_REF:.csn=.tmp)

# Copy all csn files and then compile them
copy_csn_files : $(TMP_CSN_LIST_REF)
	echo " "

#------------------------------------------------------------------------------
#	Récupération des fichiers CSN dans le répertoire CSN_OUT
#	Get CSN files in CSN_OUT path
#------------------------------------------------------------------------------

CSN_H_LIST = $(SRC_CSN_LIST:.csn=.h) $(SRC_CSN_LIST:.csn=_gdc.h)
CSN_C_LIST = $(SRC_CSN_LIST:.csn=.c) $(SRC_CSN_LIST:.csn=_gdc.c)

build_csn_files_files : $(SRC_C_LIST_FROM_CSN)
	echo " ";\
	$(MD) $(CSN_OUT);\
	for I in $(CSN_H_LIST);do\
		if [ -f $(OUT_DIR)/$$I ];then\
			$(MV) $(OUT_DIR)/$$I $(CSN_OUT)/$$I;\
		fi\
	done
	for I in $(CSN_C_LIST);do\
		if [ -f $(OUT_DIR)/$$I ];then\
			$(MV) $(OUT_DIR)/$$I $(CSN_OUT)/$$I;\
		fi\
	done

#------------------------------------------------------------------------------
#	Nettoyage des fichiers scénarii
#	Clean scenarii files
#------------------------------------------------------------------------------
LST_FILES_LIST = $(SRC_C_LIST:.c=.lst) $(SRC_CPP_LIST:.cpp=.lst) $(CSN_LIST_REF:.csn=.lst) $(CSN_LIST_REF:.csn=_gdc.lst)

CSO_LIST = $(CSN_LIST_REF:.csn=.cso)
GPP_LIST = $(CSN_LIST_REF:.csn=.gpp)
CSN_H_LIST = $(SRC_CSN_LIST:.csn=.h) $(SRC_CSN_LIST:.csn=_gdc.h)
CSN_C_LIST = $(SRC_CSN_LIST:.csn=.c) $(SRC_CSN_LIST:.csn=_gdc.c)
TMP_CSN_H_LIST = $(CSN_H_LIST:%=$(CSN_OUT)/%)
TMP_CSN_C_LIST = $(CSN_C_LIST:%=$(CSN_OUT)/%)

clean_csn_resources :
	# Notify on screen
	echo "... Clean CSN resources ...";\
	echo " ";\
	# Notify in log file
	echo "... Clean CSN resources ..." >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# sources files
	$(RM) $(SRC_C_LIST_FROM_CSN);\
	$(RM) $(SRC_CSN_LIST);\
	# dep files
	$(RM) $(CSN_SOURCE_FILE);\
	$(RM) $(CSN_DEPFILE);\
	# result files
	$(RM) $(CSN_C_LIST);\
	$(RM) $(CSN_H_LIST);\
	$(RM) $(CSO_LIST);\
	$(RM) $(CSN_LIST_REF);\
	$(RM) $(OUT_DIR)/*.err;\
	$(RM) $(TMP_CSN_H_LIST);\
	$(RM) $(TMP_CSN_C_LIST)
