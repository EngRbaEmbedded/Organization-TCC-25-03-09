/********************************************************************************************/
/*  FTP.c   -  Copyright Wavecom S.A. (c) 2003										        */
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
/*  File       : FTP.c                                                     */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : FTP application                                           */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\FTP\src\FTP.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  07.06.04 | DPO    | 1.2            | * Update Call Stack Size           
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.1            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  29.08.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "adl_global.h"
#include "ipconnect.h"


/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmCustomStack                                                      */
/*  wm_apmCustomStackSize                                                  */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
u32 wm_apmCustomStack [ 384 ];
const u16 wm_apmCustomStackSize = sizeof ( wm_apmCustomStack );

// Libraries Trace levels definition, required for link
u8 ip_TraceLevel = 19; // IP Interface Library


/* Constants */
static const ascii * _FTP_STR_CMD   =   "AT+FTP";
#define FTP_STR_CMD     ( ascii * ) _FTP_STR_CMD

/* Variables */
u8 ftp_Mode;
u8 ftp_State;
s8 ftp_V24Handle;
s32 ftp_Result;
u16 ftp_PutLength;


/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/

// V24 Ctrl handler
bool ftp_V24CtrlHandler ( u8 Event )
{
    TRACE (( 1, "V24 event %d", Event ));
    
    // Switch on event
    switch ( Event )
    {
        case ADL_FCM_EVENT_V24_AT_MODE :
        {
            ascii RspStr [ 50 ];
            
            // Switched to at mode : FTP end
            ftp_State = 0;

            // Print result
            wm_sprintf ( RspStr, "\r\n%s: %d,%d\r\n", FTP_STR_CMD + 2, ftp_Mode, ftp_Result );
            adl_atSendResponse ( ADL_AT_UNS, RspStr );
        }
        break;
    }
    
    // Never allow external switch
    return FALSE;
}

// V24 Data handler
bool ftp_V24DataHandler ( u16 DataLength, u8 * Data )
{
    bool bEnd = FALSE;
    u16 i;
    TRACE (( 1, "V24 data (size %d)", DataLength ));
    
    // Search for end of file char
    for ( i = 0 ; i < DataLength ; i++ )
    {
        if ( Data [ i ] == '\x1a' )
        {
            bEnd = TRUE;
            break;
        }
    }
    
    // Send data for FTP put
    if ( ftp_Mode == IP_FTP_MODE_PUT )
    {
        // Check if Put is ready...
        if ( ftp_PutLength )
        {
            s8 sReturn = ed_SendData ( Data, DataLength > ftp_PutLength ? ftp_PutLength : DataLength, bEnd );
            TRACE (( 1, "Send Data result : %d", sReturn ));
            
            // Reset PutLength
            ftp_PutLength = 0;
        }
    }
    
    // Release all credits
    return TRUE;
}

// FTP put Data handler
void ftp_PutDataHandler ( u16 DataLen )
{
    TRACE (( 1, "FTP PUT Data Handler ; size %d", DataLen ));
    
    // Save Length
    ftp_PutLength = DataLen;
}

// FTP get Data handler
u16 ftp_GetDataHandler ( u16 DataLen, u8 * pData )
{
    ascii * TheBuffer;
    TRACE (( 1, "FTP GET Data Handler ; size %d", DataLen ));

    if ( DataLen && pData )
    {
        // Print datas
        TheBuffer = adl_memGet ( ( u16 ) ( DataLen + 15 ) );
        
        wm_strcpy ( TheBuffer, "\r\nFTP GET : {" );
        wm_memcpy ( TheBuffer + 13, pData, DataLen );
        wm_strcpy ( TheBuffer + DataLen + 13, "}\r\n" );

        adl_fcmSendData ( ftp_V24Handle, TheBuffer, ( u16 ) ( DataLen + 15 ) );

        adl_memRelease ( TheBuffer );
    }
    
    // Always acknowledge all data
    return DataLen;
}

// FTP Control handler
void ftp_CtrlHandler ( s32 Event )
{
    TRACE (( 1, "FTP GET Handler event : %d", Event ));

    // Test for OK or Error
    if ( ( Event == ED_OK_FILE_TRANSFERED )
      || ( Event < 0 ) )
    {
        // Switch back V24 to AT mode
        adl_fcmSwitchV24State ( ftp_V24Handle, ADL_FCM_V24_STATE_AT );

        // Store result code
        ftp_Result = Event;
    }
    else if ( Event == ED_INFO_WAITING_FOR_DATA )
    {
        // Send message to external app
        adl_fcmSendData ( ftp_V24Handle, "\r\nWaiting for data...\r\n", 23 );
    }
}

// FTP command handler
void ftp_cmdFTPHandler ( adl_atCmdPreParser_t * para )
{
    ascii RspStr [ 50 ];
    
    // Switch on type
    switch ( para->Type )
    {
        case ADL_CMD_TYPE_TEST :
            wm_sprintf ( RspStr, "\r\n%s: (0-1),(120),(120)\r\n", FTP_STR_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( para->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( para->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_READ :
            wm_sprintf ( RspStr, "\r\n%s: %d,%d\r\n", FTP_STR_CMD + 2, ftp_Mode, ftp_State );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( para->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( para->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            // Get parameters
            ascii * Name = ADL_GET_PARAM ( para, 1 ),
                  * Path = ADL_GET_PARAM ( para, 2 );
            s8 sReturn;
            
            ftp_Mode = wm_atoi ( ADL_GET_PARAM ( para, 0 ) ) ? IP_FTP_MODE_PUT : IP_FTP_MODE_GET;
            
            // FTP start !!!
            if ( ftp_Mode == IP_FTP_MODE_GET )
            {
                // GET
                sReturn = ip_FTPGet ( Path,
                                      Name,
                                      ftp_CtrlHandler,
                                      ftp_GetDataHandler );
            }
            else
            {
                // PUT
                sReturn = ip_FTPPut ( Path,
                                      Name,
                                      ftp_CtrlHandler,
                                      ftp_PutDataHandler );
            }
            
            // Check result
            if ( !sReturn )
            {
                // FTP started
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( para->Port, ADL_AT_RSP ), ADL_STR_OK );
                ftp_State = 1;
                
                // Switch to data mode
                adl_fcmSwitchV24State ( ftp_V24Handle, ADL_FCM_V24_STATE_DATA );
            }
            else
            {
                // FTP error
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( para->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                ftp_State = 0;
            }
        }
        break;
    }
}

// IP Connection Handler
void ftp_ConnectHandler ( s32 Event )
{
    TRACE (( 1, "IP Connect Handler event : %d", Event ));

    if ( ( Event == ED_OK_GPRS_SESSION_SET )
      || ( Event == ED_OK_PPP ) )
    {
        // We are connected
        
        // Subscribe to FTP command
        adl_atCmdSubscribe ( FTP_STR_CMD, ftp_cmdFTPHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x33 );
        
        // Subscribe to V24 flow
        ftp_V24Handle = adl_fcmSubscribe ( ADL_FCM_FLOW_V24_MASTER, ftp_V24CtrlHandler, ftp_V24DataHandler );
    }
    else if ( Event == ED_OK_ON_HOOK )
    {
        // We are disconnected
        
        // Unsubscribe from FTP command
        adl_atCmdUnSubscribe ( FTP_STR_CMD, ftp_cmdFTPHandler );
        
        // Unsubscribe from V24 flow
        adl_fcmUnsubscribe ( ftp_V24Handle );
        
        // Reset states
        ftp_State = 0;
    }
}



// Call handler
s8 ftp_callHandler ( u8 Event, u32 CallID )
{
    TRACE (( 1, "FTP call handler event : %d", Event ));
    
    // Just used to forward nothing to external
    return ADL_CALL_NO_FORWARD;
}



// GPRS handler
s8 ftp_gprsHandler ( u8 Event, u8 CID )
{
    TRACE (( 1, "FTP gprs handler event : %d", Event ));
    
    // Just used to forward nothing to external
    return ADL_GPRS_NO_FORWARD;
}



/***************************************************************************/
/*  Function   : adl_main                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application initialisation                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          |   |   |   |  Application start mode reason         */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void adl_main ( adl_InitType_e InitType )
{
    TRACE (( 1, "FTP sample application : Main" ));
    
    // Init IP connection, and wait connection OK event
    ip_Subscribe ( ftp_ConnectHandler );

    // Subscribe to Call and GPRS service
    adl_callSubscribe ( ftp_callHandler );
    adl_gprsSubscribe ( ftp_gprsHandler );
}
