#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Mar 02 2004 16:38:16  $
# 

# ****************************************************************************
# *  File    : $Workfile:   src_rules.sed  $       $Revision:   1.5  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Substitute paths and files by a copy rule (Dos mode)        *
# *                                                                          *
# *  Contents:   this makefile is called by makegen.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\src_rules.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.5            | Correct minor problems on SRC files
#           |        |                | , when dependancies files are built
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.4            | Add ODBC variable environment for W
#           |        |                | MTPP filter                        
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
ifeq (\$(FILTRE1),)\
ifeq (\$(FILTRE2),)\
ifeq (\$(FILTRE3),)\
	install -p --mode=770 \1\/\3 \3\
endif\
endif\
endif\
ifneq (\$(FILTRE1),)\
	@echo " Use  YTPP"\
	\$(FILTRE1) \1\/\3 > \3\
endif\
ifneq (\$(FILTRE2),)\
	@echo " Use  REMTRACE"\
	\$(FILTRE2)\3\
endif\
ifneq (\$(FILTRE3),)\
	@echo " Use  WMTPP"\
	export ODBCINI=\/projet\/tools\/mysql\/share\/etc\/odbc.ini;\\\
	export ODBCSYSINI=\/projet\/tools\/mysql\/share\/etc;\\\
	\$(FILTRE3) -i \1\/\3 -o \3 >> $(STATUS_FILE)\
endif\
/g
