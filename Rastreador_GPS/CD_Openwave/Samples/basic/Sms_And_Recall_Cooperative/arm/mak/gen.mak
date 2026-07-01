# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   gen.mak  $
# *            $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *                                                                          *
# *  Changes :                                                               *
# $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\template\gen.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  08.06.04 | DPO    | 1.2            | *   Resolution for 22836: Tools upd
#           |        |                | ate                                
# ----------+--------+----------------+-------------------------------------
#  05.05.04 | DPO    | 1.1            | *   Resolution for 21279: Call stac
#           |        |                | ks too small for GCC compiler      
# ----------+--------+----------------+-------------------------------------
#  02.07.03 | dpo    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

#------------------------------------------------------------------------------
#   Set compiler : onecat12 (ARM ADS) / gcc_arm (ARM gcc cross compiler)
#------------------------------------------------------------------------------
COMPILER = onecat12

#------------------------------------------------------------------------------
#   Include Common Makefile
#------------------------------------------------------------------------------
include ../../Sms_And_Recall_Cooperative.mak

#------------------------------------------------------------------------------
#   Include Base Open-AT gen.mak file
#------------------------------------------------------------------------------
include $(WMATHOME)/TgtGen/WmGen/mak/gen.mak
