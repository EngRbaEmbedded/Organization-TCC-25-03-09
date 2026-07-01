/********************************************************************************************/
/*  data.c   -  Copyright Wavecom S.A. (c) 2003											    */
/*																							*/
/*																							*/
/* DISCLAIMER OF WARRANTY																    */
/* ======================																    */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by Wavecom S.A. in relation to the Software of the uses to which it may be put by you,   */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. Wavecom S.A. shall furthermore be under no obligation      */
/* to provide support of any nature for the Software and the Documentation.				    */
/*																						    */
/* LIMIT OF LIABILITY																	    */
/* ==================																		*/
/* In no event shall Wavecom S.A. be liable for any loss or damages whatsoever or howsoever	*/
/* caused arising directly or indirectly in connection with this licence, the Software,		*/
/* its use or otherwise except to the extent that such liability may not be lawfully		*/
/* excluded. Notwithstanding the generality of the foregoing, Wavecom S.A. expressly		*/
/* excludes liability for indirect, special, incidental or consequential loss or damage		*/
/* which may arise in respect of the Software or its use, or in respect of other equipment	*/
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.	*/
/*																						    */
/********************************************************************************************/

/***************************************************************************/
/*  File       : data.c                                                    */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Application data storage sample                           */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Data_Storage\src\data.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  17.09.04 | DPO    | 1.1            | * New AT+REPAIR command * Implement
 *           |        |                |  huge write process in one time    
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

#define __AT_SEND_VAR__
#include "at_send.h"
#undef __AT_SEND_VAR__

#include "data.h"

/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmCustomStack                                                      */
/*  wm_apmCustomStackSize                                                  */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
#define wm_apmCustomStackSize   1024
u32 wm_apmCustomStack1[ wm_apmCustomStackSize / 4 ];
u32 wm_apmCustomStack2[ wm_apmCustomStackSize / 4 ];


/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/
static u32 iCellID;
static wm_adHandle_t CellHandle;
static wm_fcmFlow_e UsedFlow;
static u8 state;
static bool bFlowControl;
static bool bEnd;
static u32 Offset;

#define CELL_SIZE   WM_AD_UNDEFINED
#define STATE_READ  0
#define STATE_WRITE 1

#define BLOCK_SIZE  256


/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/



/***************************************************************************/
/*  Function   : info_cell                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Gets informations about current cell                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static s32 info_cell ( wm_adInfo_t * Info )
{
    // Get info from cell
    s32 sReturn = wm_adInfo ( &CellHandle, Info );
    TRACE (( 3, "Get Info from cell %.8X : %d", iCellID, sReturn ));
    if ( sReturn == OK )
    {
        // Trace cell infos
        TRACE (( 3, "identifier : %.8X", Info->identifier ));
        TRACE (( 3, "size : %d", Info->size ));
        TRACE (( 3, "remaining : %d", Info->remaining ));
        TRACE (( 3, "finalised : %d", Info->finalised ));
    }
    
    return sReturn;
}



/***************************************************************************/
/*  Function   : wait_dataLinkReady                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Waits until V24 output flow is ready                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void wait_dataLinkReady ( void )
{
    if ( wm_fcmQuery ( UsedFlow, WM_FCM_WAY_FROM_EMBEDDED ) == WM_FCM_BUFFER_EMPTY )
    {
        // Datalink ready : Switch bask to AT mode
        wm_ioSerialSwitchState ( UsedFlow - WM_FCM_V24, WM_IO_SERIAL_AT_MODE );
        TRACE (( 1, "Switch flow %d to data mode", UsedFlow - WM_FCM_V24 ));
    }
    else
    {
        // Wait some time
        wm_osStartTickTimer ( WAIT_TIMER, FALSE, 1 );
    }
}



/***************************************************************************/
/*  Function   : read_cell                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Read cell content and display it on V24 flow              */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void read_cell ( void )
{
    static wm_adInfo_t Info;
    wm_fcmSendBlock_t * Block;
    
    // Get cell info on first step
    if ( !Offset )
    {
        info_cell ( &Info );
    }
    
    // Build data block
    Block = wm_osGetHeapMemory ( sizeof ( wm_fcmSendBlock_t ) + BLOCK_SIZE );
    Block->DataLength = Info.size - Offset > BLOCK_SIZE ? BLOCK_SIZE : Info.size - Offset;
    wm_memcpy ( Block->Data, ( ( u8 * ) Info.data ) + Offset, Block->DataLength );
    
    // Submit data
    if ( wm_fcmSubmitData ( UsedFlow, Block ) <= WM_FCM_ERR_NO_CREDIT )
    {
        // Release block
        wm_osReleaseHeapMemory ( Block );
        bFlowControl = TRUE;
    }
    else
    {
        // Block sent : Update offset
        Offset += Block->DataLength;
        
        // Check Offset
        if ( Offset >= Info.size )
        {
            // Transfert done
            bEnd = TRUE;
        }
    }
}



/***************************************************************************/
/*  Function   : open_flows                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Open V24 flow to receive datas to write                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void open_flows ( void )
{
    s32 sReturn;
    
    // Set used flow
    UsedFlow = WM_FCM_V24 + CurrentPort;
    sReturn = wm_fcmOpen ( UsedFlow, 0 );
    TRACE (( 1, "Open flow %d : %d", UsedFlow, sReturn ));
    
    if ( sReturn != OK )
    {
        SND_RSP( "\r\n->ERROR\r\n" );
    }
}

/***************************************************************************/
/*  Function   : trace_Stats                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Display traces with current A&D volume stats              */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void trace_Stats ( void )
{
    s32 sReturn;
    wm_adStats_t AdStats;
    
    // Get AD stats
    sReturn = wm_adStats ( &AdStats );
    if ( sReturn == OK )
    {
        // Stats OK
        wm_osDebugTrace ( 1, "Application && Data Storage space stats :" );
        wm_osDebugTrace ( 1, "freemem : %d", AdStats.freemem );
        wm_osDebugTrace ( 1, "deletedmem : %d", AdStats.deletedmem );
        wm_osDebugTrace ( 1, "totalmem : %d", AdStats.totalmem );
        wm_osDebugTrace ( 1, "numobjects : %d", AdStats.numobjects );
        wm_osDebugTrace ( 1, "numdeleted : %d", AdStats.numdeleted );
        wm_osDebugTrace ( 1, "need_recovery : %d", AdStats.need_recovery );
    }
    else
    {
        // Error on get stats
        wm_osDebugTrace ( 1, "Error on get stats : %d", sReturn );
    }

    // Display current volume state
    wm_osDebugTrace ( 1, "Volume state : %d", wm_adSpaceState() );
}


/***************************************************************************/
/*  Function   : display_cells                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Display all cells currently in memory                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void display_cells ( void )
{
    wm_adBrowse_t BrowseInfo;
    s32 sReturn;
    
    // Trace stats
    trace_Stats();
    
    // Init search
    sReturn = wm_adFindInit ( 0, 0xFFFFFFFF, &BrowseInfo );
    TRACE (( 3, "Init search : %d", sReturn ));
    
    if ( sReturn == OK )
    {
        // OK to search
        wm_adHandle_t CellHandle;
        bool bFirstID = TRUE;
        
        // Search
        while ( ( sReturn = wm_adFindNext ( &BrowseInfo, &CellHandle ) ) == OK )
        {
            // Cell found
            wm_adInfo_t Info;
            
            // Get Info
            sReturn = wm_adInfo ( &CellHandle, &Info );
            if ( sReturn == OK )
            {
                // Info found
                ascii IntRsp [ 50 ];
                
                // Send First CRLF
                if ( bFirstID )
                {
                    bFirstID = FALSE;
                    SND_INT ( "\r\n" );
                }
                
                // Build string
                wm_sprintf ( IntRsp, "+CELL: %d,%d,%d\r\n", Info.identifier, Info.size, Info.finalised );
                
                // Send string
                SND_INT ( IntRsp );
            }
        }
        
        TRACE (( 3, "Last search return : %d", sReturn ));
    }
}


/***************************************************************************/
/*  Function   : parse_PreCommandToEmbedded                                */
/*-------------------------------------------------------------------------*/
/*  Object     : treat preparsed command to embedded                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Buffer            | X |   |   |  buffer to treat                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void parse_PreCommandToEmbedded( ascii * Buffer )
{
    if ( STR_CMP ( Buffer, "AT+WRITE=" ) )
    {
        ascii CellID [ 10 ];
        ascii CellSize [ 20 ];
        u16 iCellSize = 0;
        
        TRACE (( 2, "Write command" ));
        
        /* Write parameters command */
        /* Get Parameter */
        wm_strGetParameterString ( CellID, Buffer, 1 );

        /* Try to get CellSize to fill automatically... */
        if ( wm_strGetParameterString ( CellSize, Buffer, 2 )
          && wm_isnumstring ( CellSize ) )
        {
            // Convert to int
            iCellSize = wm_atoi ( CellSize );

            // Max size : 10KB
            if ( iCellSize > 10 * 1024 )
            {
                iCellSize = 0;
            }
        }
        
        /* Convert it */
        if ( wm_isnumstring ( CellID ) )
        {
            /* Write cell */
            s32 sReturn;
            iCellID = ( u32 ) wm_atoi ( CellID );
            
            /* Try to retrieve cell handle */
            sReturn = wm_adRetrieve ( iCellID, &CellHandle );
            TRACE (( 3, "Retrieve cell %.8X : %d", iCellID, sReturn ));
            if ( sReturn == OK )
            {
                // Cell retrieved -> Get Info
                wm_adInfo_t Info;
                sReturn = info_cell ( &Info );
                if ( ( sReturn == OK )
                  && ( !Info.finalised ) )
                {
                    // Cell not finalised yet -> Resume
                    sReturn = wm_adResume ( &CellHandle );
                    TRACE (( 3, "Resume cell %.8X : %d", iCellID, sReturn ));
                    if ( sReturn == OK )
                    {
                        // Cell resumed
                        state = STATE_WRITE;
                        open_flows();
                    }
                    else
                    {
                        TRACE (( 1, "Resume error" ));
                        SND_RSP( "\r\n->ERROR\r\n" );
                    }
                }
                else
                {
                    // Cell finalised -> try to delete
                    sReturn = wm_adDelete ( &CellHandle );
                    TRACE (( 3, "Delete cell %.8X : %d", iCellID, sReturn ));
                    if ( sReturn == OK )
                    {
                        // Cell deleted
                        SND_RSP( "\r\nOK\r\n" );
                    }
                    else
                    {
                        TRACE (( 1, "Delete error" ));
                        SND_RSP( "\r\n->ERROR\r\n" );
                    }
                }
            }
            else
            {
                // Cell does not exist -> allocate
                sReturn = wm_adAllocate ( iCellID, CELL_SIZE, &CellHandle );
                TRACE (( 3, "Allocate cell %.8X : %d", iCellID, sReturn ));
                if ( sReturn == OK )
                {
                    // Cell allocated : start write
                    if ( !iCellSize )
                    {
                        // Request User data to write
                        state = STATE_WRITE;
                        open_flows();
                    }
                    else
                    {
                        // Write automatic data in cell
                        u8 * MemBuffer = wm_osGetHeapMemory ( iCellSize );
                        u32 i;

                        // Fill buffer
                        for ( i = 0 ; i < iCellSize ; i++ )
                        {
                            MemBuffer [ i ] = '0' + ( i % 10 );
                        }

                        // Write Cell
                        sReturn = wm_adWrite ( &CellHandle, iCellSize, MemBuffer );

                        // Release memory
                        wm_osReleaseHeapMemory ( MemBuffer );

                        // Test return
                        if ( sReturn == OK )
                        {
                            // Write OK
                            TRACE (( 1, "Write OK..." ));

                            // Finalise the cell
                            sReturn = wm_adFinalise ( &CellHandle );

                            // Test return
                            if ( sReturn == OK )
                            {
                                TRACE (( 1, "Finalise OK..." ));
                                SND_RSP( "\r\nOK\r\n" );
                            }
                            else
                            {
                                TRACE (( 1, "Finalise error (%d)", sReturn ));
                                SND_RSP( "\r\n->ERROR\r\n" );
                            }
                        }
                        else
                        {
                            TRACE (( 1, "Write error (%d)", sReturn ));
                            SND_RSP( "\r\n->ERROR\r\n" );
                        }
                    }
                }
                else
                {
                    TRACE (( 1, "Allocate error" ));
                    SND_RSP( "\r\n->ERROR\r\n" );
                }
            }
        }
        else if ( STR_CMP ( CellID, "?" ) )
        {
            /* Test command */
            
            /* Display all cells info */
            display_cells();
            
            SND_RSP( "\r\nOK\r\n" );
        }
        else
        {
            TRACE (( 1, "Bad Parameter" ));
            SND_RSP( "\r\n->ERROR\r\n" );
        }
    }
    else if ( STR_CMP ( Buffer, "AT+REPAIR" ) )
    {
        // Start a solicited recompaction process
        wm_osStartTimer ( RECOMPACT_TIMER, TRUE, 1 );
    }
    else if ( STR_CMP ( Buffer, "AT+READ=" ) )
    {
        ascii CellID [ 10 ];
        
        TRACE (( 2, "Read command" ));
        
        /* Read parameters command */
        /* Get Parameter */
        wm_strGetParameterString ( CellID, Buffer, 1 );
        
        /* Convert it */
        if ( wm_isnumstring ( CellID ) )
        {
            /* Read cell */
            s32 sReturn;
            iCellID = ( u32 ) wm_atoi ( CellID );
            
            /* Try to retrieve cell handle */
            sReturn = wm_adRetrieve ( iCellID, &CellHandle );
            TRACE (( 3, "Retrieve cell %.8X : %d", iCellID, sReturn ));
            if ( sReturn == OK )
            {
                // Cell retrieved -> Get Info
                wm_adInfo_t Info;
                info_cell ( &Info );
                
                // Read
                state = STATE_READ;
                open_flows();
            }
            else
            {
                TRACE (( 1, "Retrieve error" ));
                SND_RSP( "\r\n->ERROR\r\n" );
            }
        }
        else if ( STR_CMP ( CellID, "?" ) )
        {
            /* Test command */
            
            /* Display all cells info */
            display_cells();
            
            SND_RSP( "\r\nOK\r\n" );
        }
        else
        {
            TRACE (( 1, "Bad Parameter" ));
            SND_RSP( "\r\n->ERROR\r\n" );
        }
    }
    else if ( STR_CMP ( Buffer, "AT+INSTALL=" ) )
    {
        ascii CellID [ 10 ];
        
        TRACE (( 2, "Install command" ));
        
        /* Install parameters command */
        /* Get Parameter */
        wm_strGetParameterString ( CellID, Buffer, 1 );
        
        /* Convert it */
        if ( wm_isnumstring ( CellID ) )
        {
            /* Install cell */
            s32 sReturn;
            iCellID = ( u32 ) wm_atoi ( CellID );
            
            /* Try to retrieve cell handle */
            sReturn = wm_adRetrieve ( iCellID, &CellHandle );
            TRACE (( 3, "Retrieve cell %.8X : %d", iCellID, sReturn ));
            if ( sReturn == OK )
            {
                // Cell retrieved -> Install
                sReturn = wm_adInstall ( &CellHandle );
                TRACE (( 3, "Install cell %.8X : %d", iCellID, sReturn ));
                if ( sReturn != OK )
                {
                    TRACE (( 1, "Install error" ));
                    SND_RSP( "\r\n->ERROR\r\n" );
                }
            }
            else
            {
                TRACE (( 1, "Retrieve error" ));
                SND_RSP( "\r\n->ERROR\r\n" );
            }
        }
        else
        {
            TRACE (( 1, "Bad Parameter" ));
            SND_RSP( "\r\n->ERROR\r\n" );
        }
    }
    else if ( STR_CMP ( Buffer, "AT+FORMAT\r" ) )
    {
        s32 sReturn;
        TRACE (( 2, "Format command" ));
        
        /* Format volume */
        sReturn = wm_adFormat();
        TRACE (( 3, "Format volume : %d", sReturn ));
        if ( sReturn == OK )
        {
            SND_RSP( "\r\nOK\r\n" );
        }
        else
        {
            TRACE (( 1, "Format error" ));
            SND_RSP( "\r\n->ERROR\r\n" );
        }
    }
    else
    {
        /* Other commands : transmit to AT */
        SND_CMD_EXT ( Buffer );
    }
}



/***************************************************************************/
/*  Function   : wm_apmAppliInit1                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application initialisation                       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Init              |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 wm_apmAppliInit1 ( wm_apmInitType_e InitType )
{
    wm_osDebugTrace ( 1, "Data storage application Init : %d", InitType );
    wm_osDebugTrace ( 1, __DATE__ );
    wm_osDebugTrace ( 1, __TIME__ );

    // Subscribe to commands flow
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_EMBEDDED_TREATMENT );
    
    // Display download result
    switch ( InitType )
    {
        case WM_APM_DOWNLOAD_SUCCESS :
            wm_atSendUnsolicitedExternalApp ( 28, "\r\nDownload successfull...\r\n" );
        break;
        
        case WM_APM_DOWNLOAD_ERROR :
            wm_atSendUnsolicitedExternalApp ( 22, "\r\nDownload error...\r\n" );
        break;
    }
    
    // Trace stats
    trace_Stats();

    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliParser1                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer task body                                        */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 wm_apmAppliParser1 ( wm_apmMsg_t * pMessage )
{
    wm_osDebugTrace ( 1, "Embedded Application Task 1 Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            if ( pMessage->Body.OSTimer.Ident == WAIT_TIMER )
            {
                // Wait again
                wait_dataLinkReady();
            }
            else if ( pMessage->Body.OSTimer.Ident == RECOMPACT_TIMER )
            {
                // Start or continue recompact process
                static bool bInitDone = FALSE;
                s32 sReturn;
                if ( !bInitDone )
                {
                    // Init Recompact process
                    sReturn = wm_adRecompactInit();
                    wm_osDebugTrace ( 2, "Recompact Init : %d", sReturn );
                    
                    // Test for success
                    if ( sReturn == OK )
                    {
                        // Ready for next steps
                        bInitDone = TRUE;
                    }
                }
                else
                {
                    // Recompact next steps
                    sReturn = wm_adRecompact();
                    wm_osDebugTrace ( 2, "Recompact : %d", sReturn );
                    
                    // Test for success
                    if ( sReturn >= 100 )
                    {
                        // Recompaction done
                        wm_osDebugTrace ( 2, "Recompaction done" );
                        bInitDone = FALSE;

                        // Stop cyclic timer
                        wm_osStopTimer ( RECOMPACT_TIMER );

                        SND_RSP ( "\r\nOK\r\n" );
                    }
                }
            }
        break;
        
        
        case WM_AT_CMD_PRE_PARSER :
            /*=====================*/
            CurrentPort = pMessage->Body.ATCmdPreParser.Source;
            TRACE (( 1, "-> Command from %d", CurrentPort ));
            parse_PreCommandToEmbedded ( pMessage->Body.ATCmdPreParser.StrData );
		break;

     
        case WM_OS_RELEASE_MEMORY :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_RELEASE_MEMORY" );
            
            // Continue data sending
            if ( ( !bFlowControl ) && ( state == STATE_READ ) )
            {
                if ( !bEnd )
                {
                    read_cell();
                }
                else
                {
                    // Wait for data sending end
                    wait_dataLinkReady();
                }
            }
        break;
        
        
        case WM_FCM_RECEIVE_BLOCK :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RECEIVE_BLOCK" );
            
            // Release credit
            wm_fcmCreditToRelease ( pMessage->Body.FCMReceiveBlock.FlowId, 1 );
            
            // Write cell, unless the only received char is Ctrl-Z
            if ( ( pMessage->Body.FCMReceiveBlock.DataLength == 1 )
              && ( pMessage->Body.FCMReceiveBlock.Data[0] == '\x1a' ) )
            {
                // End of write -> Finalise
                s32 sReturn = wm_adFinalise ( &CellHandle );
                TRACE (( 2, "Finalise cell : %d", sReturn ));
                
                // Switch back to AT mode
                wm_ioSerialSwitchState ( pMessage->Body.FCMReceiveBlock.FlowId - WM_FCM_V24, WM_IO_SERIAL_AT_MODE );
                TRACE (( 1, "Switch flow %d to data mode", pMessage->Body.FCMReceiveBlock.FlowId - WM_FCM_V24 ));
            }
            else
            {
                // Write cell
                s32 sReturn = wm_adWrite ( &CellHandle,
                                           pMessage->Body.FCMReceiveBlock.DataLength,
                                           pMessage->Body.FCMReceiveBlock.Data );
                TRACE (( 2, "Write cell : %d", sReturn ));
                
                // Echo a receive "."
                {
                    wm_fcmSendBlock_t * Block = wm_osGetHeapMemory ( sizeof ( wm_fcmSendBlock_t ) + 1 );
                    Block->DataLength = 1;
                    Block->Data [ 0 ] = '.';
                    
                    // Submit data
                    if ( wm_fcmSubmitData ( UsedFlow, Block ) <= WM_FCM_ERR_NO_CREDIT )
                    {
                        // Release block
                        wm_osReleaseHeapMemory ( Block );
                    }
                }
            }
        break;
        
        
        case WM_FCM_OPEN_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_OPEN_FLOW" );
            
            // Switch flow to Data mode
            {
                wm_ioSerialSwitchState ( pMessage->Body.FCMOpenFlow.FlowId - WM_FCM_V24, WM_IO_SERIAL_DATA_MODE );
                TRACE (( 1, "Switch flow %d to data mode", pMessage->Body.FCMOpenFlow.FlowId - WM_FCM_V24 ));
            }
        break;
        
        
        case WM_FCM_CLOSE_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_CLOSE_FLOW" );
            
            // Process done
            SND_RSP ( "\r\nOK\r\n" );
        break;
        
        
        case WM_FCM_RESUME_DATA_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RESUME_DATA_FLOW" );
            
            // Resume data sending
            bFlowControl = FALSE;
            read_cell();
        break;
        
        
        case WM_IO_SERIAL_SWITCH_STATE_RSP :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_IO_SERIAL_SWITCH_STATE_RSP" );
            
            // AT mode -> close flow
            if ( pMessage->Body.IOSerialSwitchStateRsp.SerialMode == WM_IO_SERIAL_AT_MODE )
            {
                s32 sReturn = wm_fcmClose ( UsedFlow );
                TRACE (( 1, "Close flow %d : %d", UsedFlow, sReturn ));
            }
            // DATA mode / Read mode, start to display datas
            else if ( ( pMessage->Body.IOSerialSwitchStateRsp.SerialMode == WM_IO_SERIAL_DATA_MODE )
                   && ( state == STATE_READ ) )
            {
                Offset = 0;
                bEnd = bFlowControl = FALSE;
                read_cell();
            }
        break;
     
     
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type" );
        break;
  
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}


/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmTask                                                             */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
const wm_apmTask_t wm_apmTask[] =
{
{ wm_apmCustomStackSize, wm_apmCustomStack1, wm_apmAppliInit1, wm_apmAppliParser1 },
{ wm_apmCustomStackSize, wm_apmCustomStack2, RecompactInit, RecompactParser },
{ 0, NULL, NULL, NULL }
};
