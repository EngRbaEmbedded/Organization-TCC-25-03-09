/********************************************************************************************/
/*  HighSpeed.c   -  Copyright Wavecom S.A. (c) 2003                                        */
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
/*  File       : HighSpeed.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : HighSpeed FCM test application                            */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Highspeed_FCM_Test\src\highspeed.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  07.04.04 | DPO    | 1.5            | * Update to use current UART by def
 *           |        |                | ault                               
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.4            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | dpo    | 1.3            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.2            | * Remove warnings for RTE (again)  
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.1            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  15.05.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

#define __AT_SEND_VAR__
#include "at_send.h"
#undef __AT_SEND_VAR__

/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmCustomStack                                                      */
/*  wm_apmCustomStackSize                                                  */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
#define wm_apmCustomStackSize   1024
u32 wm_apmCustomStack[ wm_apmCustomStackSize / 4 ];


/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/

/* Send Method type */
typedef enum
{
    SEND_METHOD_REL_MEM,        // Wait release memory message to send next packet
    SEND_METHOD_WAIT_100_MS,    // Wait 100ms to send next packet
    SEND_METHOD_WAIT_18_MS,     // Wait 18ms to send next packet
    
    SEND_METHOD_LAST
} SendMethod_e;

/* Timer IDs */
#define TIMER_NEXT  0
#define TIMER_WAIT  1

/* Default Values */
#define DEFAULT_USED_FLOW       WM_FCM_V24
#define DEFAULT_NB_MAX_PACK     10
#define DEFAULT_SIZE_MAX_PACK   255
#define DEFAULT_SEND_METHOD     SEND_METHOD_REL_MEM

wm_fcmFlow_e    UsedFlow;       // Used flow for test
u16             NbWaitCredits;  // Number of wait credits occured in test
u16             NbPackets;      // Number of sent packets
u16             NbMaxPack;      // Maximum number of packets
u32             SizeMaxPack;    // Packets size
u16             TimeWaited;     // Time waited for empty buffer
SendMethod_e    SendMethod;     // Send Method

bool            bWaitCallEnd;   // Flag for end of data call

/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/

/***************************************************************************/
/*  Function   : CloseFlows                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Close the flows, using the right API                      */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void CloseFlows ( void )
{
    s32 sReturn;
    bWaitCallEnd = FALSE;
    
    // The End : close flow
    sReturn = wm_fcmClose ( UsedFlow );
    wm_osDebugTrace ( 2, "Close flow %d : %d", UsedFlow, sReturn );
}

/***************************************************************************/
/*  Function   : DataEnd                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Process the end of the test (flow switch and close)       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void DataEnd ( void )
{
    // Test flow buffer
    if ( wm_fcmQuery ( UsedFlow, WM_FCM_WAY_FROM_EMBEDDED ) == WM_FCM_BUFFER_NOT_EMPTY )
    {
        // Just wait some time before the end.....
        wm_osStartTickTimer ( TIMER_WAIT, FALSE, 1 );
        TimeWaited++;
        return;
    }
    
    // Test flow
    if ( UsedFlow >= WM_FCM_V24 )
    {
        // Switch back to AT mode
        wm_ioSerialSwitchState ( UsedFlow - WM_FCM_V24, WM_IO_SERIAL_AT_MODE );
    }
    else
    {
        // GSM data or GPRS : wait for ATH or NO CARRIER to close flows
        SND_RSP ( "\r\nWaiting for end of call...\r\n" );
        bWaitCallEnd = TRUE;
    }
}



/***************************************************************************/
/*  Function   : DataSend                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Build and send data packets                               */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void DataSend ( void )
{
    wm_fcmSendBlock_t   * Block;
    u16                 i;
    s32                 sReturn;
    
    // Test Nb Packets
    if ( NbPackets >= NbMaxPack )
    {
        // All packets sent
        DataEnd();
        
        return;
    }
    
    // Block send
    Block = ( wm_fcmSendBlock_t * ) wm_osGetHeapMemory ( ( u16 ) ( SizeMaxPack + 10 + sizeof ( wm_fcmSendBlock_t ) ) );
    if ( Block )
    {
        // Build block
        wm_sprintf ( ( ascii * ) Block->Data, "\r\n%d\r\n", NbPackets );
        i = wm_strlen ( ( ascii * ) Block->Data );
        Block->DataLength = i + SizeMaxPack;
        
        // Fill block
        for ( ; i < Block->DataLength ; i++ )
        {
            Block->Data [ i ] = 'a' + ( NbPackets % 26 );
        }
        
        // Send Block
        sReturn = wm_fcmSubmitData ( UsedFlow, Block );
        wm_osDebugTrace ( 2, "Send block on flow %d : %d", UsedFlow, sReturn );
        if ( sReturn <= WM_FCM_ERR_NO_CREDIT )
        {
            // No more credit : wait for resume
            NbWaitCredits++;
            
            // Release block
            wm_osReleaseHeapMemory ( ( void * ) Block );
        }
        else
        {
            // One packet more
            NbPackets++;
            
            // Next event : swith on Send Method
            switch ( SendMethod )
            {
                case SEND_METHOD_WAIT_100_MS :
                    // Wait 100ms until next data send
                    wm_osStartTimer ( TIMER_NEXT, FALSE, 1 );
                break;
                
                case SEND_METHOD_WAIT_18_MS :
                    // Wait 18ms until next data send
                    wm_osStartTickTimer ( TIMER_NEXT, FALSE, 1 );
                break;
                
                case SEND_METHOD_REL_MEM :
                    // Wait release memory message
                break;
            }
        }
    }
}



/***************************************************************************/
/*  Function   : wm_apmAppliInit                                           */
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
s32 wm_apmAppliInit ( wm_apmInitType_e InitType )
{
    wm_osDebugTrace ( 1, "FCM HighSpeed test application" );

    // Subscribe to command flow
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_EMBEDDED_TREATMENT );
    
    // Subscribe to unsolicited flow
    wm_atUnsolicitedSubscription ( WM_AT_UNSOLICITED_BROADCAST );

    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliParser                                         */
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
s32 wm_apmAppliParser ( wm_apmMsg_t * pMessage )
{
    s32 sReturn;
    wm_osDebugTrace ( 1, "Embedded Application Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_TIMER" );
            
            // Check TimerID
            switch ( pMessage->Body.OSTimer.Ident )
            {
                case TIMER_NEXT :
                    // Block sent, continue !!!
                    DataSend();
                break;
                
                case TIMER_WAIT :
                    // Retry
                    DataEnd();
                break;
            }
        break;
        
        
        case WM_AT_CMD_PRE_PARSER :
            /*=====================*/
            CurrentPort = pMessage->Body.ATCmdPreParser.Source;
            wm_osDebugTrace ( 1, "Embedded : WM_AT_CMD_PRE_PARSER from %d", CurrentPort );
            
            // Filter AT+GO command
            if ( ! wm_strnicmp ( "AT+GO", pMessage->Body.ATCmdPreParser.StrData, 5 ) )
            {
                ascii Buffer [ 30 ];
                
                // AT+GO command
                wm_osDebugTrace ( 1, "AT+GO command" );
                
                // Check Flag
                if ( bWaitCallEnd )
                {
                    // Bad flow ID
                    wm_osDebugTrace ( 1, "Wait for end of call" );
                    SND_RSP ( "\r\nERROR\r\n" );
                    return OK;
                }
                
                // Check parameters
                // P0 : Used flow
                if ( wm_strGetParameterString ( Buffer, pMessage->Body.ATCmdPreParser.StrData, 1 )
                  && Buffer [ 0 ]
                  && wm_isnumstring ( Buffer ) )
                {
                    // P0 set
                    UsedFlow = ( wm_fcmFlow_e ) wm_atoi ( Buffer );
                    if ( UsedFlow >= WM_FCM_LAST_FLOW )
                    {
                        // Bad flow ID
                        wm_osDebugTrace ( 1, "Bad flow ID" );
                        SND_RSP ( "\r\nERROR\r\n" );
                        return OK;
                    }
                }
                else
                {
                    // Default value
                    UsedFlow = DEFAULT_USED_FLOW + CurrentPort;
                }
                
                // P1 : Nb of packets
                if ( wm_strGetParameterString ( Buffer, pMessage->Body.ATCmdPreParser.StrData, 2 )
                  && Buffer [ 0 ]
                  && wm_isnumstring ( Buffer ) )
                {
                    // P1 set
                    NbMaxPack = ( u16 ) wm_atoi ( Buffer );
                }
                else
                {
                    // Default value
                    NbMaxPack = DEFAULT_NB_MAX_PACK;
                }
                
                // P2 : Size of packets
                if ( wm_strGetParameterString ( Buffer, pMessage->Body.ATCmdPreParser.StrData, 3 )
                  && Buffer [ 0 ]
                  && wm_isnumstring ( Buffer ) )
                {
                    // P2 set
                    SizeMaxPack = ( u32 ) wm_atoi ( Buffer );
                    if ( SizeMaxPack > ( 0xFFFF - 10 ) )
                    {
                        // Bad Size
                        wm_osDebugTrace ( 1, "Bad Size" );
                        SND_RSP ( "\r\nERROR\r\n" );
                        return OK;
                    }
                }
                else
                {
                    // Default value
                    SizeMaxPack = DEFAULT_SIZE_MAX_PACK;
                }
                
                // P3 : Send method
                if ( wm_strGetParameterString ( Buffer, pMessage->Body.ATCmdPreParser.StrData, 4 )
                  && Buffer [ 0 ]
                  && wm_isnumstring ( Buffer ) )
                {
                    // P3 set
                    SendMethod = ( SendMethod_e ) wm_atoi ( Buffer );
                    if ( SendMethod >= SEND_METHOD_LAST )
                    {
                        // Bad Send method
                        wm_osDebugTrace ( 1, "Bad Send method" );
                        SND_RSP ( "\r\nERROR\r\n" );
                        return OK;
                    }
                }
                else
                {
                    // Default value
                    SendMethod = DEFAULT_SEND_METHOD;
                }
                
                wm_osDebugTrace ( 1, "Used flow : %d ; Nb Packets : %d ; Packets size : %d ; Send Method %d", UsedFlow, NbMaxPack, SizeMaxPack, SendMethod );
                
                // Init vars
                NbPackets = NbWaitCredits = TimeWaited = 0;
                
                // Open flows
                sReturn = wm_fcmOpen ( UsedFlow, 0 );
                wm_osDebugTrace ( 1, "FCM open flow %d : %d", UsedFlow, sReturn );
                if ( sReturn < 0 )
                {
                    // FCM open error
                    SND_RSP ( "\r\nERROR\r\n" );
                }
            }
            else if ( bWaitCallEnd
                   && ( ! wm_strnicmp ( "ATH", pMessage->Body.ATCmdPreParser.StrData, 3 ) ) )
            {
                // End of call : wait for OK
                _SND_CMD ( pMessage->Body.ATCmdPreParser.StrData, WM_AT_SEND_RSP_BROADCAST );
            }
            else
            {
                // Send command to Wavecom core
                wm_osDebugTrace ( 1, "Forward command" );
                SND_CMD_EXT ( pMessage->Body.ATCmdPreParser.StrData );
            }
		break;
		
		
		case WM_AT_RESPONSE :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_RESPONSE" );
            
            // OK response to ATH : Close Flows
            CloseFlows();
        break;
        
        
        case WM_AT_UNSOLICITED :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_UNSOLICITED" );
            
            // Check for NO CARRIER
            if ( bWaitCallEnd
              && ( ! wm_strnicmp ( "NO CARRIER", ( ascii * ) ( &pMessage->Body.ATUnsolicited.StrData [ 0 ] + 2 ), 10 ) ) )
            {
                // End of call : Close Flows
                CloseFlows();
            }
        break;

     
        case WM_OS_RELEASE_MEMORY :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_RELEASE_MEMORY" );
            
            // Check Send method
            if ( SendMethod == SEND_METHOD_REL_MEM )
            {
                // Block sent, continue !!!
                DataSend();
            }
        break;
        
        
        case WM_FCM_RECEIVE_BLOCK :
        {
            /*=====================*/
            s32 sReturn;
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RECEIVE_BLOCK" );
            
            // For the moment : just release
            sReturn = wm_fcmCreditToRelease ( pMessage->Body.FCMReceiveBlock.FlowId, 1 );
            wm_osDebugTrace ( 1, "Release 1 credit on flow %d : %d", pMessage->Body.FCMReceiveBlock.FlowId, sReturn );
        }
        break;
        
        
        case WM_FCM_OPEN_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_OPEN_FLOW (%d)", pMessage->Body.FCMOpenFlow.FlowId );
            
            // Check for used flow
            if ( pMessage->Body.FCMOpenFlow.FlowId == UsedFlow )
            {
                // Check for size
                wm_osDebugTrace ( 1, "Packet max allowed size %d", pMessage->Body.FCMOpenFlow.DataMaxToSend );
                if ( pMessage->Body.FCMOpenFlow.DataMaxToSend
                  && ( SizeMaxPack > pMessage->Body.FCMOpenFlow.DataMaxToSend ) )
                {
                    // Packet size too big
                    wm_osDebugTrace ( 1, "Packet size too big" );
                    CloseFlows();
                    return OK;
                }
                
                // Check for V24
                if ( UsedFlow >= WM_FCM_V24 )
                {
                    // Switch to data mode before
                    wm_ioSerialSwitchState ( UsedFlow - WM_FCM_V24, WM_IO_SERIAL_DATA_MODE );
                }
                else
                {
                    // Go Go Go
                    DataSend();
                }
            }
        break;
        
        
        case WM_FCM_CLOSE_FLOW :
        {
            ascii ReportStr [ 200 ];
            
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_CLOSE_FLOW (%d)", pMessage->Body.FCMCloseFlow );
            
            // Test Flow ID
            if ( pMessage->Body.FCMCloseFlow == UsedFlow )
            {
                if ( NbPackets )
                {
                    // The End : display report
                    u32 RealTimeWaited = ( TimeWaited * 185 ) / 10;
                    wm_sprintf ( ReportStr, "\r\n%d data blocks sent (%d bytes) with method %d\r\nWaited %d ms for empty buffer\r\n%d \"Wait Credits\" events\r\n",
                                            NbPackets,
                                            SizeMaxPack,
                                            SendMethod,
                                            RealTimeWaited,
                                            NbWaitCredits );
                    SND_RSP ( ReportStr );
                }
                else
                {
                    // Size error
                    SND_RSP ( "\r\nERROR\r\n" );
                }
            }
        }
        break;
        
        
        case WM_FCM_RESUME_DATA_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RESUME_DATA_FLOW" );
            
            // Go further...
            DataSend();
        break;
        
        
        case WM_IO_SERIAL_SWITCH_STATE_RSP :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_IO_SERIAL_SWITCH_STATE_RSP" );
            
            // Check switched mode
            if ( pMessage->Body.IOSerialSwitchStateRsp.SerialMode == WM_IO_SERIAL_DATA_MODE )
            {
                // Go Go Go
                DataSend();
            }
            else
            {
                // Close flows
                CloseFlows();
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
{ wm_apmCustomStackSize, wm_apmCustomStack, wm_apmAppliInit, wm_apmAppliParser },
{ 0, NULL, NULL, NULL },
{ 0, NULL, NULL, NULL }
};
