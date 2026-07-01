#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:16  $
# 

# ****************************************************************************
# *  File    : $Workfile:   convert_symbol.awk  $       $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Transform symbol files (s and s64k) for the Thumb mode      *
# *                                                                          *
# *  Contents:   this makefile is called by tools.mak                        *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\convert_symbol.awk-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.2            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------




#-------------------------------------------------------------------
# fichier     : convert_symbol.awk
# description : filtre AWK | 26/08/02 | GDE
# objet       : Transforme les fichiers s et s64k pour le mode Thumb
#-------------------------------------------------------------------

BEGIN { printf("\nSymbol Table\n\n")}

{
  if (($2 != "a") && (substr($3,0,1) ~ /[[:alnum:]_]/ ))
  {
    print $3"\t"$1;
  }
}
