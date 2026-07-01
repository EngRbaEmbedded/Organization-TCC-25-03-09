/********************************************************************************************/
/*  dwl_ftp.c   -  Copyright Wavecom S.A. (c) 2003                                          */
/*                                                                                          */
/*                                                                                          */
/* DISCLAIMER OF WARRANTY                                                                   */
/* ======================                                                                   */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by Wavecom S.A. in relation to the Software of the uses to which it may be put by you,   */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. Wavecom S.A. shall furthermore be under no obligation      */
/* to provide support of any nature for the Software and the Documentation.                 */
/*                                                                                          */
/* LIMIT OF LIABILITY                                                                       */
/* ==================                                                                       */
/* In no event shall Wavecom S.A. be liable for any loss or damages whatsoever or howsoever */
/* caused arising directly or indirectly in connection with this licence, the Software,     */
/* its use or otherwise except to the extent that such liability may not be lawfully        */
/* excluded. Notwithstanding the generality of the foregoing, Wavecom S.A. expressly        */
/* excludes liability for indirect, special, incidental or consequential loss or damage     */
/* which may arise in respect of the Software or its use, or in respect of other equipment  */
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.  */
/*                                                                                          */
/********************************************************************************************/

/***************************************************************************/
/*  File       : dwl_ftp.c                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Downloader Library ftp processing file                    */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Download\src\dwl_ftp.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  18.05.05 | DPO    | 1.4.1.1        | *   Resolution for 28648: AT+APPDWL
 *           |        |                |  command fails and do not answer if
 *           |        |                |  the AT+CGATT=1 is not sent first  
 * ----------+--------+----------------+-------------------------------------
 *  12.05.05 | DPO    | 1.4.1.0        | *   Resolution for 28436: Automatic
 *           |        |                |  downloaded application install mod
 *           |        |                | e does not work                    
 * ----------+--------+----------------+-------------------------------------
 *  07.12.04 | DPO    | 1.4            | * Mistake in used FCM flow constant
 * ----------+--------+----------------+-------------------------------------
 *  03.12.04 | DPO    | 1.3            | * Apply TCPIP Add-on interface chan
 *           |        |                | ge                                 
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.2            | * FTP & XModem enhancement         
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.1            | * A&D service support              
 * ----------+--------+----------------+-------------------------------------
 *  04.09.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

/* includes */
#include "adl_global.h"
#include "dwl_int.h"

#ifndef __NO_IP_SUPPORT__

/* IPConnect Library Trace level definition, required for link */
u8 ip_TraceLevel = 19;

/* FTP data request handler */
void dwl_FTPPutDataHandler ( u16 DataLen )
{
    u8 * pData = adl_memGet ( DataLen );
    bool TheEnd;
    s8 sReturn;
    TRACE (( dwl_TraceLevel, "FTP Put data Event %d", DataLen ));
    
    // Read data to upload
    TheEnd = dwl_Read ( &DataLen, pData );
    
    // Put datas
    sReturn = ed_SendData ( pData, DataLen, TheEnd );
    TRACE (( dwl_TraceLevel, "FTP Put %d bytes : %d", DataLen, sReturn ));
    
    // Update dataLength
    dwl_CurrPos += DataLen;
    
    adl_memRelease ( pData );
    
    adl_atSendResponse ( ADL_AT_PORT_TYPE ( dwl_FlowId - ADL_FCM_FLOW_V24_UART1, ADL_AT_INT ), "." );
}

/* FTP data handler */
u16 dwl_FTPGetDataHandler ( u16 DataLen, u8 * pData, u32 id )
{
    TRACE (( dwl_TraceLevel, "FTP Get data Event %d (id : %d)", DataLen, id ));
    
    if ( DataLen && pData )
    {
        // Write Downloaded data
        dwl_Write ( DataLen, pData );
    }
    
    adl_atSendResponse ( ADL_AT_PORT_TYPE ( dwl_FlowId - ADL_FCM_FLOW_V24_UART1, ADL_AT_INT ), "." );
    
    return DataLen;
}

/* Delay Timer Handlers */
void dwl_FTPStopTimerHandler ( u8 ID )
{
    // We can stop engine
    dwl_FTPStop();
}

/* FTP control handler */
void dwl_FTPCtrlHandler ( s32 Event, u32 id )
{
    TRACE (( dwl_TraceLevel, "FTP control Event %d (id : %d)", Event, id ));
    
    // Test for transfer start
    if ( ( Event == ED_INFO_WAITING_FOR_DATA )
      || ( Event == ED_INFO_DATA_BEGIN ) )
    {
        // Start time counter
        dwl_StartTimer();
    }
    
    // Test for OK or Error
    if ( ( Event == ED_OK_FILE_TRANSFERED )
      || ( Event < 0 ) )
    {
        // Set error flag if needed
        if ( Event < 0 )
        {
            bError = TRUE;
            sIpConnectErrorValue = 0;
            sFtpErrorValue = Event;
        }
        
        // Delay for engine stop
        adl_tmrSubscribe ( FALSE, DWL_FTP_START_TIMER, ADL_TMR_TYPE_100MS, dwl_FTPStopTimerHandler );
    }
}

/* Delay Timer Handlers */
void dwl_FTPStartTimerHandler ( u8 ID )
{
    // Reset flags
    bError = FALSE;
    
    // Connected : start FTP down/upload
    if ( dwl_Mode == DWL_MODE_DOWNLOAD )
    {
        // FTP Get
        ip_FTPGet ( dwl_FilePath, dwl_FileName, dwl_FTPCtrlHandler, dwl_FTPGetDataHandler );
        adl_atSendResponse ( ADL_AT_PORT_TYPE ( dwl_FlowId - ADL_FCM_FLOW_V24_UART1, ADL_AT_INT ), "\r\nFTP Get in progress\r\n" );
    }
    else
    {
        // FTP Put
        ip_FTPPut ( dwl_FilePath, dwl_FileName, dwl_FTPCtrlHandler, dwl_FTPPutDataHandler );
        adl_atSendResponse ( ADL_AT_PORT_TYPE ( dwl_FlowId - ADL_FCM_FLOW_V24_UART1, ADL_AT_INT ), "\r\nFTP Put in progress\r\n" );
    }
}

/* IP Connect handler */
void dwl_IPConnectHandler ( s32 Event )
{
    TRACE (( dwl_TraceLevel, "IP Connect Event %d", Event ));

    // Switch on event
    switch ( Event )
    {
        case ED_OK_PPP :
        case ED_OK_GPRS_SESSION_SET :
            // Connected
            // If connected from Download library, start FTP timer
            if ( dwl_bConnectFlag )
            {
                // Start delay Timer for FTP Get/Put
                adl_tmrSubscribe ( FALSE, DWL_FTP_START_TIMER, ADL_TMR_TYPE_100MS, dwl_FTPStartTimerHandler );
            }
        break;
        
        case ED_OK_ON_HOOK :
            // Disconnected
            // Check for Install Mode
            if ( ( dwl_Mode == DWL_MODE_DOWNLOAD )
              && ( dwl_Type == DWL_TYPE_APPLI )
              && !bError
              && dwl_InstallMode )
            {
                /* Application download success, and install is required */
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( dwl_FlowId - ADL_FCM_FLOW_V24_UART1, ADL_AT_INT ), "\r\nInstalling application...\r\n" );
                adl_tmrSubscribe ( FALSE, 5, ADL_TMR_TYPE_100MS, dwl_AppDwlEndTimer );
            }
        break;
    }

    // Check for error
    if ( Event < 0 )
    {
        if ( !bError )
        {
            // Connection error
            bError = TRUE;
            sIpConnectErrorValue = Event;
            sFtpErrorValue = 0;
        }
    }
    
    // Reset Connect flag
    dwl_bConnectFlag = FALSE;
}

// FTP stop function
void dwl_FTPStop ( void )
{
    TRACE (( dwl_TraceLevel, "Stop FTP engine" ));
    
    // Stop Time Counter
    dwl_TimeUsed = dwl_StopTimer();
    
    // Test for Application mode
    if ( ( dwl_Mode == DWL_MODE_DOWNLOAD )
          && ( dwl_Type == DWL_TYPE_APPLI )
          && !bError
          && dwl_InstallMode )
    {
        // Diconnect
        ip_Connect ( IP_BEARER_DEFAULT, IP_MODE_DISCONNECT );
    }
    else
    {
        // Test for application mode
        if ( dwl_Type == DWL_TYPE_APPLI )
        {
            /* Close Storage */
            dwl_StorageClose ( FALSE );
        }
        
        // Callback
        dwl_callTheCallback();
    }
}

// FTP start function
bool dwl_FTPStart ( void )
{
    s8 IpResult = ip_Connect ( IP_BEARER_DEFAULT, IP_MODE_GET_STATE );
    if ( IpResult == IP_MODE_DISCONNECT )
    {
        // Launch connection
        IpResult = ip_Connect ( IP_BEARER_DEFAULT, IP_MODE_CONNECT );
        
        // Check for connection result
        if ( IpResult != OK )
        {
            // Unable to connect...
            TRACE (( dwl_TraceLevel, "IP Connection start error..." ));
            return FALSE;
        }
        
        // Set flag
        dwl_bConnectFlag = TRUE;
    }
    else if ( ( IpResult != IP_MODE_CONNECT ) && ( IpResult != IP_MODE_CONNECTING ) )
    {
        TRACE (( dwl_TraceLevel, "IP Connect error" ));
        return FALSE;
    }
    // Start timer for FTP down/upload
    else if ( IpResult == IP_MODE_CONNECT )
    {
        adl_tmrSubscribe ( FALSE, DWL_FTP_START_TIMER, ADL_TMR_TYPE_100MS, dwl_FTPStartTimerHandler );
    }
    
    return TRUE;
}


#else

// FTP start returns FALSE
bool dwl_FTPStart ( void ) { return FALSE );

#endif // __NO_IP_SUPPORT__
