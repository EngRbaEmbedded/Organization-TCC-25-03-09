/********************************************************************************************/
/*  ipconnect.c   -  Copyright Wavecom S.A. (c) 2003                                        */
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
/*  File       : ipconnect.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : IP connectivity settings functions                        */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\IPConnect\src\ipconnect.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.12.04 | DPO    | 1.2            | * Apply TCPIP Add-on interface chan
 *           |        |                | ge                                 
 * ----------+--------+----------------+-------------------------------------
 *  04.05.04 | DPO    | 1.1            | * New GET_STATE mode               
 * ----------+--------+----------------+-------------------------------------
 *  29.08.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* includes */
/* -------- */

#include "adl_global.h"
#define __IP_DEF_VARS__
#include "ipint.h"



/***************************************************************************/
/*  Function   : ipint_ConnectHandler                                      */
/*-------------------------------------------------------------------------*/
/*  Object     : IP connection handler                                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             | x |   |   | IP connection event                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  id                | x |   |   | Service id                             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void ipint_ConnectHandler ( s32 Event, u32 id )
{
    TRACE (( ip_TraceLevel, "IP connect event : %d (id : %d)", Event, id ));
    
    // Update connection state
    switch ( Event )
    {
        case ED_OK_GPRS_SESSION_SET :
        case ED_OK_PPP :
            if ( ipint_connectState == IP_MODE_CONNECTING )
            {
                // Now we are connected
                ipint_connectState = IP_MODE_CONNECT;
                
                // Test for response flag
                if ( ipint_ConnectCmdFlag )
                {
                    adl_atSendStdResponse ( ADL_AT_RSP, ADL_STR_OK );
                }
            }
        break;
        
        case ED_OK_ON_HOOK :
            if ( ipint_connectState == IP_MODE_DISCONNECTING )
            {
                // Now we are disconnected
                ipint_connectState = IP_MODE_DISCONNECT;
                
                // Test for response flag
                if ( ipint_ConnectCmdFlag )
                {
                    adl_atSendStdResponse ( ADL_AT_RSP, ADL_STR_OK );
                }
            }
        break;
    }
    
    // Check for error
    if ( Event < OK )
    {
        // Connection error
        ipint_connectState = IP_MODE_DISCONNECT;
    }
    
    // Reset command flag
    ipint_ConnectCmdFlag = FALSE;
    
    // Notify subscribed handler
    if ( ipint_CHandler )
    {
        ipint_CHandler ( Event, id );
    }
}



/***************************************************************************/
/*  Function   : ip_Subscribe                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to the IP interface library                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CHandler          | x |   |   | IP connection handler                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_Subscribe ( ip_ConnectHdlr_f CHandler )
{
    s8  sReturn = ERROR;
    s8  TmpReturn;
    
    /* Check Handler */
    if ( !CHandler )
    {
        TRACE (( ip_TraceLevel, "Handler error" ));
    }
    else
    {
        /* Init EDlib */
        sReturn = ed_Init();
        
        /* Init Handler */
        ipint_CHandler = CHandler;
        
        /* Get GPRS parameters */
        TmpReturn = ed_GprsGetConfig ( &ipint_gprsParams );
        TRACE (( ip_TraceLevel, "Get GPRS conf : %d", TmpReturn ));
        
        /* Get GSM parameters */
        TmpReturn = ed_DialupGetConfig ( &ipint_gsmParams );
        TRACE (( ip_TraceLevel, "Get GSM conf : %d", TmpReturn ));
        
        /* Get FTP server parameters */
        TmpReturn = ed_FTPGetConfig ( &ipint_ftpParams );
        TRACE (( ip_TraceLevel, "Get FTP conf : %d", TmpReturn ));
        
        /* Subscribe to AT config commands */
        adl_atCmdSubscribe ( IP_STR_CMD_GPRS, ipint_CmdGPRSHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x41 );
        adl_atCmdSubscribe ( IP_STR_CMD_GSM, ipint_CmdGSMHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x81 );
        adl_atCmdSubscribe ( IP_STR_CMD_CONNECT, ipint_CmdCONNECTHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x21 );
        adl_atCmdSubscribe ( IP_STR_CMD_FTP, ipint_CmdFTPHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x51 );
        
        /* Set connect state */
        ipint_connectState = IP_MODE_DISCONNECT;
    }
    
    TRACE (( ip_TraceLevel, "IP init : %d", sReturn ));
    
    return sReturn;
}



/***************************************************************************/
/*  Function   : ip_Unsubscribe                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from the IP interface library                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ip_Unsubscribe ( void )
{
    /* UnSubscribe from AT config commands */
    adl_atCmdUnSubscribe ( IP_STR_CMD_GPRS, ipint_CmdGPRSHandler );
    adl_atCmdUnSubscribe ( IP_STR_CMD_GSM, ipint_CmdGSMHandler );
    adl_atCmdUnSubscribe ( IP_STR_CMD_CONNECT, ipint_CmdCONNECTHandler );
    adl_atCmdUnSubscribe ( IP_STR_CMD_FTP, ipint_CmdFTPHandler );
    
    /* Reset handler */
    ipint_CHandler = NULL;
    
    TRACE (( ip_TraceLevel, "IP unsubscribed" ));
}



/***************************************************************************/
/*  Function   : ip_Connect                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Connect/Disconnect to/from the Internet                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Bearer            | x |   |   | Used bearer for connection             */
/*--------------------+---+---+---+----------------------------------------*/
/*  Mode              | x |   |   | Connect or Disconnect                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_Connect ( u8 Bearer, u8 Mode )
{
    s8 TmpReturn;
    s8 sReturn = OK;
    
    // Check Bearer
    if ( Bearer != IP_BEARER_DEFAULT )
    {
        // Update bearer
        ipint_gprsParams.Mode = Bearer ? IP_BEARER_GPRS : IP_BEARER_GSM;
        
        // Set GPRS parameters
        TmpReturn = ed_GprsSetConfig ( &ipint_gprsParams );
        TRACE (( ip_TraceLevel, "Set GPRS conf : %d", TmpReturn ));
    }
    
    // Check connect mode
    if ( Mode == IP_MODE_GET_STATE )
    {
        // Just get ip state
        sReturn = ipint_connectState;
    }
    // Other modes
    else if ( Mode != IP_MODE_SET_BEARER )
    {
        // Update mode
        Mode = Mode ? IP_MODE_CONNECT : IP_MODE_DISCONNECT;
        
        // Check for state
        if ( ( Mode != ipint_connectState ) && ( ipint_connectState <= IP_MODE_CONNECT ) )
        {
            // State change
            if ( Mode )
            {
                // Try to connect
                sReturn = ed_DialupConnectionStart ( ipint_ConnectHandler );
            }
            else
            {
                // Try to disconnect
                sReturn = ed_DialupConnectionStop ( ipint_ConnectHandler );
            }
            
            TRACE (( ip_TraceLevel, "ConnectionStxx result : %d", sReturn ));
            
            // Update state
            if ( sReturn >= 0 )
            {
                if ( Mode )
                {
                    ipint_connectState = IP_MODE_CONNECTING;
                }
                else
                {
                    ipint_connectState = IP_MODE_DISCONNECTING;
                }
            }
        }
    }
    
    return sReturn;
}



/***************************************************************************/
/*  Function   : ip_FTPGet                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : FTP Get process                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  FilePath          | x |   |   | FilePath on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  FileName          | x |   |   | FileName on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  CtrlHdlr          | x |   |   | FTP connection handler                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  DataHdlr          | x |   |   | FTP data handler                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_FTPGet ( ascii * FilePath, ascii * FileName, ip_ConnectHdlr_f CtrlHdlr, ip_DataHdlr_f DataHdlr )
{
    s8 sReturn = ERROR;
    s8 TmpReturn = OK;
    
    // FTP files parameters
    ed_FTPGetFileParams_t ftpGetFile;
    
    // Check parameters
    if ( ( FilePath == NULL )
      || ( FileName == NULL )
      || ( CtrlHdlr == NULL )
      || ( DataHdlr == NULL ) )
    {
        TRACE (( ip_TraceLevel, "FTP Parameter error" ));
    }
    else
    {
        TRACE (( ip_TraceLevel, "FTP GET file parameters :" ));
        TRACE (( ip_TraceLevel, FileName ));
        TRACE (( ip_TraceLevel, FilePath ));
        
        // Update file params if needed
            
        // Get parameters
        ed_FTPGetFileGetConfig ( &ftpGetFile );
        
        // Compare
        if ( wm_strcmp ( FilePath, ftpGetFile.FtpGetPath )
          || wm_strcmp ( FileName, ftpGetFile.FtpGetFilename ) )
        {
            // Update parameters
            wm_strcpy ( ftpGetFile.FtpGetPath, FilePath );
            wm_strcpy ( ftpGetFile.FtpGetFilename, FileName );
            
            TmpReturn = ed_FTPGetFileSetConfig ( &ftpGetFile );
            TRACE (( ip_TraceLevel, "Set FTP get conf : %d", TmpReturn ));
        }
        
        // If param are OK, let's GO
        sReturn = TmpReturn;
        if ( !sReturn )
        {
            // Launch FTP get
            sReturn = ed_FTPGet ( CtrlHdlr, ( ed_DataHandler_f ) DataHdlr );
            TRACE (( ip_TraceLevel, "FTP get : %d", sReturn ));
        }
    }
    
    return sReturn;
}



/***************************************************************************/
/*  Function   : ip_FTPPut                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : FTP Put process                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  FilePath          | x |   |   | FilePath on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  FileName          | x |   |   | FileName on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  CtrlHdlr          | x |   |   | FTP connection handler                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  DataHdlr          | x |   |   | FTP data request handler               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_FTPPut ( ascii * FilePath, ascii * FileName, ip_ConnectHdlr_f CtrlHdlr, ip_DataReqHdlr_f DataHdlr )
{
    s8 sReturn = ERROR;
    s8 TmpReturn = OK;
    
    // FTP files parameters
    ed_FTPPutFileParams_t ftpPutFile;
    
    // Check parameters
    if ( ( FilePath == NULL )
      || ( FileName == NULL )
      || ( CtrlHdlr == NULL )
      || ( DataHdlr == NULL ) )
    {
        TRACE (( ip_TraceLevel, "FTP Parameter error" ));
    }
    else
    {
        TRACE (( ip_TraceLevel, "FTP GET file parameters :" ));
        TRACE (( ip_TraceLevel, FileName ));
        TRACE (( ip_TraceLevel, FilePath ));
        
        // Update file params if needed
            
        // Get parameters
        ed_FTPPutFileGetConfig ( &ftpPutFile );
        
        // Compare
        if ( wm_strcmp ( FilePath, ftpPutFile.FtpPutPath )
          || wm_strcmp ( FileName, ftpPutFile.FtpPutFilename ) )
        {
            // Update parameters
            wm_strcpy ( ftpPutFile.FtpPutPath, FilePath );
            wm_strcpy ( ftpPutFile.FtpPutFilename, FileName );
            
            TmpReturn = ed_FTPPutFileSetConfig ( &ftpPutFile );
            TRACE (( ip_TraceLevel, "Set FTP put conf : %d", TmpReturn ));
        }
        
        // If param are OK, let's GO
        sReturn = TmpReturn;
        if ( !sReturn )
        {
            // Launch FTP put
            sReturn = ed_FTPPut ( CtrlHdlr, ( ed_DataRequest_f ) DataHdlr );
            TRACE (( ip_TraceLevel, "FTP put : %d", sReturn ));
        }
    }
    
    return sReturn;
}


/***************************************************************************/
/*  Function   : ip_FTPSet                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : FTP Parameters Set process                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpPort           | x |   |   | FTP server port                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpType           | x |   |   | FTP server type                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpServ           | x |   |   | FTP server URL / IP                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpUn             | x |   |   | FTP server User Name                   */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpPw             | x |   |   | FTP server Password                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_FTPSet ( ascii * FtpPort, ascii * FtpType, ascii * FtpServ, ascii * FtpUn, ascii * FtpPw )
{
    s8 sReturn = OK;
    s8 TmpReturn;
    
    ed_FTPSetupParams_t LocalFTPParam;
    
    // Copy settings
    wm_memcpy ( ( ascii * ) &LocalFTPParam, ( ascii * ) &ipint_ftpParams, sizeof ( ed_FTPSetupParams_t ) );
    
    // Get FtpPort if set
    if ( FtpPort && FtpPort[0] )
    {
        TRACE (( ip_TraceLevel, FtpPort ));
        LocalFTPParam.FtpPort = wm_atoi ( FtpPort );
    }
    
    // Get FtpType if set
    if ( FtpType && FtpType[0] )
    {
        TRACE (( ip_TraceLevel, FtpType ));
        LocalFTPParam.FtpType = FtpType [ 0 ];
    }
    
    // Get FtpServ if set
    if ( FtpServ && FtpServ[0] )
    {
        TRACE (( ip_TraceLevel, FtpServ ));
        wm_strcpy ( LocalFTPParam.FtpServ, FtpServ );
    }
    
    // Get FtpUn if set
    if ( FtpUn && FtpUn[0] )
    {
        TRACE (( ip_TraceLevel, FtpUn ));
        wm_strcpy ( LocalFTPParam.FtpUn, FtpUn );
    }
    
    // Get FtpPw if set
    if ( FtpPw && FtpPw[0] )
    {
        TRACE (( ip_TraceLevel, FtpPw ));
        wm_strcpy ( LocalFTPParam.FtpPw, FtpPw );
    }
    
    // Set FTP parameters
    TmpReturn = ed_FTPSetConfig ( &LocalFTPParam );
    TRACE (( ip_TraceLevel, "Set FTP conf : %d", TmpReturn ));
    
    // Check for error
    if ( TmpReturn >= 0 )
    {
        // Update settings
        wm_memcpy ( ( ascii * ) &ipint_ftpParams, ( ascii * ) &LocalFTPParam, sizeof ( ed_FTPSetupParams_t ) );
    }
    else
    {
        sReturn = TmpReturn;
    }
    
    return sReturn;
}
