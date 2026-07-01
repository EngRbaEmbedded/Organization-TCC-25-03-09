/********************************************************************************************/
/*  dwl_engine.c   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/*  File       : dwl_engine.c                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Downloader Library main processing file                   */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Download\src\dwl_engine.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  12.05.05 | DPO    | 1.8.1.0        | *   Resolution for 28436: Automatic
 *           |        |                |  downloaded application install mod
 *           |        |                | e does not work                    
 * ----------+--------+----------------+-------------------------------------
 *  07.12.04 | DPO    | 1.8            | * Setup flow ID before starting the
 *           |        |                |  FTP process                       
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.7            | * FTP & XModem enhancement         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.6            | * New Flash API                    
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.5            | * A&D service support              
 * ----------+--------+----------------+-------------------------------------
 *  30.10.03 | dpo    | 1.4            | * Constant renamed                 
 * ----------+--------+----------------+-------------------------------------
 *  04.09.03 | dpo    | 1.3            | * FTP support                      
 * ----------+--------+----------------+-------------------------------------
 *  11.02.03 | dpo    | 1.2            | * Remove warnings in remote mode   
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.1            | * Use external variable for trace l
 *           |        |                | evel and object ID                 
 * ----------+--------+----------------+-------------------------------------
 *  17.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

/* includes */
#include "adl_global.h"

// Define Downloader internal vars
#define __DWL_DEF_VARS__
#include "dwl_int.h"
#undef __DWL_DEF_VARS__

// File local vars
adl_tmr_t * dwl_CountTimer;

// Download Library Flash Handle
static const ascii * dwlint_FlashHandle = "WM Dwl Lib";

/* Check if an application is download */
bool dwl_IsAnAppliDownloaded ( u32 CellID )
{
    bool bReturn = FALSE;
    wm_lst_t CellList;
    
    // Get cell list
    adl_adGetCellList ( &CellList );
    
    // Search cell in list
    if ( wm_lstFindItem ( CellList, &CellID ) != ERROR )
    {
        // Cell found
        bReturn = TRUE;
    }
    
    // Delete list
    wm_lstDestroy ( CellList );
        
    return bReturn;
}

/* Get CRC function */
u16 dwl_GetCRC ( u8 * ptr, u16 pcount )
{
    u16 crc = 0;
    u8  i;
    s32 count = pcount;

    while ( --count >= 0 )
    {
        crc = crc ^ ( u32 ) *ptr++ << 8;
        i = 8;
        do
        {
            if ( crc & 0x8000 )
                crc = crc << 1 ^ 0x1021;
            else
                crc = crc << 1;
        }
        while ( --i );
    }
    return crc;
}

/* Idle timer proc */
void dwl_IdleTimer ( u8 Id )
{
    if ( dwl_Mode == DWL_MODE_DOWNLOAD )
    {
        dwl_DownProc ( 0, NULL );
    }
    else
    {
        dwl_UpProc ( 0, NULL );
    }
}

/* Start Downloader or Uploader */
void dwl_StartEngine ( void )
{
    TRACE (( dwl_TraceLevel, "Start Down/Uploader engine" ));
    
    adl_fcmSendData ( dwl_FCMHandle, ( u8 * ) "\r\n", 2 );
        
    /* Check for auth. mode */
    if ( dwl_AuthMode )
    {
        /* Request password */
        dwl_AuthPswdTries = 0;
        adl_fcmSendData ( dwl_FCMHandle, ( u8 * ) "password : ", 11 );
    }
    else
    {
        /* Set timer */
        tmr_DWLIdle = adl_tmrSubscribe ( TRUE, 10, ADL_TMR_TYPE_100MS, dwl_IdleTimer );
        
        /* Password not required */
        if ( dwl_Mode == DWL_MODE_DOWNLOAD )
        {
            /* Download : idle, just send NACK ; Call DWL proc */
            dwl_DownProc ( 0, NULL );
        }
        else
        {
            /* Upload, idle, just wait for NACK or C */
            dwl_UpProc ( 0, NULL );
        }
    }
}

/* Stop Downloader or Uploader */
void dwl_StopEngine ( void )
{
    TRACE (( dwl_TraceLevel, "Stop Down/Uploader engine" ));
    
    if ( dwl_Type == DWL_TYPE_APPLI )
    {
        /* Unsubscribe from A&D service */
        dwl_StorageClose ( FALSE );
    }   
    
    // Stop Time Counter
    dwl_TimeUsed = dwl_StopTimer();
    
    /* Unsubscribe from FCM flow, or disconnect from IP */
    dwl_Close();
}

/* FCM Control Handler */
bool dwl_FCMCtrlHandler ( u8 Event )
{
    /* Set the Data State flag */
    if ( Event == ADL_FCM_EVENT_V24_DATA_MODE )
    {
        bIsDataState = TRUE;
    }
    else if ( Event == ADL_FCM_EVENT_V24_AT_MODE )
    {
        bIsDataState = FALSE;
    }
    
    TRACE (( dwl_TraceLevel, "FCM Control Event Handler : %d", Event ));
    
    switch ( Event )
    {
        case ADL_FCM_EVENT_FLOW_OPENNED :
            TRACE (( dwl_TraceLevel, "Flow Openned" ));

            if ( dwl_FlowId != ADL_FCM_FLOW_GSM_DATA )
            {
                /* Start Down/Upload */
                dwl_SwitchOn();
            }
            else
            {
                // GSM data download : answer call
                adl_callAnswer();
            }
        break;
        
        case ADL_FCM_EVENT_V24_DATA_MODE :
            TRACE (( dwl_TraceLevel, "Switched to data mode" ));
            
            /* Start Up/Downloader */
            dwl_StartEngine();
        break;
        
        case ADL_FCM_EVENT_V24_AT_MODE_EXT :
            /* Switched to AT mode from external */
            /* Just return FALSE */
            return FALSE;
        break;
        
        case ADL_FCM_EVENT_V24_AT_MODE :
            TRACE (( dwl_TraceLevel, "Switched to at mode" ));
            
            /* Stop Down/Uploader */
            dwl_StopEngine();
        break;
        
        case ADL_FCM_EVENT_FLOW_CLOSED :
        {
            TRACE (( dwl_TraceLevel, "FCM Flow Closed" ));
            dwl_callTheCallback();
        }
        break;
        
        case ADL_FCM_EVENT_RESUME :
            TRACE (( dwl_TraceLevel, "FCM resume" ));
            bWaitForResume = FALSE;
            if ( bReceivedAckOrNack )
            {
                /* Receiver has sent response, continue block sending */
                dwl_BlockBuild ( dwl_CurrPos );
                bReceivedAckOrNack = FALSE;
            }
        break;
        
        case ADL_FCM_EVENT_MEM_RELEASE :
            /* Check for End */
            if ( bEnd )
            {
                if ( ( dwl_Mode == DWL_MODE_DOWNLOAD )
                  && ( dwl_Type == DWL_TYPE_APPLI )
                  && !bError
                  && dwl_InstallMode )
                {
                    /* Application download success, and install is required */
                    adl_fcmSendData ( dwl_FCMHandle, "\r\nInstalling application...\r\n", 29 );
                    adl_tmrSubscribe ( FALSE, 5, ADL_TMR_TYPE_100MS, dwl_AppDwlEndTimer );
                    bEnd = FALSE;
                }
                else
                {
                    dwl_SwitchOff();
                }
            }
        break;
    }
    
    return TRUE;
}

/* Check password function */
void dwl_CheckPassword ( u16 Length, u8 * pData )
{
    static ascii * EnteredPassword = NULL;
    u16 i;
    
    /* Allocate password buffer if NULL */
    if ( !EnteredPassword )
    {
        EnteredPassword = adl_memGet ( ( u16 )  ( wm_strlen ( dwl_Password ) + 1 ) );
        EnteredPassword[ 0 ] = 0;
    }
    
    /* Check entered characters */
    for ( i = 0 ; i < Length ; i++ )
    {
        if ( pData[ i ] == '\r' )
        {
            /* Carriage return -> password entered */
            /* Check download password */
            if ( !wm_stricmp ( EnteredPassword, dwl_Password ) )
            {
                /* Password OK */
                dwl_AuthMode = 0;
                adl_memRelease ( EnteredPassword );
                
                /* Start up/download */
                dwl_StartEngine();
                
                return;
            }
            else
            {
                /* Wrong password */
                adl_fcmSendData ( dwl_FCMHandle, "\r\nWrong password...\r\n", 21 );
                dwl_AuthPswdTries++;
                
                if ( dwl_AuthPswdTries < DWL_PASSWORD_MAX_TRIES )
                {
                    /* Some tries left */
                    EnteredPassword[ 0 ] = 0;
                    adl_fcmSendData ( dwl_FCMHandle, ( u8 * ) "password : ", 11 );
                    return;
                }
                else
                {
                    /* Error : no more tries */
                    bError = bEnd = TRUE;
                    adl_memRelease ( EnteredPassword );
                    return;
                }
            }
        }
        
        /* Standard characters */
        if ( wm_strlen ( EnteredPassword ) < wm_strlen ( dwl_Password ) )
        {
            wm_sprintf ( EnteredPassword, "%s%c", EnteredPassword, pData[ i ] );
        }
    }
}

/* FCM Data Handler */
bool dwl_FCMDataHandler ( u16 Length, u8 * pData )
{
    TRACE (( dwl_TraceLevel, "FCM Data Event Handler : %d", Length ));
    
    /* Check for auth. mode */
    if ( dwl_AuthMode )
    {
        /* check password */
        dwl_CheckPassword ( Length, pData );
        return TRUE;
    }
    
    /* Test Idle timer */
    if ( tmr_DWLIdle )
    {
        /* First block received : stop timer */
        adl_tmrUnSubscribe ( tmr_DWLIdle, dwl_IdleTimer, ADL_TMR_TYPE_100MS );
        tmr_DWLIdle = ( adl_tmr_t * ) NULL;
    }
    
    if ( dwl_Mode == DWL_MODE_DOWNLOAD )
    {
        /* Download */
        dwl_DownProc ( Length, pData );
    }
    else if ( dwl_Mode == DWL_MODE_UPLOAD )
    {
        /* Upload */
        dwl_UpProc ( Length, pData );
    }
    
    /* Check for End */
    if ( bEnd && bError )
    {
        dwl_SwitchOff();
    }
    
    /* Release Credit */
    return TRUE;
}

/* Downloader Init Proc */
bool dwl_Init ( u8 FlowID )
{
    u16 flhLength;
    
    /* Check if Download library subscribed */
    if ( !dwl_Callback )
    {
        TRACE (( dwl_TraceLevel, "Download library not subscribed" ));
        return FALSE;
    }
    
    /* Check if downloader already initialized and not closed */
    if ( dwl_FCMHandle != ERROR )
    {
        TRACE (( dwl_TraceLevel, "Downloader already initialized" ));
        return FALSE;
    }
    
    /* Check params */
    if ( ( FlowID >= ADL_FCM_FLOW_LAST )
      || ( FlowID == ADL_FCM_FLOW_GPRS ) )
    {
        return FALSE;
    }
    
    /* Set Flow ID */
    dwl_FlowId = FlowID;
    
    /* Check protocol */
    if ( dwl_Protocol == DWL_PROTOCOL_FTP )
    {
        /* FTP, try to connect */
        return dwl_FTPStart();
    }
    else
    {
        /* XMODEM : FCM services subscription */
        dwl_FCMHandle = adl_fcmSubscribe ( FlowID, dwl_FCMCtrlHandler, dwl_FCMDataHandler );
        TRACE (( dwl_TraceLevel, "Downloader FCM subs : %d", dwl_FCMHandle ));
        
        /* Check FCM open  error */
        if ( dwl_FCMHandle < 0 )
        {
            return FALSE;
        }
    }
        
    /* Init Password */
    if ( ( flhLength = adl_flhExist ( dwlint_FlashHandle, dwl_ObjectID ) ) > 0 )
    {
        /* Read Password from flash */
        adl_flhRead ( dwlint_FlashHandle, dwl_ObjectID, flhLength, dwl_Password );
        dwl_Password [ flhLength ] = 0;
    }
    else
    {
        /* Use default password */
        wm_strcpy ( dwl_Password, DWL_PASSWORD_DEFAULT );
    }
    
    return TRUE;
}

/* Downloader Close Proc */
void dwl_Close ( void )
{
    /* Test protocol */
    if ( dwl_Protocol != DWL_PROTOCOL_FTP )
    {
        /* FCM service unsubscription */
        adl_fcmUnsubscribe ( dwl_FCMHandle );
        TRACE (( dwl_TraceLevel, "FCM unsubscription" ));
        dwl_FCMHandle = ERROR;
    }
}

/* Start down/up load proc */
void dwl_SwitchOn ( void )
{
    /* Reset End Block Flag */
    bEnd = bError = bWaitForResume = bIsCRCMode = bReceivedAckOrNack = FALSE;
    
    if ( ( dwl_FlowId >= ADL_FCM_FLOW_V24_UART1 ) && !bIsDataState )
    {
        /* Switch to DATA mode */
        adl_fcmSwitchV24State ( dwl_FCMHandle, ADL_FCM_V24_STATE_DATA );
        bResetDataState = TRUE;
    }
    else
    {
        /* Start download */
        dwl_StartEngine();
        bResetDataState = FALSE;
    }
}

/* Stop down/up load proc */
void dwl_SwitchOff ( void )
{
    if ( ( dwl_FlowId >= ADL_FCM_FLOW_V24_UART1 ) && bResetDataState )
    {
        /* Switch back to AT mode */
        adl_fcmSwitchV24State ( dwl_FCMHandle, ADL_FCM_V24_STATE_AT );
    }
    else
    {
        /* Stop Down/Uploader */
        dwl_StopEngine();
    }
}

/* Change download password, return FALSE on error */
bool dwl_ChangePassword ( ascii * OldPassword, ascii * NewPassword )
{
    u16 flhLength;
    ascii curPassword[ DWL_PASSWORD_SIZE ];
    
    /* Check Handle */
    if ( dwl_FCMHandle != ERROR )
    {
        TRACE (( dwl_TraceLevel, "Password change allowed only out of download session" ));
        return FALSE;
    }
    
    /* Get current password */
    if ( ( flhLength = adl_flhExist ( dwlint_FlashHandle, dwl_ObjectID ) ) > 0 )
    {
        /* Read Password from flash */
        adl_flhRead ( dwlint_FlashHandle, dwl_ObjectID, flhLength, curPassword );
        curPassword [ flhLength ] = 0;
    }
    else
    {
        /* Use default password */
        wm_strcpy ( curPassword, DWL_PASSWORD_DEFAULT );
    }
    
    TRACE (( dwl_TraceLevel, "old password" ));
    TRACE (( dwl_TraceLevel, curPassword ));
    TRACE (( dwl_TraceLevel, "given password" ));
    TRACE (( dwl_TraceLevel, OldPassword ));
    TRACE (( dwl_TraceLevel, "new password" ));
    TRACE (( dwl_TraceLevel, NewPassword ));
    
    /* Check password */
    if ( wm_strcmp ( OldPassword, curPassword )
      || wm_strlen ( NewPassword ) >= DWL_PASSWORD_SIZE )
    {
        /* Password error */
        TRACE (( dwl_TraceLevel, "Password error" ));
        return FALSE;
    }
    
    /* Change password */
    adl_flhWrite ( dwlint_FlashHandle, dwl_ObjectID, ( u16 ) wm_strlen ( NewPassword ), NewPassword );
    
    return TRUE;
}

/* Call Handle */
static s8 dwl_CallHandler ( u16 Event, u32 CallID )
{
    TRACE (( dwl_TraceLevel, "DWL call handler : %d %d %d %d", Event, CallID, dwl_Mode, dwl_FlowId ));
    
    // Test if a GSM data download is running
    if ( ( dwl_Mode == DWL_MODE_DOWNLOAD )
      && ( dwl_FlowId == ADL_FCM_FLOW_GSM_DATA )
      && CallID )
    {
        // Test Event
        switch ( Event )
        {
            case ADL_CALL_EVENT_ANSWER_OK :
                // Switch On !
                TRACE (( dwl_TraceLevel, "Switch on from Call Handler" ));
                dwl_SwitchOn();
            break;
            
            case ADL_CALL_EVENT_RELEASE_ID :
                /* Test Idle timer */
                if ( tmr_DWLIdle )
                {
                    /* Call failed : stop timer */
                    adl_tmrUnSubscribe ( tmr_DWLIdle, dwl_IdleTimer, ADL_TMR_TYPE_100MS );
                    tmr_DWLIdle = ( adl_tmr_t * ) NULL;
                }
                
                // Switch Off !
                TRACE (( dwl_TraceLevel, "Call failed : abord Download" ));
                bError = bEnd = TRUE;
                dwl_SwitchOff();
            break;
        }
    }
    
    return ADL_CALL_FORWARD;
}

/* Subscribe to Download Library */
s16 dwl_Subscribe ( dwl_Callback_f dwlCallback, bool UseIPLibrary )
{
    s16 sReturn = OK;
    
    if ( dwlCallback )
    {
        /* Subscribe to IP Connect library */
#ifndef __NO_IP_SUPPORT__
        if ( UseIPLibrary )
        {
            // Subscribe to IP library
            sReturn = ip_Subscribe ( dwl_IPConnectHandler );
        }
        else
        {
            sReturn = ERROR;
        }
#else
        sReturn = ERROR;
#endif
        
        if ( sReturn != OK )
        {
            // Just inform
            TRACE (( dwl_TraceLevel, "IP library not used" ));
            adl_atSendResponse ( ADL_AT_UNS, "\r\nWarning : IP library not used...\r\n" );
        }
        
        /* Set dwl handler */
        dwl_Callback = dwlCallback;
        
        // Subscribe to Call Handler
        adl_callSubscribe ( dwl_CallHandler );
    }
    
    // Subscribe to Download Library Flash Handle
    adl_flhSubscribe ( dwlint_FlashHandle, 1 );
    
    return sReturn;
}

/* Unsubscribe from Download Library */
void dwl_Unsubscribe ( void )
{
    /* Reset dwl handler */
    dwl_Callback = ( dwl_Callback_f ) NULL;
        
    /* Unsubscribe to IP Connect library */
#ifndef __NO_IP_SUPPORT__
    ip_Unsubscribe();
#endif

    // Unsubscribe from Call Handler
    adl_callUnsubscribe ( dwl_CallHandler );
}

/* Count Timer Handler */
void dwl_CountTimerHandler ( u8 Id )
{
    // TimeCounter incremented
    TRACE (( dwl_TraceLevel, "Timer handler" ));
    dwl_StartTimer();
}

/* Start transfer timer */
void dwl_StartTimer ( void )
{
    // Start time counter
    dwl_TimeCounter++;
    dwl_CountTimer = adl_tmrSubscribe ( FALSE, 600, ADL_TMR_TYPE_100MS, dwl_CountTimerHandler );
    
    TRACE (( dwl_TraceLevel, "Start time counter (%d)", dwl_TimeCounter ));
}

/* Stop transfer timer */
u32 dwl_StopTimer ( void )
{
    // Stop time counter
    s32 RemainTime = adl_tmrUnSubscribe ( dwl_CountTimer, dwl_CountTimerHandler, ADL_TMR_TYPE_100MS );
    u32 TimReturn = ( RemainTime >= 0 ) ? ( ( ( 600 - RemainTime ) / 10 ) + ( ( dwl_TimeCounter - 1 ) * 60 ) ) : 0;
    
    TRACE (( dwl_TraceLevel, "timer unsubscribe %d ; TC %d", RemainTime, dwl_TimeCounter ));
    
    // Reset Counter
    dwl_TimeCounter = 0;
    
    TRACE (( dwl_TraceLevel, "Stop time counter : %d", TimReturn ));
    
    return TimReturn;
}
/* Download/Upload abord */
s8 dwl_Abord ( u8 FlowID )
{
    s8 sReturn = OK;
    
    TRACE (( dwl_TraceLevel, "Down/Upload abord" ));
    
    // Check if a Down/Upload is currently running on requested flow
    if ( ( dwl_FCMHandle != ERROR )
      && ( dwl_FlowId == FlowID ) )
    {
        // End of transfert
        bError = bEnd = TRUE;
        dwl_SwitchOff();
    }
    else
    {
        // No current transfert
        sReturn = ERROR;
    }
    
    return sReturn;
}

// Callback launcher
void dwl_callTheCallback ( void )
{
    if ( bError )
    {
        s32 sError = 0;
        u32 ErrorType = DWL_ERR_TYPE_XMODEM;
        
        // Check for FTP or IP error
        if ( dwl_Protocol == DWL_PROTOCOL_FTP )
        {
            if ( sIpConnectErrorValue )
            {
                // IP error
                sError = sIpConnectErrorValue;
                ErrorType = DWL_ERR_TYPE_IP;
            }
            else
            {
                // FTP error
                sError = sFtpErrorValue;
                ErrorType = DWL_ERR_TYPE_FTP;
            }
        }
        
        /* Callback : download error */
        dwl_Callback ( DWL_ERROR, sError, dwl_FlowId, dwl_Type, dwl_Mode, ErrorType );
    }
    else
    {
        /* Down/Upload success */
        
        /* Callback : ok */
        dwl_Callback ( DWL_OK, dwl_CurrPos, dwl_FlowId, dwl_Type, dwl_Mode, dwl_TimeUsed );
    }
}
