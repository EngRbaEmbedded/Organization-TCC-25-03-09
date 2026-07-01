/********************************************************************************************/
/*  Remote_term.c   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/*  File       : Remote_term.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Remote_Terminal\src\remote_term.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-uart update / offline mode 
 *           |        |                | process                            
 * ----------+--------+----------------+-------------------------------------
 *  23.10.03 | dpo    | 1.2            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.1            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  14.11.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"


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

/* String To Send List */
wm_lst_t    StringList;

/* Flag for FCM State */
bool        bFCMIsReady = TRUE;

/* Flag for Data call running */
bool        bIsDataCallRunning = FALSE;

/* AT command buffer */
ascii       ATCommand[ 512 ];

/* BackSpace sequence */
#define     BKSP    '\x08'
#define     BKSPSEQ "\x08 \x08"

/* Used flow */
#define     USED_FLOW   WM_FCM_DATA

// For debug purpose
//#define     USED_FLOW   WM_FCM_V24


/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/

void SendString ( ascii * StringToSend )
{
    ascii               *StringCopy;
    wm_fcmSendBlock_t   *BlockToSend;
    
    /* Add string to list if exist */
    if ( StringToSend  && wm_strlen ( StringToSend ) )
    {
        /* Copy string to send */
        StringCopy = wm_osGetHeapMemory ( ( u16 ) ( wm_strlen ( StringToSend ) + 1 ) );
        wm_strcpy ( StringCopy, StringToSend );
        
        /* Add string to list */
        wm_lstAddItem ( StringList, StringCopy );
    }
    
    /* Send string via GSM Data if flow is ready */
    if ( bFCMIsReady )
    {
        /* Send string while there is one in the list, or until flow is not ready */
        while ( ( StringCopy = wm_lstGetItem ( StringList, 0 ) ) != NULL )
        {
            /* Build block to send */
            BlockToSend = wm_osGetHeapMemory ( ( u16 ) ( sizeof ( wm_fcmSendBlock_t ) + wm_strlen ( StringCopy ) ) );
            BlockToSend->DataLength = wm_strlen ( StringCopy );
            wm_memcpy ( ( ascii * ) BlockToSend->Data, StringCopy, wm_strlen ( StringCopy ) );
            
            /* Remove string from list */
            wm_lstDeleteItem ( StringList, 0 );
            
            /* Send Block */
            if ( wm_fcmSubmitData ( USED_FLOW, BlockToSend ) == WM_FCM_EOK_NO_CREDIT )
            {
                /* Block sent, but flow not ready to send more data */
                bFCMIsReady = FALSE;
                return;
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
/*  InitType          |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 wm_apmAppliInit ( wm_apmInitType_e  InitType )
{
    wm_osDebugTrace ( 1, "Remote Terminal" );
    
    /* Subscribe to unsolicited responses in broadcast mode */
    wm_atUnsolicitedSubscription( WM_AT_UNSOLICITED_BROADCAST );
    
    /* Subscribe to intermediate responses in broadcast mode */
    wm_atIntermediateSubscription( WM_AT_INTERMEDIATE_BROADCAST );
    
    /* Open Flow */
    wm_fcmOpen ( USED_FLOW, 0 );
    
    /* Initialize String To Send list */
    StringList = wm_lstCreate ( WM_LIST_NONE, NULL );
    
    /* Init AT command string */
    ATCommand[ 0 ] = 0;

    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliParser                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Customer task body                                        */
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
    switch ( pMessage->MsgTyp )
    {
        case WM_AT_RESPONSE : 
            /*==================*/
            
            /* Check CONNECT response to ATA */
            if ( !wm_strncmp ( pMessage->Body.ATResponse.StrData, "\r\nCONNECT", 9 ) )
            {
                wm_osDebugTrace ( 1, "CONNECT" );
                
                /* Set Data call flag */
                bIsDataCallRunning = TRUE;
            }
            
            if ( bIsDataCallRunning )
            {
                wm_osDebugTrace ( 1, "Response to send via GSM data" );
                
                /* Send response */
                SendString ( pMessage->Body.ATResponse.StrData );
            }
        break;
     
        case WM_AT_UNSOLICITED :
            /*=====================*/
            /* Check for End of call */
            if ( !wm_strcmp ( pMessage->Body.ATUnsolicited.StrData, "\r\nNO CARRIER\r\n" )
              && ( USED_FLOW == WM_FCM_DATA ) )
            {
                wm_osDebugTrace ( 1, "No Carrier" );
                
                /* Reset flag */
                bIsDataCallRunning = FALSE;
                
                /* Close flows */
                wm_fcmClose ( USED_FLOW );
                
                /* Clear List */
                wm_lstClear ( StringList );
            }
            
            if ( bIsDataCallRunning )
            {
                wm_osDebugTrace ( 1, "Unsolicited to send via GSM data" );
                
                /* Send intermediate */
                SendString ( pMessage->Body.ATIntermediate.StrData );
            }
            
            if ( !wm_strcmp ( pMessage->Body.ATUnsolicited.StrData, "\r\nRING\r\n" ) )
            {
                wm_osDebugTrace ( 1, "Incoming call" );
                
                /* Send ata to answer call */
                wm_atSendCommand ( 5, WM_AT_SEND_RSP_TO_EMBEDDED, "ata\r" );
            }
        break;
        
        case WM_AT_INTERMEDIATE :
            /*=====================*/
            
            if ( bIsDataCallRunning )
            {
                wm_osDebugTrace ( 1, "Intermediate to send via GSM data" );
                
                /* Send intermediate */
                SendString ( pMessage->Body.ATIntermediate.StrData );
            }
        break;
        
        case WM_FCM_OPEN_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Flow Opened" );
            
            if ( ( pMessage->Body.FCMOpenFlow.FlowId >= WM_FCM_V24 )
              && ( USED_FLOW >= WM_FCM_V24  ) )
            {
                wm_osDebugTrace ( 1, "Switch V24 to data state" );
                
                /* If V24 flow is used, switch it to Data mode */
                wm_ioSerialSwitchState ( ( wm_ioPort_e ) ( USED_FLOW - WM_FCM_V24 ), WM_IO_SERIAL_DATA_MODE );
            }
        break;
        
        case WM_FCM_CLOSE_FLOW :
        {
            /*=====================*/
            wm_osDebugTrace ( 1, "Flow Closed : Open it again" );
                
            /* Flow is close, re-open it */
            wm_fcmOpen ( USED_FLOW, 0 );
        }
        break;
        
        case WM_IO_SERIAL_SWITCH_STATE_RSP :
            /*=====================*/
            if ( pMessage->Body.IOSerialSwitchStateRsp.SerialMode == WM_IO_SERIAL_DATA_MODE )
            {
                wm_osDebugTrace ( 1, "V24 Flow switched to data mode" );
            
                bIsDataCallRunning = TRUE;
            }
            else
            {
                wm_osDebugTrace ( 1, "V24 Flow switched to offline mode" );
            
                bIsDataCallRunning = FALSE;
            }
        break;
        
        case WM_FCM_RESUME_DATA_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Resume Data Flow" );
            
            /* On GSM DATA flow resume, continue to send strings */
            if ( pMessage->Body.FCMResumeFlow == USED_FLOW )
            {
                /* Set Flow Ready flag */
                bFCMIsReady = TRUE;
                
                /* Flush remaining strings if any */
                SendString ( NULL );
            }
        break;
        
        case WM_FCM_RECEIVE_BLOCK :
            /*=====================*/
            wm_osDebugTrace ( 1, "Receive Data Block" );
            
            /* On GSM DATA block, get AT command */
            if ( pMessage->Body.FCMReceiveBlock.FlowId == USED_FLOW )
            {
                /* Scan received string */
                u16     i,
                        ATLastLength = wm_strlen ( ATCommand );
                ascii * RecString = ( ascii * ) pMessage->Body.FCMReceiveBlock.Data;
                for ( i = 0 ; i < pMessage->Body.FCMReceiveBlock.DataLength ; i++ )
                {
                    /* If string is empty, search for 'a' */
                    if ( ( wm_strlen ( ATCommand ) == 0 )
                      && ( ( RecString [ i ] == 'a' )
                        || ( RecString [ i ] == 'A' ) ) )
                    {
                        /* First A received */
                        ATCommand[ 0 ] = RecString [ i ];
                        ATCommand[ 1 ] = 0;
                        continue;
                    }
                    
                    /* If string contains 'a', search for 't' */
                    /* Else : nothing to do */
                    if ( ( wm_strlen ( ATCommand ) == 1 )
                      && ( ( RecString [ i ] == 't' )
                        || ( RecString [ i ] == 'T' ) ) )
                    {
                        /* T or received */
                        ATCommand[ 1 ] = RecString [ i ];
                        ATCommand[ 2 ] = 0;
                        continue;
                    }
                    
                    /* AT mode : echo each char until '\r' */
                    if ( wm_strlen ( ATCommand ) >= 2 )
                    {
                        if ( RecString [ i ] == BKSP )
                        {
                            /* Backspace */
                            if ( wm_strlen ( ATCommand ) > 2 )
                            {
                                /* Something to erase */
                                
                                if ( wm_strlen ( ATCommand ) <= ATLastLength )
                                {
                                    /* Something to erase on remote echo */
                                    SendString ( BKSPSEQ );
                                    ATLastLength--;
                                }
                                
                                /* Erase last character */
                                ATCommand [ wm_strlen ( ATCommand ) - 1 ] = 0;
                            }
                            
                            continue;
                        }
                        
                        /* Non Backspace char : add it to command */
                        ATCommand [ wm_strlen ( ATCommand ) + 1 ] = 0;
                        ATCommand [ wm_strlen ( ATCommand ) ] = RecString [ i ];
                        
                        /* Check for \r */
                        if ( RecString [ i ] == '\r' )
                        {
                            /* Echo Command */
                            SendString ( ATCommand + ATLastLength );
                            
                            wm_osDebugTrace ( 1, "Send Command" );
                            
                            /* Send Command */
                            wm_atSendCommand ( ( u16 ) ( wm_strlen ( ATCommand ) + 1 ), WM_AT_SEND_RSP_TO_EMBEDDED, ATCommand );
                            
                            /* Check for End of call */
                            if ( !wm_stricmp ( ATCommand, "ath\r" )
                              && ( USED_FLOW == WM_FCM_DATA ) )
                            {
                                wm_osDebugTrace ( 1, "ATH" );
                                
                                /* Reset flag */
                                bIsDataCallRunning = FALSE;
                                
                                /* Close flow */
                                wm_fcmClose ( USED_FLOW );
                                
                                /* Clear List */
                                wm_lstClear ( StringList );
                            }
                            
                            /* Reset Command */
                            ATCommand [ 0 ] = 0;
                            ATLastLength = 0;
                        }
                    }
                }
                
                /* Echo Command if needed */
                SendString ( ATCommand + ATLastLength );
            }
            
            /* Release one credit */
            wm_fcmCreditToRelease ( pMessage->Body.FCMReceiveBlock.FlowId, 1 );
        break;
        
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type (%.4X)", pMessage->MsgTyp );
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
