# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:39:58  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makedel.mak  $       $Revision:   1.2  $          
# *--------------------------------------------------------------------------*
# *  Scope   :   Used for the copy of files and trees                        *
# *                                                                          *
# *  Contents:   Manage the delivery rules                                   *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makedel.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.2            | correct syntax of DELEVERY_CMD to D
#           |        |                | ELIVERY_CMD                        
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# 
# ****************************************************************************






#------------------------------------------------------------------------------
#	Règle par défaut
#	Default rule
#------------------------------------------------------------------------------
.DEFAULT : all
all :$(TARGET)

MAK_DIR	= ../mak
OUT_DIR	= ../out

STATUS_FILE = $(PATH_OUT)/$(TARGET)_status.log
COPY_CMD = $(DELIVERY_CMD) $(STATUS_FILE)

#------------------------------------------------------------------------------
# Fichiers MakeFile utilisateurs
# Users Makefile files
#------------------------------------------------------------------------------
# include some paths
include $(MAK_DIR)/$(TYPE).mak

#------------------------------------------------------------------------------
# Fichiers MakeFile non utilisateurs
# None users Makefile files
#------------------------------------------------------------------------------
include $(SGT_DIR)/mak/tools.mak

# Library/Binary module name
include ../mak/$(TARGET).mak

$(TARGET) : build_delivery
	#---------------------------------------
	# Start process
	#---------------------------------------
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " "
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Make sure that STATUS_FILE is in dos mode
	$(CRLF) -d $(STATUS_FILE)

