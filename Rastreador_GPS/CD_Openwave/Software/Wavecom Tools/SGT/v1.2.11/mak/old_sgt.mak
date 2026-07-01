# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Jul 03 2003 17:39:54  $
# 

# ****************************************************************************
# *  File    : $Workfile:   old_sgt.mak  $       $Revision:   1.6  $          
# *--------------------------------------------------------------------------*
# *  Scope   :   Construction of dependencies                                *
# *                                                                          *
# *  Contents:   Compatibility with old SGT based on PolyMake                *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\old_sgt.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.6            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.5            | Update 'Date' field in header file 
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.4            | Unify 'Crlf' command for CYGWIN and
#           |        |                |  LINUX                             
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.3            | Add TARGET.mak variables in environ
#           |        |                | ment                               
# ----------+--------+----------------+-------------------------------------
#  15.07.02 | gde    | 1.2            | Updates the status file format     
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.1   Jun 14 2002 18:10:42   gde
# Add a header file
# # ****************************************************************************




MAK_DIR = ../mak
OUT_DIR = ../out

#------------------------------------------------------------------------------
# Fichiers MakeFile utilisateurs et ressources
#------------------------------------------------------------------------------
include $(MAK_DIR)/$(TYPE).mak
include $(MAK_DIR)/options.mak

# Library/Binary module name
ifneq ($(USE_TARGET_FILE),OFF)
	include ../mak/$(TARGET).mak
endif

include $(SGT_DIR)/mak/tools.mak


#------------------------------------------------------------------------------
#	Création de la liste des fichiers à linker pour l'ancienne chaine de génération
#------------------------------------------------------------------------------

LNK_LIST = $(SRC_C_LIST:.c=.o) $(SRC_ASM_LIST:.asm=.o)
LNK_LIST += $(EXTERNAL_OBJ_LIST)
LNK_LIST += $(EXTERNAL_LIB_LIST)

OLD_FILE_LINK = $(OUT_DIR)/$(TARGET).lnk

make_lnk:
	echo " " > $(OLD_FILE_LINK);\
	for I in $(LNK_LIST);do \
		echo "$$I" >> $(OLD_FILE_LINK);\
	done
	# Make sure the file is in dos mode
	$(CRLF) -d $(OLD_FILE_LINK)


#------------------------------------------------------------------------------
#	Création des fichiers d'options pour l'ancienne chaine de génération
#------------------------------------------------------------------------------

OLD_FILE_OPTIONS = $(OUT_DIR)/options.

make_opt:
	echo " " > $(OLD_FILE_OPTIONS)c$(OPT_EXT);\
	for I in $(PP_OPTIONS);do \
		echo "$$I" >> $(OLD_FILE_OPTIONS)c$(OPT_EXT);\
	done
	echo " " >> $(OLD_FILE_OPTIONS)c$(OPT_EXT);\
	for I in $(CFLAGS);do \
		echo "$$I" >> $(OLD_FILE_OPTIONS)c$(OPT_EXT);\
	done
	echo " " > $(OLD_FILE_OPTIONS)a$(OPT_EXT);\
	for I in $(ASFLAGS);do \
		echo "$$I" >> $(OLD_FILE_OPTIONS)a$(OPT_EXT);\
	done
	$(CAT) $(MAK_DIR)/$(COMPILER)_link.opt > $(OLD_FILE_OPTIONS)l$(OPT_EXT);\
	# Make sure files are in dos mode
	$(CRLF) -d $(OLD_FILE_OPTIONS)c$(OPT_EXT);\
	$(CRLF) -d $(OLD_FILE_OPTIONS)a$(OPT_EXT);\
	$(CRLF) -d $(OLD_FILE_OPTIONS)l$(OPT_EXT)
