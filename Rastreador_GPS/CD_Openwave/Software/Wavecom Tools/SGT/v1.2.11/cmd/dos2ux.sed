#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   dos2ux.sed  $       $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Modify the syntax of paths DOS->UNIX                        *
# *                                                                          *
# *  Contents:   this makefile is called by makedep.mak,                     *
# *                                         makegen.mak,                     *
# *                                         makecsn.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\dos2ux.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.2            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.1            | Add Fastdep support (not active yet
#           |        |                | )                                  
# ----------+--------+----------------+-------------------------------------




s/\\/\//g
s/ \// \\/g


# Modification for fastdep tools
#s/	\// \\/g
#s/\(.*\)\(\/\)\([^\/]*.o *:\)\(.*\)/\3\4/g
