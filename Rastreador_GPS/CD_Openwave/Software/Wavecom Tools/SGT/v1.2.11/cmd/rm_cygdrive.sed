#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   rm_cygdrive.sed  $       $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Modify the syntax of paths DOS->UNIX                        *
# *                                                                          *
# *  Contents:   this makefile is called by makedep.mak,                     *
# *                                         makegen.mak,                     *
# *                                         get_pvcs.mak,                    *
# *                                         makesce.mak,                     *
# *                                         tools.mak,                       *
# *                                         makecsn.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\rm_cygdrive.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# substitution de certains chemins commencant par "/cygdrive/" par la lettre du lecteur
s/\/cygdrive\/\([^\/]*\)/\1:/g

# substitution de certains chemins commencant par "cygdrive/" par la lettre du lecteur
s/cygdrive\/\([^\/]*\)/\1:/g

