#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   csn_tmp_rules.sed  $       $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Used for csn rules in dependency file                       *
# *                                                                          *
# *  Contents:   this makefile is called by makecsn.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\csn_tmp_rules.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.2            | Update header file                 
# ----------+--------+----------------+-------------------------------------




1i \

# suppression des chemins 
s/\(.*\.o *:\)*\(.*\)\(\/\)\([^\/]*\)\( *\\*$\)/\1	\4\5/g

# suppression des chemins pour les fichiers objets
s/\(.*\)\(\/\)\([^\/]*.o *:\)\(.*\)/\3\4/g

# Pour les serveurs Lnx05c-> f
# substitution de *.csn.o en *.csn
# 1er etape : remplacement de .csn en .tmp
s/\(\.csn\)/\.tmp/g

# 2eme etape : remplacement de .tmp.o en .csn
s/\(\.tmp\.o:\)/\.csn:/g

# Pour le serveur Lnx05g
# substitution de *.o en *.csn
s/\(\.o:\)/\.csn:/g
