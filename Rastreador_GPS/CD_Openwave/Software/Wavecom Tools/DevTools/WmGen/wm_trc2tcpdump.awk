#! /usr/bin/awk -f

# Function : converts hexa char quartet to integer
function ConvertQuartetToByte ( HexaQuartet,        Offset ) {
    
    # Check for digits
    if ( ( HexaQuartet >= "0" ) && ( HexaQuartet <= "9" ) )
    {
        Offset = "0";
    }
    # Check for a-f
    else if ( ( HexaQuartet >= "a" ) && ( HexaQuartet <= "f" ) )
    {
        if ( HexaQuartet == "a" ) { HexaQuartet = 10 };
        if ( HexaQuartet == "b" ) { HexaQuartet = 11 };
        if ( HexaQuartet == "c" ) { HexaQuartet = 12 };
        if ( HexaQuartet == "d" ) { HexaQuartet = 13 };
        if ( HexaQuartet == "e" ) { HexaQuartet = 14 };
        if ( HexaQuartet == "f" ) { HexaQuartet = 15 };
    }
    # Check for A-F
    else if ( ( HexaQuartet >= "A" ) && ( HexaQuartet <= "F" ) )
    {
        if ( HexaQuartet == "A" ) { HexaQuartet = 10 };
        if ( HexaQuartet == "B" ) { HexaQuartet = 11 };
        if ( HexaQuartet == "C" ) { HexaQuartet = 12 };
        if ( HexaQuartet == "D" ) { HexaQuartet = 13 };
        if ( HexaQuartet == "E" ) { HexaQuartet = 14 };
        if ( HexaQuartet == "F" ) { HexaQuartet = 15 };
    }
    
    # Return conversion result
    return ( HexaQuartet );
    
}

# Function : converts hexa char to byte
function ConvertCharToByte ( HexaChar,              iToReturn, TmpChar ) {
    
    # Reckon 4 MSBs
    TmpChar = substr ( HexaChar, 1, 1 );
    iToReturn = 16 * ConvertQuartetToByte( TmpChar );
    
    # Reckon 4 LSBs
    TmpChar = substr ( HexaChar, 2, 1 );
    iToReturn += ConvertQuartetToByte( TmpChar );
    
    # Return conversion result
    return ( iToReturn );
    
}

# Function : converts hexa string to a binary file
function ConvertHexaToFile ( HexaString, oFile,      splitTable, NbBytes, i, ByteString ) {
    
    # Split the string
    NbBytes = split ( HexaString, splitTable, " " );
    
    # Convert string to bytes
    ByteString = "";
    for ( i = 1 ; i <= NbBytes ; i++ )
    {
        # Reckon the byte
        printf ( "%c", ConvertCharToByte( splitTable [ i ] ) ) >> oFile;
    }
    
}

# Function : writes an u16 to an u32 in a binary file
function ConvertU16ToFile ( TheU16, oFile ) {
    
    # Print the U16
    printf ( "%c%c%c%c", TheU16 % 256, TheU16 / 256, 0, 0 ) >> oFile;
    
}

# Initializations...
BEGIN {
    # Init variables
    PacketsNb = 0;
    BufferToPrint = "";
    
    # Init constants
    TCPDUMPHEADER = "d4 c3 b2 a1 02 00 04 00 00 00 00 00 00 00 00 00 ff ff 00 00 01 00 00 00";
    TIMESTAMP = "2c c6 8f 40 72 0d 06 00";
    ETHERNET_HEAD = "00 00 00 00 00 00 00 00 00 00 00 00 08 00";
    ETHERNET_FOOT = "00 00 00 00";
    
    # Parameters check : Trace file
    if ( ( ARGV [ 1 ] == "" ) \
      || ( ARGV [ 2 ] == "" ) \
      || ( ARGC > 3 ) )
    {
        # No file name provided : help mode
        print ( "Usage : wm_trc2tcpdump.awk <TraceFile> <TcpDumpFile>" );
        PacketsNb = -1;
        exit;
    }
    
    # Save ouput file
    OutputFile = ARGV[2];
    
    # Overwrite file
    system ( "rm -f " OutputFile " ; touch " OutputFile );
    
    # Reset ARGV[2]
    ARGV [ 2 ] = "";
}

# For all lines
{
    # Match for output FCM trace
    if ( match ( $0, "Trace	CUS[^	]*	25	FCM Snd Data 2 [0-9]*" ) > 0 )
    {
        # ok for match
        MatchLine = 1;
    }
    # Match for input FCM trace
    else if ( match ( $0, "Trace	CUS[^	]*	25	FCM Rec Data 2 [0-9]*" ) > 0 )
    {
        # ok for match
        MatchLine = 1;
    }
    # Following line
    else if ( MatchLine )
    {
        # Remove trace header
        LineToPrint = substr ( $0, index ( $0, "	25	" ) + 4, length ( $0 ) );
        
        # Check for "..."
        if ( ( ppos = index ( LineToPrint, "..." ) ) > 0 )
        {
            # Multi-line display
            
            # Update ppos
            LineToPrint = substr ( LineToPrint, 1, ppos - 1 );
        }
        else
        {
            # Last line
            
            # Reset MatchLine
            MatchLine = 0;
        }
        
        # Update Buffer
        BufferToPrint = BufferToPrint LineToPrint;
        
        # Last line
        if ( !MatchLine )
        {
            # Remove last character if any (0x0D on Linux systems)...
            if ( substr ( BufferToPrint, length ( BufferToPrint ), 1 ) != " " )
            {
                # Remove the last char
                BufferToPrint = substr ( BufferToPrint, 1, length ( BufferToPrint ) - 1 );
            }
            
            # Add line to packet buffer
            PacketBuffer [ PacketsNb++ ] = BufferToPrint;
            
            # Reset Buffer
            BufferToPrint = "";
        }
    }
}

END {
    # Check if IP packets were found
    if ( PacketsNb > 0 )
    {
        # Ready to write output file
        
        # Write header
        ConvertHexaToFile( TCPDUMPHEADER, OutputFile );
        
        # Loop on packets
        for ( i = 0 ; i < PacketsNb ; i++ )
        {
            # Write timestamp
            ConvertHexaToFile( TIMESTAMP, OutputFile );
            
            # Get Length
            PacketLength = split ( PacketBuffer [ i ], TmpTable, " " ) + 18;
            
            # Write Length (2 times)
            ConvertU16ToFile( PacketLength, OutputFile );
            ConvertU16ToFile( PacketLength, OutputFile );
            
            # Write ethernet head
            ConvertHexaToFile( ETHERNET_HEAD, OutputFile );
            
            # Write packet
            ConvertHexaToFile( PacketBuffer [ i ], OutputFile );
            
            # Write ethernet foot
            ConvertHexaToFile( ETHERNET_FOOT, OutputFile );
        }
    }
    # No IP packets
    else if ( !PacketsNb )
    {
       print "No IP packets found in provided trace file...";
    }
}