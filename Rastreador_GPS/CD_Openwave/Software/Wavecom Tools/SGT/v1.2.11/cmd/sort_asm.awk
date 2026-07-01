#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Dec 18 2003 17:21:20  $
# 

# ****************************************************************************
# *  File    : $Workfile:   sort_asm.awk  $       $Revision:   1.2  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Delete the redundant lines in ASM dependency file           *
# *                                                                          *
# *  Contents:   this makefile is called by makedep.mak                      *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\cmd\sort_asm.awk-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.2            | Update header file                 
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------




BEGIN { FS =" "}


{
  firstfield=$1;
  i=length(firstfield);
  
  if (substr(firstfield,i-2,3)== ".o:")
    if (data[$1]++ == 0)
    {
      IsRule[++count]=1;
      lines[count] = $0;
    }
    else
    {
      IsRule[++count]=0;
      lines[count] = " "$NF;
    }
  else
  {
    IsRule[++count]=0;
    lines[count] = " "$0;
  }
}


END {
    for (j=1; j<=count-1; j++)
    {
      if (IsRule[j+1] != 1)
        print lines[j] " \\";
      else
        print lines[j];
    }
    # Print the last line
    print lines[j];
} 
