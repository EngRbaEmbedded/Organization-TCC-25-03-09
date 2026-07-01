#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   rm_last_slash.sed  $       $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Delete backslash in the last line                           *
# *                                                                          *
# *  Contents:   this makefile is called by makedep.mak,                     *
# *                                         makegen.mak,                     *
# *                                         makesce.mak,                     *
# *                                         makecsn.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\rm_last_slash.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------




$ s/ *\\//
