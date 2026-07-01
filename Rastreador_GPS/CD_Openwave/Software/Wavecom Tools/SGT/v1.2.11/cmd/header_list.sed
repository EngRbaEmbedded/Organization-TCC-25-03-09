#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Mar 02 2004 16:38:02  $
# 

# ****************************************************************************
# *  File    : $Workfile:   header_list.sed  $       $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Build list of header files                                  *
# *                                                                          *
# *  Contents:   this makefile is called by makegen.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\header_list.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.2            | manage CPP extension files as C fil
#           |        |                | es Correct minor problems on SRC fi
#           |        |                | les, when dependancies files are bu
#           |        |                | ilt                                
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# insertion de la liste SRC_H_LIST ...
1i \
SRC_H_LIST = \\

# suppression des lignes concernant les regles de construction des objets
# et contenant les fichiers sources *.c ou *.asm dont depend l'objet
/.*\.o:/d
/.*\.cpp/d
/.*\.c/d
/.*\.asm/d
/.*\.s/d

# suppression des ligne ne contenant pas de caractère '/'
/^\(.*\/\)/!d

# récupération des noms de fichiers d'entête pour chaque ligne résultante 
s/\(.*\)\(\/\)\([^\/]*\) *\\*$/	\3\\/g

