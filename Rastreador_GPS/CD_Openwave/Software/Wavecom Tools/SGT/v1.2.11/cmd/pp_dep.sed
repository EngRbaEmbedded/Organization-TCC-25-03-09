#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   pp_dep.sed  $       $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Modify the dependency file                                  *
# *                                                                          *
# *  Contents:   this makefile is called by makegen.mak,                     *
# *                                         makecsn.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\pp_dep.sed-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------




# suppression des espaces/tab  de debut de ligne
s/^[	 ]*//g
# suppression des espaces/tab  de fin de ligne
s/[	 ]*\\$/\\/g 
# suppression des espaces/tab  inseres dans les regles *.o
s/\(.*\.o *\): *\(.*\)/\1:\2/g
# dissection des listes de fichiers rassemblees en une ligne
# par insertion de saut de ligne entre chaque fichier
s/[	 ]\+/\\\
/g
