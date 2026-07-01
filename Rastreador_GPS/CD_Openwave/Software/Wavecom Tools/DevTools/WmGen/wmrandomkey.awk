#! /usr/bin/awk -f

#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) 2004
# 

# ****************************************************************************
# *  File    : $Workfile:   wmrandomkey.awk  $
# *            $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *                                                                          *
# *  Changes :                                                               *
# $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\wmrandomkey.awk-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  26.07.04 | DPO    | 1.1            | *   Resolution for 24761: Dependenc
#           |        |                | ies pb in MSVC 2003                
# ----------+--------+----------------+-------------------------------------
#  24.06.04 | DPO    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

# Function returning a random integer between 0 & n
function IntRandom ( n ) {
    return int ( n * rand() );
}

BEGIN {
    # Initialize Random Generator
    system ( "sleep 1" );
    srand();
    
    # Default : generate a random Project GUID for Visual C++ .NET
    printf ( "{%.4X%.4X-%.4X-%.4X-%.4X-%.4X%.4X%.4X}", IntRandom( 0xFFFF ),\
                                                       IntRandom( 0xFFFF ),\
                                                       IntRandom( 0xFFFF ),\
                                                       IntRandom( 0xFFFF ),\
                                                       IntRandom( 0xFFFF ),\
                                                       IntRandom( 0xFFFF ),\
                                                       IntRandom( 0xFFFF ),\
                                                       IntRandom( 0xFFFF ) );
}
