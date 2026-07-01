/********************************************************************************************/
/*  applidwl.c   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/*  File       : applidwl.c                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL Application Download Sample                           */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Application_Download\src\applidwl.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  21.12.04 | DPO    | 1.10           | *   Resolution for 27252: "Use IP" 
 *           |        |                | option badly initialised in Applica
 *           |        |                | tion Download sample               
 * ----------+--------+----------------+-------------------------------------
 *  21.12.04 | DPO    | 1.9            | *   Resolution for 27251: AT+APPDWL
 *           |        |                | ? answers sometimes a random size. 
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.8            | * Flash processing update          
 * ----------+--------+----------------+-------------------------------------
 *  04.05.04 | DPO    | 1.7            | * Add Use IP command               
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.6            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.5            | * Update for Multi-App process     
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.4            | * A&D service support              
 * ----------+--------+----------------+-------------------------------------
 *  04.09.03 | dpo    | 1.3            | * FTP support                      
 * ----------+--------+----------------+-------------------------------------
 *  11.02.03 | dpo    | 1.2            | * Remove warnings in remote mode   
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.1            | * Set Trace Level and Object ID var
 *           |        |                | iables for Download Library        
 * ----------+--------+----------------+-------------------------------------
 *  17.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

/* includes */
#include "adl_global.h"
#include "downloader.h"
#include "multi_app.h"

/* consts */
static const ascii * DWL_STR_DWLSTART_CMD = "at+DWLSTART";

static const ascii * _DWL_STR_APPDWL_CMD   = "at+APPDWL";
static const ascii * _DWL_STR_APPUPL_CMD   = "at+APPUPL";
static const ascii * _DWL_STR_RAMDWL_CMD   = "at+RAMDWL";
static const ascii * _DWL_STR_RAMUPL_CMD   = "at+RAMUPL";
static const ascii * _DWL_STR_DWLPWD_CMD   = "at+DWLPWD";
static const ascii * _DWL_STR_USEIP_CMD    = "at+USEIP";

#define DWL_STR_APPDWL_CMD      ( ascii * ) _DWL_STR_APPDWL_CMD
#define DWL_STR_APPUPL_CMD      ( ascii * ) _DWL_STR_APPUPL_CMD
#define DWL_STR_RAMDWL_CMD      ( ascii * ) _DWL_STR_RAMDWL_CMD
#define DWL_STR_RAMUPL_CMD      ( ascii * ) _DWL_STR_RAMUPL_CMD
#define DWL_STR_DWLPWD_CMD      ( ascii * ) _DWL_STR_DWLPWD_CMD
#define DWL_STR_USEIP_CMD       ( ascii * ) _DWL_STR_USEIP_CMD

/* App download modes */
enum
{
    APPDWL_MODE_DWL_NO_INSTALL,
    APPDWL_MODE_DWL_AND_INSTALL,
    APPDWL_MODE_DWL_JUST_INSTALL,
    APPDWL_MODE_DWL_DELETE
};

// Download application objects
enum
{
    APPDWL_OBJ_USE_IP = 1,  // Use IP option
    
    APPDWL_OBJ_NB
};

/* RAM Download variables */
static u16 appdwl_RamBufferSize;
static u8  *appdwl_RamBuffer;

/* File Global variables */
static u8 appdwl_TraceLevel;
static const ascii *appdwl_NameBuffer = "Wavecom Application Downloader";
static adl_atPort_e appdwl_CurrentPort;
static u32 appdwl_cellToInstall;

/* Prototypes */
void appdwl_Handler ( u8 Event, s32 Length, u8 Flow, u8 Type, u8 Mode, u32 Time );

/* Cell browser */
void appdwl_CellBrowser ( ascii * RspStr, adl_atPort_e Port )
{
    wm_lst_t CellList;
    
    TRACE (( appdwl_TraceLevel, "Cell Browser..." ));
    
    // Get Cell List
    if ( adl_adGetCellList ( &CellList ) == OK )
    {
        u32 ListCount = wm_lstGetCount ( CellList );
        u32 i;
        
        TRACE (( appdwl_TraceLevel, "%d cells in list", ListCount ));
        
        // Browse list
        for ( i = 0 ; i < ListCount ; i++ )
        {
            u32 * ID;
            s32 Handle;
            
            // Get ID
            ID = wm_lstGetItem ( CellList, i );
            
            // Subscribe to ID
            Handle = adl_adSubscribe ( *ID, 0 );
            if ( Handle >= OK )
            {
                adl_adInfo_t Info;
                ascii IntStr [ 50 ];
                
                // Get Info
                s32 sReturn = adl_adInfo ( Handle, &Info );
                TRACE (( appdwl_TraceLevel, "cell %d : %d bytes (return %d)", *ID, Info.size, sReturn ));
                
                // Build string
                if ( sReturn == OK )
                {
                    wm_sprintf ( IntStr, "%s: %d,%d\r\n", RspStr, *ID, Info.size );
                }
                else
                {
                    wm_sprintf ( IntStr, "%s: %d,[undefined]\r\n", RspStr, *ID );
                }
                
                // Send string
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( Port, ADL_AT_INT ), IntStr );
                
                // Unsubscribe
                adl_adUnsubscribe ( Handle );
            }
        }
        
        // Destroy list
        wm_lstDestroy ( CellList );
    }
}

/* RAM Uploader AT command */
void cmd_RAMUPL_Handler ( adl_atCmdPreParser_t * param )
{
    // Update current cmd port
    appdwl_CurrentPort = param->Port;
    
    /* Switch on command type */
    switch ( param->Type )
    {
        case ADL_CMD_TYPE_PARA :
        {   
            /* Get parameter 0 */
            u8 iP0 = wm_atoi ( ADL_GET_PARAM ( param, 0 ) );
            ascii * FileName = iP0 ? ADL_GET_PARAM ( param, 1 ) : NULL,
                  * FilePath = iP0 ? ADL_GET_PARAM ( param, 2 ) : NULL;
                  
            if ( appdwl_RamBuffer )
            {
                /* V24 upload start */
                if ( dwl_Upload ( ( u8 ) ( DWL_TYPE_RAM
                                       | ( iP0 ? DWL_PROTOCOL_FTP : 0 ) ),
                                  appdwl_RamBufferSize,
                                  appdwl_RamBuffer,
                                  ADL_FCM_FLOW_V24_UART1 + param->Port,
                                  FileName,
                                  FilePath ) != OK )
                {
                    /* Error while starting upload */
                    adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                }
            }
            else
            {
                /* Nothing to upload */
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            /* Read command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: %d\r\n", DWL_STR_RAMUPL_CMD + 2, appdwl_RamBufferSize );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_TEST :
        {
            /* Test command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-1),(120),(120)\r\n", DWL_STR_RAMUPL_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
    }
}

/* RAM Downloader AT command */
void cmd_RAMDWL_Handler ( adl_atCmdPreParser_t * param )
{
    // Update current cmd port
    appdwl_CurrentPort = param->Port;
    
    /* Switch on command type */
    switch ( param->Type )
    {
        case ADL_CMD_TYPE_PARA :
        {   
            /* Get parameter 0 */
            u8 iP0 = wm_atoi ( ADL_GET_PARAM ( param, 0 ) );
            
            /* Get Size */
            if ( iP0 && ( iP0 <= 20 ) )
            {
                // Get Parameters
                ascii * P1 = ADL_GET_PARAM ( param, 1 );
                u8 iP1 = ( P1 && P1[0] ) ? wm_atoi ( P1 ) : 0;
                ascii * FileName = iP1 ? ADL_GET_PARAM ( param, 2 ) : NULL,
                      * FilePath = iP1 ? ADL_GET_PARAM ( param, 3 ) : NULL;
                
                if ( appdwl_RamBuffer )
                {
                    /* Release previous buffer */
                    adl_memRelease ( appdwl_RamBuffer );
                }
                
                /* Get new buffer */
                appdwl_RamBufferSize = iP0 * 1024;
                appdwl_RamBuffer = adl_memGet ( appdwl_RamBufferSize );
            
                /* V24 download start */
                if ( dwl_Download ( ( u8 ) ( DWL_TYPE_RAM
                                         | ( iP1 ? DWL_PROTOCOL_FTP : 0 ) ),
                                    appdwl_RamBufferSize,
                                    appdwl_RamBuffer,
                                    ADL_FCM_FLOW_V24_UART1 + param->Port,
                                    FileName,
                                    FilePath ) != OK )
                {
                    /* Error while starting download */
                    adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                }
            }
            else
            {
                /* Buffer too big */
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            /* Read command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: %d\r\n", DWL_STR_RAMDWL_CMD + 2, appdwl_RamBufferSize );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_TEST :
        {
            /* Test command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: (1-20),(0-1),(120),(120)\r\n", DWL_STR_RAMDWL_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
    }
}

/* Application Uploader AT command */
void cmd_APPUPL_Handler ( adl_atCmdPreParser_t * param )
{
    // Update current cmd port
    appdwl_CurrentPort = param->Port;
    
    /* Switch on command type */
    switch ( param->Type )
    {
        case ADL_CMD_TYPE_PARA :
        {   
            /* Get parameter 0 */
            u8 iP0 = wm_atoi ( ADL_GET_PARAM ( param, 0 ) );
            ascii * FileName = iP0 ? ADL_GET_PARAM ( param, 2 ) : NULL,
                  * FilePath = iP0 ? ADL_GET_PARAM ( param, 3 ) : NULL;
            /* Get parameter 1 (cell ID) */
            u32 iP1 = wm_atoi ( ADL_GET_PARAM ( param, 1 ) );
            
            /* V24 upload start */
            if ( dwl_Upload ( ( u8 ) ( DWL_TYPE_APPLI
                                   | ( iP0 ? DWL_PROTOCOL_FTP : 0 ) ),
                              0,
                              ( ascii * ) iP1,
                              ADL_FCM_FLOW_V24_UART1 + param->Port,
                              FileName,
                              FilePath ) != OK )
            {
                /* Error while starting upload */
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            /* Read command */
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_INT ), "\r\n" );
            appdwl_CellBrowser ( DWL_STR_APPUPL_CMD + 2, param->Port );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_TEST :
        {
            /* Test command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-1),(u32),(120),(120)\r\n", DWL_STR_APPUPL_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
    }
}

/* Timer used to install application */
void appdwl_AppInstallTimer ( u8 ID )
{
    /* Subscribe to cell */
    s32 CellHandle = adl_adSubscribe ( appdwl_cellToInstall, 0 );
    TRACE (( appdwl_TraceLevel, "Subsribe to %.8X cell for install : %d", appdwl_cellToInstall, CellHandle ));
    if ( CellHandle >= OK )
    {
        // Install cell
        s32 sReturn = adl_adInstall ( CellHandle );
        TRACE (( appdwl_TraceLevel, "Install : %d", sReturn ));
    }
        
    /* Error if we are here */
    adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), "\r\nInstall Error...\r\n" );
}

/* Application Downloader AT command */
void cmd_APPDWL_Handler ( adl_atCmdPreParser_t * param )
{
    // Update current cmd port
    appdwl_CurrentPort = param->Port;
    
    /* Switch on command type */
    switch ( param->Type )
    {
        case ADL_CMD_TYPE_PARA :
        {   
            /* Get parameter 0 */
            u8 iP0 = wm_atoi ( ADL_GET_PARAM ( param, 0 ) );
            /* Get parameter 2 */
            ascii * P2 = ADL_GET_PARAM ( param, 2 );
            u8 iP2 = ( P2 && P2[0] ) ? wm_atoi ( P2 ) : 0;
            /* Get parameter 1 (cell ID) */
            u32 iP1 = wm_atoi ( ADL_GET_PARAM ( param, 1 ) );
            
            /* Get Mode */
            switch ( iP0 )
            {
                case APPDWL_MODE_DWL_NO_INSTALL :
                case APPDWL_MODE_DWL_AND_INSTALL :
                {
                    ascii * FileName = iP2 ? ADL_GET_PARAM ( param, 3 ) : NULL,
                          * FilePath = iP2 ? ADL_GET_PARAM ( param, 4 ) : NULL;
                    
                    /* Application download start : V24 XModem or FTP */
                    if ( dwl_Download ( ( u8 ) ( ( iP0 ? DWL_APPLI_INSTALL : 0 )
                                               | DWL_TYPE_APPLI
                                               | ( iP2 ? DWL_PROTOCOL_FTP : 0 ) ),
                                        0,
                                        ( ascii * ) iP1,
                                        ADL_FCM_FLOW_V24_UART1 + param->Port,
                                        FileName,
                                        FilePath ) != OK )
                    {
                        /* Error while starting download */
                        adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                    }
                }
                break;
            
                case APPDWL_MODE_DWL_JUST_INSTALL :
                {
                    /* Check if the app is downloaded */
                    if ( dwl_IsAnAppliDownloaded ( iP1 ) )
                    {
                        /* Install app */
                        adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), "\r\nInstalling Application...\r\n" );
                        
                        /* Install after timer */
                        appdwl_cellToInstall = iP1;
                        adl_tmrSubscribe ( FALSE, 5, ADL_TMR_TYPE_100MS, appdwl_AppInstallTimer );
                    }
                    else
                    {
                        /* Nothing to install */
                        adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                    }
                }
                break;
            
                case APPDWL_MODE_DWL_DELETE :
                    // Delete cell
                    /* Check if the app is downloaded */
                    if ( dwl_IsAnAppliDownloaded ( iP1 ) )
                    {
                        /* Subscribe to cell */
                        s32 AppHandle = adl_adSubscribe ( iP1, 0 );
                        if ( AppHandle >= OK )
                        {
                            /* Delete cell */
                            s32 sReturn = adl_adDelete ( AppHandle );
                            if ( sReturn == OK )
                            {
                                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
                            }
                            else
                            {
                                /* Delete error */
                                TRACE (( appdwl_TraceLevel, "Delete error %d", sReturn ));
                                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                            }
                        }
                        else
                        {
                            /* Subscription error */
                            TRACE (( appdwl_TraceLevel, "Subscription error %d", AppHandle ));
                            adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                        }
                    }
                    else
                    {
                        /* Nothing to delete */
                        adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                    }
                break;
                
                default :
                {
                    /* Unknown parameter */
                    adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                }
                break;
            }
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            // Get A&D free space
            adl_adState_t State;
            s32 sReturn = adl_adGetState ( &State );
            ascii RspStr [ 50 ];
            TRACE (( appdwl_TraceLevel, "Get state : %d", sReturn ));
            TRACE (( appdwl_TraceLevel, "State.freemem : %d", State.freemem ));
            TRACE (( appdwl_TraceLevel, "State.deletedmem : %d", State.deletedmem ));
            TRACE (( appdwl_TraceLevel, "State.totalmem : %d", State.totalmem ));
            TRACE (( appdwl_TraceLevel, "State.numobjects; : %d", State.numobjects ));
            TRACE (( appdwl_TraceLevel, "State.numdeleted : %d", State.numdeleted ));
            
            /* Read command */
            wm_sprintf ( RspStr, "\r\n%s: %d bytes free\r\n", DWL_STR_APPDWL_CMD + 2, State.freemem );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_INT ), RspStr );
            appdwl_CellBrowser ( DWL_STR_APPDWL_CMD + 2, param->Port );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_TEST :
        {
            /* Test command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-3),(u32),(0-1),(120),(120)\r\n", DWL_STR_APPDWL_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
    }
}

/* Change Password AT command */
void cmd_DWLPWD_Handler ( adl_atCmdPreParser_t * param )
{
    // Update current cmd port
    appdwl_CurrentPort = param->Port;
    
    TRACE (( appdwl_TraceLevel, "Change password Cmd" ));
    
    /* Switch on command type */
    switch ( param->Type )
    {
        case ADL_CMD_TYPE_PARA :
        {   
            /* Get parameters */
            ascii * P0 = ADL_GET_PARAM ( param, 0 ),
                  * P1 = ADL_GET_PARAM ( param, 1 );
            
            /* Change Password */
            if ( dwl_ChangePassword ( P0, P1 ) )
            {
                /* OK */
                TRACE (( appdwl_TraceLevel, "Change password OK" ));
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
            }
            else
            {
                /* Error  */
                TRACE (( appdwl_TraceLevel, "Change password error" ));
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
        
        case ADL_CMD_TYPE_TEST :
        {
            /* Test command */
            ascii RspStr [ 50 ];
            wm_sprintf ( RspStr, "\r\n%s: (10),(10)\r\n", DWL_STR_DWLPWD_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
    }
}

/* USE IP option command */
void cmd_USEIP_Handler ( adl_atCmdPreParser_t * param )
{
    // Update current cmd port
    appdwl_CurrentPort = param->Port;
    
    /* Switch on command type */
    switch ( param->Type )
    {
        case ADL_CMD_TYPE_PARA :
        {   
            /* Get parameter 0 */
            u8 iP0 = wm_atoi ( ADL_GET_PARAM ( param, 0 ) );
            
            /* Check Value */
            if ( iP0 < 2 )
            {
                if ( iP0 )
                {
                    // Use IP : ON
                    if ( !adl_flhExist ( appdwl_NameBuffer, APPDWL_OBJ_USE_IP ) )
                    {
                        u8 Tmp = 1;
                        adl_flhWrite ( appdwl_NameBuffer, APPDWL_OBJ_USE_IP, 1, &Tmp );
                    }
                }
                else
                {
                    // Use IP : OFF (Erase object)
                    adl_flhErase ( appdwl_NameBuffer, APPDWL_OBJ_USE_IP );
                }
                
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
            }
            else
            {
                /* Unknown parameter */
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            /* Read command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: %d\r\n", DWL_STR_USEIP_CMD + 2, adl_flhExist ( appdwl_NameBuffer, APPDWL_OBJ_USE_IP ) ? 1 : 0 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_TEST :
        {
            /* Test command */
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-1)\r\n", DWL_STR_USEIP_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
    }
}

/* Gprs service Handler */
s8 appdwl_GprsHandler ( u16 Event, u8 Cid )
{
    // Just no forward
    return ADL_GPRS_NO_FORWARD;
}

/* Call Service Handler */
s8 appdwl_CallHandler ( u16 Event, u32 CallID )
{
    static bool DownloadStarted = FALSE;
    
    TRACE (( appdwl_TraceLevel, "Call event : %d %d", Event, CallID ));
    
    if ( !adl_flhExist ( appdwl_NameBuffer, 0 ) )
    {
        return ADL_CALL_FORWARD;
    }
    
    /* Switch on call event */
    switch ( Event )
    {
        case ADL_CALL_EVENT_RING_DATA :
            if ( !DownloadStarted )
            {
                TRACE (( appdwl_TraceLevel, "Call Handler -> auto answer" ));
                
                /* Data call -> Start downloader */
                adl_atSendResponse ( ADL_AT_UNS, "\r\nApplication Downloader -> start...\r\n" );
                
                /* GSM data download start */
                if ( dwl_Download ( DWL_AUTH_TYPE_PASSWORD | DWL_APPLI_INSTALL | DWL_TYPE_APPLI,
                                    0,
                                    NULL,
                                    ADL_FCM_FLOW_GSM_DATA,
                                    NULL,
                                    NULL ) != OK )
                {
                    // Start Downloader Error
                    adl_atSendResponse ( ADL_AT_UNS, "\r\nApplication Downloader -> failed\r\n" );
                }
                else
                {
                    // Let's go !!!
                    DownloadStarted = TRUE;
                }
            }
        break;
        
        default :
            DownloadStarted = FALSE;
        break;
    }
    
    return ADL_CALL_FORWARD;
}

/* Get command name from type and mode */
ascii * appdwl_GetCmdName ( u8 Type, u8 Mode )
{
    if ( Type == DWL_TYPE_RAM )
    {
        if ( Mode == DWL_MODE_DOWNLOAD )
        {
            return DWL_STR_RAMDWL_CMD;
        }
        else
        {
            return DWL_STR_RAMUPL_CMD;
        }
    }
    else
    {
        if ( Mode == DWL_MODE_DOWNLOAD )
        {
            return DWL_STR_APPDWL_CMD;
        }
        else
        {
            return DWL_STR_APPUPL_CMD;
        }
    }
}

/* Downloader callback */
void appdwl_Handler ( u8 Event, s32 Length, u8 Flow, u8 Type, u8 Mode, u32 Time )
{
    ascii RspStr [ 80 ];
    
    TRACE (( appdwl_TraceLevel, "Downloader Callback : event %d ; length %d ; flow %d ; type %d ; mode %d", Event, Length, Flow, Type, Mode ));
    
    switch ( Event )
    {
        case DWL_OK :
            /* Send OK for commands */
            if ( Flow != ADL_FCM_FLOW_GSM_DATA )
            {
                if ( ( Type == DWL_TYPE_RAM )
                  && ( Mode == DWL_MODE_DOWNLOAD ) )
                {
                    /* Update RAM dowloaded size */
                    appdwl_RamBufferSize = Length;
                }
                wm_sprintf ( RspStr, "\r\n%s: %d bytes transferred, in %ds\r\n", appdwl_GetCmdName ( Type, Mode ) + 2, Length, Time );
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), RspStr );
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), ADL_STR_OK );
            }
        break;
        
        case DWL_ERROR :
            /* Send error for commands */
            wm_strcpy ( RspStr, "\r\n" );
            
            switch ( Time )
            {
                case DWL_ERR_TYPE_XMODEM :
                    wm_strcat ( RspStr, "XModem" );
                break;
                
                case DWL_ERR_TYPE_IP :
                    wm_sprintf ( RspStr + wm_strlen ( RspStr ), "IP %d", Length );
                break;
                
                case DWL_ERR_TYPE_FTP :
                    wm_sprintf ( RspStr + wm_strlen ( RspStr ), "FTP %d", Length );
                break;
            }
            
            wm_strcat ( RspStr, " download error...\r\n" );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( appdwl_CurrentPort, ADL_AT_RSP ), RspStr );
        break;
    }
}

/* Sample Start function */
bool appdwl_Start ( u8 Port )
{
    bool bUseIP = FALSE;
    
    /* Subscribe to at commands */
    adl_atCmdSubscribe ( DWL_STR_APPDWL_CMD, cmd_APPDWL_Handler, ADL_CMD_TYPE_PARA | 0x0051 | ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    adl_atCmdSubscribe ( DWL_STR_APPUPL_CMD, cmd_APPUPL_Handler, ADL_CMD_TYPE_PARA | 0x0041 | ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    adl_atCmdSubscribe ( DWL_STR_RAMDWL_CMD, cmd_RAMDWL_Handler, ADL_CMD_TYPE_PARA | 0x0041 | ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    adl_atCmdSubscribe ( DWL_STR_RAMUPL_CMD, cmd_RAMUPL_Handler, ADL_CMD_TYPE_PARA | 0x0031 | ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    adl_atCmdSubscribe ( DWL_STR_DWLPWD_CMD, cmd_DWLPWD_Handler, ADL_CMD_TYPE_PARA | 0x0022 | ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    adl_atCmdSubscribe ( DWL_STR_USEIP_CMD,  cmd_USEIP_Handler,  ADL_CMD_TYPE_PARA | 0x0011 | ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    
    /* Subscribe to call service */
    adl_callSubscribe ( appdwl_CallHandler );
    
    /* Subscribe to gprs service */
    adl_gprsSubscribe ( appdwl_GprsHandler );
    
    // Read Use IP option
    if ( adl_flhRead ( appdwl_NameBuffer, APPDWL_OBJ_USE_IP, 1, &bUseIP ) < OK )
    {
        // No flash object : do not use ip
        bUseIP = FALSE;
    }
    
    /* Subscribe to Download library */
    dwl_Subscribe ( appdwl_Handler, bUseIP );
    
    return TRUE;
}

/* Sample Stop function */
void appdwl_Stop ( void )
{
    /* Unsubscribe from sample command set */
    adl_atCmdUnSubscribe ( DWL_STR_APPDWL_CMD, cmd_APPDWL_Handler );
    adl_atCmdUnSubscribe ( DWL_STR_APPUPL_CMD, cmd_APPUPL_Handler );
    adl_atCmdUnSubscribe ( DWL_STR_RAMDWL_CMD, cmd_RAMDWL_Handler );
    adl_atCmdUnSubscribe ( DWL_STR_RAMUPL_CMD, cmd_RAMUPL_Handler );
    adl_atCmdUnSubscribe ( DWL_STR_DWLPWD_CMD, cmd_DWLPWD_Handler );
    adl_atCmdUnSubscribe ( DWL_STR_USEIP_CMD,  cmd_USEIP_Handler  );
    
    /* Unsubscribe from call service */
    adl_callUnsubscribe ( appdwl_CallHandler );
    
    /* Unsubscribe from gprs service */
    adl_gprsUnsubscribe ( appdwl_GprsHandler );
    
    /* Unsubscribe from Download library */
    dwl_Unsubscribe();
}



/***************************************************************************/
/*  Function   : appdwl_init                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Application entry point                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code to use on SIM service subs.   */
/*--------------------+---+---+---+----------------------------------------*/
/*  ApplicationData   | X | X |   | Application data struct to fill        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void appdwl_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    // Get installation result
    if ( InitType == ADL_INIT_DOWNLOAD_SUCCESS )
    {
        // Download OK
        adl_atSendResponse ( ADL_AT_UNS, "\r\nDownload ok.\r\n" );
    }
    else if ( InitType == ADL_INIT_DOWNLOAD_ERROR )
    {
        // Download Error
        adl_atSendResponse ( ADL_AT_UNS, "\r\nDownload error.\r\n" );
    }
    
    /* Set trace level */
    appdwl_TraceLevel = ApplicationData->AppTrcID;
    
    TRACE (( appdwl_TraceLevel, "Application Download sample init" ));
    TRACE (( appdwl_TraceLevel, __DATE__ ));
    TRACE (( appdwl_TraceLevel, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = appdwl_NameBuffer;
    ApplicationData->AppCmd = DWL_STR_DWLSTART_CMD;
    ApplicationData->AppStart = appdwl_Start;
    ApplicationData->AppStop = appdwl_Stop;
    
    // Update object Range
    ApplicationData->ObjRange = APPDWL_OBJ_NB - 1;
}
