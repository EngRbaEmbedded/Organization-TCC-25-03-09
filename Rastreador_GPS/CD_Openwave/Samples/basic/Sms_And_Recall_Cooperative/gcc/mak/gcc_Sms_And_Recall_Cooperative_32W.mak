# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   appli.mak  $
# *            $Revision:   1.9  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Description of the library / binary to generate             *
# *                                                                          *
# *  Notes   :   to launch the compilation of the current library,           *
# *              type from output directory :                                *
# *                   make -f ../gen.mak TARGET=<target>                     *
# *                                                                          *
# *  Changes :                                                               *
# *   $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\template\appli.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  08.06.04 | DPO    | 1.9            | *   Resolution for 22836: Tools upd
#           |        |                | ate                                
# ----------+--------+----------------+-------------------------------------
#  26.03.04 | DPO    | 1.8            | * Use ADL API by default           
# ----------+--------+----------------+-------------------------------------
#  15.09.03 | dpo    | 1.7            | * Old task interface compatibility 
#           |        |                | option                             
# ----------+--------+----------------+-------------------------------------
#  28.08.03 | dpo    | 1.6            | * Update for Other Libraries list p
#           |        |                | rocessing                          
# ----------+--------+----------------+-------------------------------------
#  20.08.03 | dpo    | 1.5            | * Update for RTE files generation  
# ----------+--------+----------------+-------------------------------------
#  05.08.03 | dpo    | 1.4            | * Add PRODUCT_TYPE variable for bac
#           |        |                | ktraces generation                 
# ----------+--------+----------------+-------------------------------------
#  15.07.03 | dpo    | 1.3            | * Update Process for remote mode   
# ----------+--------+----------------+-------------------------------------
#  07.07.03 | dpo    | 1.2            | * Template update                  
# ----------+--------+----------------+-------------------------------------
#  04.07.03 | dpo    | 1.1            | * Update EXT_OBJ_LIST              
# ----------+--------+----------------+-------------------------------------
#  02.07.03 | dpo    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

#------------------------------------------------------------------------------
#   Set target memory size : 16 / 32 / 32(What) Mbits
#------------------------------------------------------------------------------
MEM = 32W

#------------------------------------------------------------------------------
#   Include Common Makefile
#------------------------------------------------------------------------------
include ../../Sms_And_Recall_Cooperative.mak

#------------------------------------------------------------------------------
#   Include Base Open-AT binary.mak file
#------------------------------------------------------------------------------
include $(WMATHOME)/TgtGen/WmGen/mak/binary.mak
