#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   csn_rules.sed  $       $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Substitute paths and files by a copy rule                   *
# *                                                                          *
# *  Contents:   this makefile is called by makecsn.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\csn_rules.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.2            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# suppression des noms d'objets
s/\(.*\.o:\)\(.*\)/\2/g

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

# substitution de *.csn : en *.tmp :
s/\(.csn :\)/.tmp :/g

