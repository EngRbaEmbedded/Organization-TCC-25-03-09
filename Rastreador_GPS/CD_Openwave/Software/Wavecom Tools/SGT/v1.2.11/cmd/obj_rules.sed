#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   obj_rules.sed  $       $Revision:   1.3  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Used for object rules in dependency file                    *
# *                                                                          *
# *  Contents:   this makefile is called by makegen.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\obj_rules.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.3            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# suppression des chemins 
s/\(.*\.o *:\)*\(.*\)\(\/\)\([^\/]*\)\( *\\*$\)/\1	\4\5/g

# suppression des chemins pour les fichiers objets
s/\(.*\)\(\/\)\([^\/]*.o *:\)\(.*\)/\3\4/g
