#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:20  $
# 

# ****************************************************************************
# *  File    : $Workfile:   sce_rules.sed  $       $Revision:   1.4  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Substitute paths and files by a copy rule                   *
# *                                                                          *
# *  Contents:   this makefile is called by makesce.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\sce_rules.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.4            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# suppression des ligne ne contenant pas de caractère '/'
/^\(.*\/\)/!d

# substitution des chemins + nom de fichier, par une regle de copie/filtrage
s/\(.*\)\(\/\)\([^\/]*\) *\\*$/\
#------------------------------\
# \3\
#------------------------------\
\3 : \1\/\3\
	@echo "Get \1\/\3 \3"\
	@echo "Get \1\/\3 \3" >> $(STATUS_FILE)\
	install -p --mode=770 \1\/\3 \3\
/g

