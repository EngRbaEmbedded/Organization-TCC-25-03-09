#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:16  $
# 

# ****************************************************************************
# *  File    : $Workfile:   csn_list.sed  $       $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Build a list of CSN1 files for the dependancy file          *
# *                                                                          *
# *  Contents:   this makefile is called by makecsn.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\csn_list.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# insertion de la liste CSN_LIST_REF ...
1i \
CSN_LIST_REF = \\

# suppression des ligne ne contenant pas de caractère '/'
/^\(.*\/\)/!d

# récupération du nom du fichier csn pour chaque ligne résultante
s/\(.*\)\(\/\)\([^\/]*\) *\\*$/	\3\\/g
