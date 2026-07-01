#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Jan 14 2004 16:33:52  $
#

# ****************************************************************************
# *  File    : $Workfile:   mk_apac.mak  $       $Revision:   1.10  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Make APAC SGT release                                       *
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
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\mk_apac.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  14.01.04 | gde    | 1.10           | Build the csn1 directory           
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.9            | Update WMTPP release               
# ----------+--------+----------------+-------------------------------------
#  05.11.03 | gde    | 1.8            | Update the wmtpp release -> v1115a 
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.7            | "WMTPP" filter release v1115.      
# ----------+--------+----------------+-------------------------------------
#  09.07.03 | gde    | 1.6            | Change g: to u: Update wmtpp releas
#           |        |                | e                                  
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.5            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.4            | Update Wmtpp release               
# ----------+--------+----------------+-------------------------------------
#  24.01.03 | gde    | 1.3            | Update genbin and gene2p tools     
# ----------+--------+----------------+-------------------------------------
#  18.12.02 | gde    | 1.2            | Update for SGT 1.1.8               
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.1            | Update the header file             
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.0   Oct 14 2002 11:15:50   gde
# Initial revision.
#
#
# ****************************************************************************




#------------------------------------------------------------------------------
#	Règle par défaut
#	Default rule
#------------------------------------------------------------------------------
.DEFAULT : all
all : mk_apac_release

#------------------------------------------------------------------------------
#	Paramètres genéraux
#	General settings
#------------------------------------------------------------------------------
MAK_DIR		= ../mak
OUT_DIR		= ../out
STATUS_FILE	= $(OUT_DIR)/$(TARGET)_status.log

#------------------------------------------------------------------------------
# Fichiers MakeFile non utilisateurs
# None users Makefile files
#------------------------------------------------------------------------------
include $(SGT_DIR)/mak/tools.mak

NEW_TOOLS_DIR = $(SGT_DIR)/tools/$(OS_TYPE)
WMTPP_TOOL=v1116b
TOLOWER_TOOL=v101
SGT_CSN1_COMPILER=v310e

mk_apac_release :
	# Start Process
ifeq ($(OS_TYPE),$(OS_SGT))
	echo " Copy $(ADDCHK) $(NEW_TOOLS_DIR)/addchk.exe"
	$(CP) $(ADDCHK) $(NEW_TOOLS_DIR)/addchk.exe;\
	echo " Copy $(GROW64K) $(NEW_TOOLS_DIR)/Grow64k.exe";\
	$(CP) $(GROW64K) $(NEW_TOOLS_DIR)/Grow64k.exe;\
	echo " Copy $(GENE2P) $(NEW_TOOLS_DIR)/gene2p.exe";\
	$(CP) $(GENE2P) $(NEW_TOOLS_DIR)/gene2p.exe;\
	echo " Copy $(GENBIN) $(NEW_TOOLS_DIR)/genbin.exe";\
	$(CP) $(GENBIN) $(NEW_TOOLS_DIR)/genbin.exe;\
	echo " Copy $(GPP) $(NEW_TOOLS_DIR)/gpp.exe";\
	$(CP) $(GPP) $(NEW_TOOLS_DIR)/gpp.exe;\
	echo " Copy $(ELF_TO_BACKTRACE) $(NEW_TOOLS_DIR)/AXFshrinker.exe";\
	$(CP) $(ELF_TO_BACKTRACE) $(NEW_TOOLS_DIR)/AXFshrinker.exe;\
	echo " Copy $(PACK_BIN) $(NEW_TOOLS_DIR)/wzpacker.exe";\
	$(CP) $(PACK_BIN) $(NEW_TOOLS_DIR)/wzpacker.exe;\
	echo "--------------------------------------------";\
	echo " Copy u:/projet/tools/share/Tatoo/tolower/$(TOLOWER_TOOL)/tolower.exe $(NEW_TOOLS_DIR)/tolower.exe";\
	$(CP) u:/projet/tools/share/Tatoo/tolower/$(TOLOWER_TOOL)/tolower.exe $(NEW_TOOLS_DIR)/tolower.exe;\
	echo " Copy u:/projet/tools/share/Tatoo/Wmtpp/$(WMTPP_TOOL)/dos/wmtpp.exe $(NEW_TOOLS_DIR)/wmtpp.exe";\
	$(CP) u:/projet/tools/share/Tatoo/Wmtpp/$(WMTPP_TOOL)/dos/wmtpp.exe $(NEW_TOOLS_DIR)/wmtpp.exe;\
	echo "--------------------------------------------";\
	echo "Make CSN1 directory and copy all CSN1 resources for $(SGT_CSN1_COMPILER) release";\
	$(MD) $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Light/Bin;\
	$(CP) u:/projet/csn1/ref/$(SGT_CSN1_COMPILER)/Light/Bin/* $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Light/Bin;\
	$(MD) $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Light/Csn;\
	$(CP) u:/projet/csn1/ref/$(SGT_CSN1_COMPILER)/Light/Csn/* $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Light/Csn
else
	echo " Copy $(ADDCHK) $(NEW_TOOLS_DIR)/addchk"
	$(CP) $(ADDCHK) $(NEW_TOOLS_DIR)/addchk;\
	echo " Copy $(GROW64K) $(NEW_TOOLS_DIR)/grow64k";\
	$(CP) $(GROW64K) $(NEW_TOOLS_DIR)/grow64k;\
	echo " Copy $(GENE2P) $(NEW_TOOLS_DIR)/gene2p";\
	$(CP) $(GENE2P) $(NEW_TOOLS_DIR)/gene2p;\
	echo " Copy $(GENBIN) $(NEW_TOOLS_DIR)/genbin";\
	$(CP) $(GENBIN) $(NEW_TOOLS_DIR)/genbin;\
	echo " Copy $(GPP) $(NEW_TOOLS_DIR)/gpp";\
	$(CP) $(GPP) $(NEW_TOOLS_DIR)/gpp;\
	echo " Copy $(ELF_TO_BACKTRACE) $(NEW_TOOLS_DIR)/AXFshrinker";\
	$(CP) $(ELF_TO_BACKTRACE) $(NEW_TOOLS_DIR)/AXFshrinker
	echo " Copy $(PACK_BIN) $(NEW_TOOLS_DIR)/wzpacker";\
	$(CP) $(PACK_BIN) $(NEW_TOOLS_DIR)/wzpacker
	echo "--------------------------------------------";\
	echo " Copy /projet/tools/share/Tatoo/Wmtpp/$(WMTPP_TOOL)/linux/wmtpp $(NEW_TOOLS_DIR)/wmtpp";\
	$(CP) /projet/tools/share/Tatoo/Wmtpp/$(WMTPP_TOOL)/linux/wmtpp $(NEW_TOOLS_DIR)/wmtpp;\
	echo "--------------------------------------------";\
	echo "Make CSN1 directory and copy all CSN1 resources for $(SGT_CSN1_COMPILER) release";\
	$(MD) $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Linux/bin;\
	$(CP) /projet/csn1/ref/$(SGT_CSN1_COMPILER)/Linux/bin/* $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Linux/bin;\
	$(MD) $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Linux/csn;\
	$(CP) /projet/csn1/ref/$(SGT_CSN1_COMPILER)/Linux/csn/* $(NEW_TOOLS_DIR)/csn1/$(SGT_CSN1_COMPILER)/Linux/csn
endif

