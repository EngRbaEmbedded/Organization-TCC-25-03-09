#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:16  $
# 

# ****************************************************************************
# *  File    : $Workfile:   asm_dep_ux.sed  $       $Revision:   1.6  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Make compatible the ASM dependency file                     *
# *                                                                          *
# *  Contents:   this makefile is called by makedep.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\asm_dep_ux.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.6            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# remplace les tabulations en espaces
s/	/ /g

# remplace les \ en /
s/\\/\//g

# supprime les lignes vides
/^$/d
