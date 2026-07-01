#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   sce_list.sed  $       $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Build a scenario file list for the dependency files         *
# *                                                                          *
# *  Contents:   this makefile is called by makesce.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\sce_list.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# suppression des ligne ne contenant pas de caractère '/'
/^\(.*\/\)/!d

# insertion de la liste SCE_LIST_REF ...
1i \
SCE_LIST_REF = \\

# récupération du nom du fichier source pour chaque ligne résultante 
s/\(.*\)\(\/\)\([^\/]*\) *\\*$/	\3\\/g
