# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   wmdisp.mak  $
# *            $Revision:   1.0  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Display required variable from required makefile            *
# *                                                                          *
# *  Notes   :   To use this script, type from anywhere                      *
# * make -f $WMATHOME/TgtGen/WmGen/wmdisp.mak TARGET=<makefile> VAR=<variable>
# *                                                                          *
# *  Changes :                                                               *
# *   $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\wmdisp.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.05.04 | DPO    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

# Silent build
.SILENT :

# Include required file
include $(TARGET)

# Display rule
disp :
	echo $($(VAR))
