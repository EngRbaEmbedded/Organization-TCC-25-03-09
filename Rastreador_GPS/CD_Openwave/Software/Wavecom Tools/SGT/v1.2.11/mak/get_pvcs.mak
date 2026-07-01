#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Mar 02 2004 16:40:06  $
# 

# ****************************************************************************
# *  File    : $Workfile:   get_pvcs.mak  $       $Revision:   1.8  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Extract archive files from PVCS                             *
# *                                                                          *
# *  Contents:                                                               *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                 *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\get_pvcs.mak-arc $   
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.8            | Get all files with all subdirectori
#           |        |                | es                                 
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.7            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.6            | Update 'Date' field in header file 
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.5            | Add TARGET.mak variables in environ
#           |        |                | ment                               
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.4            | update header file                 
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.3            | Add a temporary path for PVCS      
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.2   Jun 14 2002 18:04:42   gde
# Creation of SGT v1.1.1
# 
#    Rev 1.1   Apr 22 2002 19:03:48   gde
# Coeur de SGT. Makefile au standard GNU
# 
#    Rev 1.0   Jan 29 2002 15:22:00   gde
# Initial revision.
# 
# ****************************************************************************




#------------------------------------------------------------------------------
#	Règle par défaut
#	Default rule
#------------------------------------------------------------------------------
.DEFAULT : all
all : pvcs_checkout

#------------------------------------------------------------------------------
#	Paramètres genéraux
#	General settings
#------------------------------------------------------------------------------
MAK_DIR		= ../mak
OUT_DIR		= ../out
STATUS_FILE	= $(PVCS_OUT_DIR)/pvcs_status.log

#------------------------------------------------------------------------------
# Fichiers MakeFile utilisateurs
# Users Makefile files
#------------------------------------------------------------------------------
# include PVCS variables
include $(MAK_DIR)/$(TYPE).mak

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
#	Extraction des archives depuis PVCS Manager
#	Extract archive files from PVCS Manager
#------------------------------------------------------------------------------

SGT_PVCS_SCRIPT = `echo $(PCLI_CMD) | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed`
GET_SUBDIRECTORY=OFF

pvcs_checkout :
	# Create an output directory if needed
	$(MD) $(PVCS_OUT_DIR)
	# Notify on screen
	echo "---------------------------------------";\
	echo " ";\
	date;\
	echo "... Extract files from PVCS in :  $(PVCS_OUT_DIR)";\
	echo " ";\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	echo "... Extract files from PVCS in : $(PVCS_OUT_DIR)" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
	#---------------------------------------
	# Start process
	#---------------------------------------
	for I in $(PVCS_BASE_PROJECT_LABEL); do\
		echo " ..Extract files from $$I";\
		echo " ..Extract files from $$I" >> $(STATUS_FILE);\
		$(PVCS_CMD) $(SGT_PVCS_SCRIPT) $$I $(PVCS_LOGIN) $(PVCS_OUT_DIR) $(GET_SUBDIRECTORY);\
		$(CAT) $(PVCS_OUT_DIR)/err_get.txt >> $(STATUS_FILE);\
		echo " ";\
		echo "---------------------------------------";\
		echo " " >> $(STATUS_FILE);\
		echo "---------------------------------------" >> $(STATUS_FILE);\
	done
	$(RM) $(PVCS_OUT_DIR)/err_get.txt;\
	echo " ";\
	echo " " >> $(STATUS_FILE)
