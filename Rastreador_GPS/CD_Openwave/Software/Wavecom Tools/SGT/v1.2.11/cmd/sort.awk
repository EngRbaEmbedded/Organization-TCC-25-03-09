#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:20  $
# 

# ****************************************************************************
# *  File    : $Workfile:   sort.awk  $       $Revision:   1.3  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Delete the redundant lines in filter file (*.flt)           *
# *                                                                          *
# *  Contents:   this makefile is called by makecsn.mak,                     *
# *                                         makebin.mak,                     *
# *                                         makegen.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\sort.awk-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.3            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------




{
    if (data[$0]++ == 0)
        lines[++count] = $0
}

END {
    for (i = 1; i <= count; i++)
        print lines[i]
}

