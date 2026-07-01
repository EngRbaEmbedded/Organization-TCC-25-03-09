#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:20  $
# 

# ****************************************************************************
# *  File    : $Workfile:   update_dep_asm.awk  $       $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Update the dependancy file about ASM in GCC-ARM mode        *
# *                                                                          *
# *  Contents:   this makefile is called by makedep.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\update_dep_asm.awk-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.1            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------




BEGIN { FS =" "}

{
  firstfield=$1;
  filename=$2;
    
  if (firstfield == "/dev/null:")
  {
    # Select only the body of filename
    pos = index(filename,"/");
    while(pos)
    {
      strln = length(filename);
      filename = substr(filename, pos+1, strln-pos-1);
      pos = index(filename,"/");
    }
    filename = substr(filename, 0, strln-1);
    
    # Write the new line using 6 fields at max:
    print filename ".o: " $2 " " $3 " " $4 " " $5 " " $6;
  }
}
