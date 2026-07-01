# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   customer.mak  $
# *            $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Definition of application paths                             *
# *                                                                          *
# *  Changes :                                                               *
# $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\template\customer.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  08.06.04 | DPO    | 1.1            | *   Resolution for 22836: Tools upd
#           |        |                | ate                                
# ----------+--------+----------------+-------------------------------------
#  02.07.03 | dpo    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

#------------------------------------------------------------------------------
#   Include Common Makefile
#------------------------------------------------------------------------------
include ../../Sms_And_Recall_Cooperative.mak

#------------------------------------------------------------------------------
#   Include Base Open-AT customer.mak file
#------------------------------------------------------------------------------
include $(WMATHOME)/TgtGen/WmGen/mak/customer.mak
