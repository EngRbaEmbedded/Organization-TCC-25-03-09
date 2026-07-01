#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   rte_tree.sed  $       $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Format dos paths and correct relative paths                 *
# *                                                                          *
# *  Contents:   this makefile is called by makerte.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\rte_tree.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.2            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# substitution de certains chemins commencant par "/cygdrive/" par la lettre du lecteur
# supression du mot clef RTE_TREE utilisé pour les chemins relatifs
s/\RTE_TREE\/cygdrive\/\([^\/]*\)/\1:/g

