/********************************************************************************************/
/*  AppliGprs.c   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/*  File       : AppliGprs.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\GPRS\src\appligprs.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.11           | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | dpo    | 1.10           | * Updates for Open-AT v3           
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.9            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  16.07.03 | dpo    | 1.8            | * Declaration error                
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.5            | * Remove warnings                  
 * ----------+--------+----------------+-------------------------------------
 *  19.12.02 | slr    | 1.4            | MAJ : ATSTART ATSTOP ATRETR        
 * ----------+--------+----------------+-------------------------------------
 *  12.12.02 | slr    | 1.3            | MAJ                                
 * ----------+--------+----------------+-------------------------------------
 *  02.12.02 | dpo    | 1.2            | * Call stack format update         
 * ----------+--------+----------------+-------------------------------------
 *  30.10.02 | slr    | 1.1            | Ammelioration de l'appli           
 * ----------+--------+----------------+-------------------------------------
 *  02.10.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

#include "ip_ping.h"

#define __GPRS_VARS__
#include "appligprs.h"
#undef __GPRS_VARS__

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
u32 wm_apmCustomStack1[ wm_apmCustomStackSize / 4 ];
u32 wm_apmCustomStack2[ wm_apmCustomStackSize / 4 ];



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
    Ping_Send = 0;
    Ping_Rec = 0;
    
    wm_osDebugTrace ( 1, "GPRS Demo Application is starting" );
    
    /* Subcribe to Unsolicited response (to receive +WIND indications) */
    wm_osDebugTrace ( 1, "Embedded  : Subcribe to Unsolicited response" );
    wm_atUnsolicitedSubscription ( WM_AT_UNSOLICITED_BROADCAST );
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_EMBEDDED_TREATMENT );
    
    /* Init ping object */
    ip_ping_init();
    
    /* Send Automate */
    SendAutomate ( AT_CMD_WIND_REQ );
    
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
    wm_atResponse_t     *pAtResponse    = (wm_atResponse_t    *) NULL;
    wm_atUnsolicited_t  *pAtUnsolicited = (wm_atUnsolicited_t *) NULL;
  
    wm_osDebugTrace ( 1, "Embedded  : wm_apmAppliParser()" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            OsTimer ( pMessage->Body.OSTimer.Ident );
        break;
        
        case WM_AT_RESPONSE :
            /*==================*/
            pAtResponse   = &(pMessage->Body.ATResponse);    
            wm_strRemoveCRLF ( strReceived, pAtResponse->StrData, pAtResponse->StrLength );
            wm_osDebugTrace ( 1, strReceived );
        
            if ( AtResponseToEmbedded ( strReceived ) )
            {
                /* Debug traces  */
                wm_sprintf ( strBuffer, "Embedded  : WM_AT_RESPONSE Unknown response :\"%s\"", strReceived );
                wm_osDebugTrace ( 1, strBuffer );
            }
        break;
     
        case WM_AT_UNSOLICITED :
            /*=====================*/
            pAtUnsolicited   = &(pMessage->Body.ATUnsolicited);    
            wm_strRemoveCRLF ( strReceived, pAtUnsolicited->StrData, pAtUnsolicited->StrLength );
            wm_osDebugTrace ( 1, strReceived );
            if ( STR_EQUAL ( strReceived, "+WIND: 4" ) )
            {
                /* OK to start */
                Ping_Ready = TRUE;
                wm_osDebugTrace ( 1, "State : OK" );
            }
        break;      

        case WM_AT_CMD_PRE_PARSER :
            /*=====================*/
            CurrentPort = pMessage->Body.ATCmdPreParser.Source;
            wm_osDebugTrace ( 1, "Embedded : WM_AT_CMD_PRE_PARSER from %d", CurrentPort );
            
            // Treat commands
            AT_CommandFromExt(&(pMessage->Body.ATCmdPreParser));
        break;          
     
        default :
            /*======*/
            wm_strcpy(strBuffer, "Unknown Message Type :");
            wm_itoa  ((u32)pMessage->Body.ATResponse.Type, strReceived);
            wm_strcat(strBuffer, strReceived);
            wm_osDebugTrace ( 1, strBuffer );
        break;
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}



/***************************************************************************/
/*  Function   : AtResponseToEmbedded                                      */
/*-------------------------------------------------------------------------*/
/*  Objet      : Analyse AT responses according with the state of          */
/*               eAtCmdRsp                                                 */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  strReceived       | x |   |   |  AT response string                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  eAtCmdRsp         |   | x |   |  Indicate the previous AT command      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool AtResponseToEmbedded (char *strReceived)
{
    bool bError = FALSE;
    s32 result;
    u32 DNS1;
    u32 DNS2;
    u32 Gateway;
    ascii tmp_LocalIPAddr[16];

    wm_strcpy(strBuffer, "Embedded  : received AT response \"");
    wm_strcat(strBuffer, strReceived);
    wm_strcat(strBuffer, "\"");
    wm_osDebugTrace ( 1 , strBuffer );
     
    switch(eAtCmdRsp)
    {            
         case AT_CMD_WIND_RSP :
         /***************************/
            if ( STR_EQUAL ( strReceived, "OK" ) )
            {
                wm_osDebugTrace ( 1, "Embedded  : WIND command is OK" );
            } 
            else if (STR_EQUAL(strReceived, "ERROR"))
            {
                wm_osDebugTrace ( 1, "Embedded  : WIND command is KO" );                        
            }
            else
            {
                bError = TRUE;  
            }            
        break;

        case AT_CMD_CGATT_STATUS_RSP :         
            /***************************/ 
            if ( ! STR_EQUAL ( strReceived, "ERROR" ) )
            {                 
                if ( STR_EQUAL(strReceived, "OK" ) )
                {
                    wm_osDebugTrace ( 1, "CGATT? OK response" );
                    switch ( eAtCmdReq )
                    {
                        case AT_CMD_CGATT_REQ :                    
                            /* Attach command */
                            SendAutomate ( AT_CMD_CGATT_REQ );
                        break;
                    
                        case AT_CMD_CGDCONT_SET_REQ :
                            /* Define context */
                            SendAutomate ( AT_CMD_CGDCONT_SET_REQ );
                        break;
                    }
                }
                else if ( STR_EQUAL(strReceived, "+CGATT: 0"))
                {
                    wm_osDebugTrace ( 1, "Embedded  : GPRS is not registered" );
                    eAtCmdReq = AT_CMD_CGATT_REQ;
                }
                else if ( STR_EQUAL(strReceived, "+CGATT: 1"))
                {
                    wm_osDebugTrace ( 1, "Embedded  : GPRS is registered" );
                    eAtCmdReq = AT_CMD_CGDCONT_SET_REQ;                                       
                }
            } 
            else if (STR_EQUAL(strReceived, "ERROR"))
            {
                wm_osDebugTrace ( 1, "Embedded  : Request GPRS status attach request KO" );                                     
            }
            else
            {
                bError = TRUE;  
            }                        
        break;            
            
        case AT_CMD_CGATT_RSP :
            /***************************/         
            if ( ! STR_EQUAL ( strReceived, "ERROR" ) )
            {
                if ( STR_EQUAL(strReceived, "OK"))
                {
                    wm_osDebugTrace ( 1, "Embedded  : CGATT OK wait ATT cnf " );
                    wm_osStartTimer ( TIMER_ATT, 0, 30 );      // 3 seconds
                } 
                else if (STR_EQUAL(strReceived, "ERROR"))
                {
                    wm_osDebugTrace ( 1, "Embedded  : Command CGATT is KO" );
                }
                else
                {
                    bError = TRUE;  
                }
            }
        break;

        case AT_CMD_CGDCONT_SET_RSP :
            /***************************/
            if ( STR_EQUAL ( strReceived, "OK" ) )
            {
                wm_osDebugTrace ( 1, "Embedded : CGDCONT OK" );
                // Send MSG_OPEN_GPRS to FCM task
                wm_osSendMsg ( WM_OS_TASK_2, MSG_OPEN_GPRS, 0, NULL );
            } 
            else if ( STR_EQUAL ( strReceived, "ERROR" ) )
            {  
                wm_osDebugTrace ( 1, "Embedded : Command CGDCONT is KO" );
            } 
            else 
            { 
                bError = TRUE;  
            }
        break;                       

        case AT_CMD_CGACT_RSP :
            /***************************/         
            if ( STR_EQUAL ( strReceived, "OK" ) )
            {
                wm_osDebugTrace ( 1, "Embedded  : CGACT OK, get IPCP Information " );
                result = wm_gprsIPCPInformations ( 1, &DNS1, &DNS2, &Gateway );
                switch ( result )
                {
                    case 0 : //successful
                        wm_osDebugTrace ( 1, "Embedded  : IPCP Information DNS1 %u, DNS2 %u, Gateway %u",DNS1,DNS2,Gateway );    
                        SendAutomate ( AT_CMD_CGPADDR_REQ );
                    break;
         
                    case WM_GPRS_CID_NOT_DEFINED : //If the cid is not defined
                        wm_osDebugTrace ( 1, "Embedded  : the cid is not defined" );
                    break;
                    
                    case WM_NO_GPRS_SERVICE : //the GPRS is not supported
                        wm_osDebugTrace ( 1, "Embedded  : the GPRS is not supported" );
                    break;
                }            
            } 
            else if ( STR_EQUAL ( strReceived, "ERROR" ) )
            {
                wm_osDebugTrace ( 1, "Embedded  : Command CGACT is KO" );
            }
            else
            {
                bError = TRUE;  
            }                        
        break;

        case AT_CMD_CGPADDR_RSP :
            /***************************/         
            if ( !STR_EQUAL ( strReceived, "ERROR" ) )
            {
                if ( STR_EQUAL ( strReceived, "OK" ) )
                {
                    // Send MSG_OPEN_FLOW to FCM task
                    wm_osSendMsg ( WM_OS_TASK_2, MSG_OPEN_FLOW, 0, NULL );
                }
                else
                {
                    //Get the IP addr and wait the OK
                    if(wm_strGetParameterString(tmp_LocalIPAddr,strReceived,2) == 0)
                    {
                        wm_osDebugTrace ( 1, "Local IP addr noit found" );
                        bError = TRUE;
                    }
                    else
                    {
                        // Convert in native u32 and save it
                        wm_osDebugTrace ( 1, tmp_LocalIPAddr);

                        LocalIPAddr = ConvertInNativeIpAddresse(tmp_LocalIPAddr);
                        wm_osDebugTrace ( 1, "Embedded  : Local IP addr %x", LocalIPAddr);
                    }            
                }
            } 
            else if (STR_EQUAL(strReceived, "ERROR"))
            {
                wm_osDebugTrace ( 1, "Embedded  : Command CGPADDR is KO" );
            }
            else
            {
                bError = TRUE;  
            }                        
        break;     


        case AT_CMD_CGACT_DE_RSP :
            /***************************/         
            if ( STR_EQUAL ( strReceived, "OK" ) )
            {
                // Send MSG_CLOSE_FLOW to FCM task
                wm_osSendMsg ( WM_OS_TASK_2, MSG_CLOSE_FLOW, 0, NULL );
            } 
            else if ( STR_EQUAL ( strReceived, "ERROR" ) )
            {
                wm_osDebugTrace ( 1, "Embedded  : Command CGACT DEACTIVE is KO" );
            }
            else
            {
                bError = TRUE;  
            }                        
        break;          

        case AT_CMD_CGATT_DE_RSP :
            /***************************/         
            if ( STR_EQUAL ( strReceived, "OK" ) )
            {
                wm_osDebugTrace ( 1, "Embedded  : CGATT DETACH OK wait DET cnf " );
                wm_osStartTimer ( TIMER_DET, 0, 30 );      // 3 seconds                  
            } 
            else if ( STR_EQUAL ( strReceived, "ERROR" ) )
            {
                wm_osDebugTrace ( 1, "Embedded  : Command CGATT DETACH is KO" );
            }
            else
            {
                bError = TRUE;  
            }                            
         break;            

         case AT_CMD_CGATT_DET_STATUS_RSP :
            /***************************/         
            if ( !STR_EQUAL ( strReceived, "ERROR" ) )
            {
                if ( STR_EQUAL ( strReceived, "OK" ) )
                {
                    wm_osDebugTrace ( 1, "Embedded  : GPRS is detach" );
                    wm_osDebugTrace ( 1, "Embedded  : GPRS OpenAT Demo application is ending" );
                } 
                else if ( STR_EQUAL ( strReceived, "+CGATT: 0" ) )
                {
                    wm_osDebugTrace ( 1, "Embedded  : GPRS is not registered" );
                }
                else if ( STR_EQUAL ( strReceived, "+CGATT: 1" ) )
                {
                    wm_osDebugTrace ( 1, "Embedded  : GPRS is registered" );
                }
            } 
            else if ( STR_EQUAL ( strReceived, "ERROR" ) )
            {
                wm_osDebugTrace ( 1, "Embedded  : Request GPRS status detach request KO" );                                     
            }
            else
            {
                bError = TRUE;  
            }        
        break;            
    }  /* switch(eAtCmdRsp) */
    
    return bError;
}



/***************************************************************************/
/*  Function   : SendAutomate                                              */
/*-------------------------------------------------------------------------*/
/*  Objet      : Send an AT command                                        */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  eAtCmdReq         | x |   |   |  Type of command                       */
/*--------------------+---+---+---+----------------------------------------*/
/*  eAtCmdRsp         |   | x |   |  Indicate the previous AT command      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool SendAutomate ( AtCmdReq_e  eAtCmdReq )
{ 
    bool bReturn = TRUE;
    
    switch(eAtCmdReq)
    {
        case AT_CMD_WIND_REQ:
        /********************/
            /* Ask Modem Status, the response of this command is an unsolicited response */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+WIND=511\"" );          
            eAtCmdRsp = AT_CMD_WIND_RSP;
            wm_strcpy ( strBuffer, "AT+WIND=511\r" );
        break;
            
        case AT_CMD_CGATT_STATUS_REQ :
            /*******************/
            /* GET GPRS CLASS Set */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGATT?\"" );
            eAtCmdRsp = AT_CMD_CGATT_STATUS_RSP;          
            wm_strcpy(strBuffer,"AT+CGATT?\r");                 
        break;

        case AT_CMD_CGATT_REQ :
            /*******************/
            /* REQ GPRS ATT */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGATT=1\"" );
            eAtCmdRsp = AT_CMD_CGATT_RSP;
            wm_strcpy(strBuffer,"AT+CGATT=1\r");
        break;

        case AT_CMD_CGDCONT_SET_REQ:
            /*******************/
            /* SET CGDCONT */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGDCONT=...\"" );
            eAtCmdRsp = AT_CMD_CGDCONT_SET_RSP;          
            wm_sprintf ( strBuffer, "AT+CGDCONT=1,\"IP\",\"%s\"\r", apn );
        break;    

        case AT_CMD_CGACT_REQ:
            /*******************/
            /* REQ GPRS ACT */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGACT=1,1\"" );
            eAtCmdRsp = AT_CMD_CGACT_RSP;          
            wm_strcpy ( strBuffer,"AT+CGACT=1,1\r" );
        break;    
            
        case AT_CMD_CGPADDR_REQ:            
            /*******************/
            /* REQ GET LOCAL IP ADDR */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGPADDR=1\"" );
            eAtCmdRsp = AT_CMD_CGPADDR_RSP;          
            wm_strcpy ( strBuffer,"AT+CGPADDR=1\r" );
        break;    
            
        case AT_CMD_CGACT_DE_REQ:
            /*******************/
            /* REQ GPRS ACT */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGACT=0\"" );
            eAtCmdRsp = AT_CMD_CGACT_DE_RSP;          
            wm_strcpy ( strBuffer,"AT+CGACT=0\r" );
        break;    

        case AT_CMD_CGATT_DE_REQ:
            /*******************/
            /* REQ GPRS ACT */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGATT=0\"" );
            eAtCmdRsp = AT_CMD_CGATT_DE_RSP;          
            wm_strcpy(strBuffer,"AT+CGATT=0\r");                 
        break;    
            
        case AT_CMD_CGATT_DET_STATUS_REQ:
            /*******************/
            /* GET GPRS CLASS Set */
            wm_osDebugTrace ( 1, "Embedded  : send \"AT+CGATT?\"" );
            eAtCmdRsp = AT_CMD_CGATT_DET_STATUS_RSP;          
            wm_strcpy ( strBuffer, "AT+CGATT?\r" );
        break;                        
            
        default:
            /*******/
            bReturn = FALSE;
        break;
    }  
    
    if ( !bReturn )
    {
        wm_osDebugTrace ( 1, "Embedded  : Error to send command" );
    }
    else
    {
        SND_CMD ( strBuffer );
    }       
          
    return bReturn;                      
}




/***************************************************************************/
/*  Function   : OsTimer                                                   */
/*-------------------------------------------------------------------------*/
/*  Objet      : Analyses Timer                                            */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  TimerId           | x |   |   |  Timer ID                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void OsTimer ( u8 TimerId )
{
    wm_osDebugTrace ( 1, "Embedded  : Receive Timer %d", TimerId );
                
    switch ( TimerId )
    {
        /* Attach timer */
        case TIMER_ATT :
            if ( eAtCmdRsp == AT_CMD_CGATT_RSP )
            {
                SendAutomate ( AT_CMD_CGATT_STATUS_REQ );
            }    
        break;
        
        /* Detach timer */
        case TIMER_DET :
            if ( eAtCmdRsp == AT_CMD_CGATT_DE_RSP )
            {
                SendAutomate ( AT_CMD_CGATT_DET_STATUS_REQ );
            }    
        break;
    }
}




/*-----------------------------------------------------------------------------
 * NAME: AT_CommandFromExt
 * PURPOSE: Interpretation of the command received by appli 
 *-----------------------------------------------------------------------------
*/
void AT_CommandFromExt ( wm_atCmdPreParser_t * pCommand )
{ 
    ascii   *pb;
    u16     len;

    // Alloc a buffer, copy msg into this buffer and remove CR LF
    pb = wm_osGetHeapMemory(pCommand->StrLength);
    wm_strRemoveCRLF(pb, pCommand->StrData, pCommand->StrLength);    
    len = wm_strlen ( pb );

    // Interpret AT command
    if ( STR_EQUAL ( pb, "AT+GSET=" ) )
    {
        // GPRS APN settings
        ascii * test = wm_strGetParameterString ( apn, pb, 1 );
        wm_strGetParameterString ( Login, pb, 2 );
        wm_strGetParameterString ( Password, pb, 3 );
        
        // Test parameters
        if ( !test || !apn[ 0 ] )
        {
            // APN not found
            wm_osDebugTrace ( 1, "APN not correctly set" );
            SND_RSP ( "\r\nERROR\r\n" );
        }
        else
        {
            // All is ok
            wm_osDebugTrace ( 1, "APN parameters :" );
            wm_osDebugTrace ( 1, apn );
            wm_osDebugTrace ( 1, Login );
            wm_osDebugTrace ( 1, Password );
            SND_RSP ( "\r\nOK\r\n" );
        }
    }
    else if ( STR_EQUAL ( pb, "AT+START=" ) && Ping_Ready )
    {
        // Check Parameters
        ascii AscHostAddr [ 20 ];
        if ( !apn[ 0 ]
          || !wm_strGetParameterString ( AscHostAddr, pb, 1 ) )
        {
            // Parameters error
            wm_osDebugTrace ( 1, "APN or IP address not correctly set" );
            SND_RSP ( "\r\nERROR\r\n" );
        }
        
        // Convert IP address
        HostAddr = ConvertInNativeIpAddresse ( AscHostAddr );
        
        // Start ping
        Ping_Send = 0;
        Ping_Rec = 0;      
        SendAutomate ( AT_CMD_CGATT_STATUS_REQ );
    }
    else if ( STR_EQUAL ( pb, "AT+RETR" ) && Ping_Ready )
    {
        // Retry ping
        Ping_Send = 0;
        Ping_Rec = 0;      
        
        // Send MSG_OPEN_GPRS to FCM task
        wm_osSendMsg ( WM_OS_TASK_2, MSG_OPEN_GPRS, 0, NULL );      
    }
    else if ( STR_EQUAL ( pb, "AT+STOP" ) && Ping_Ready )
    {
        // Stop
        Ping_Send = 0;
        Ping_Rec = 0;      
              
        SendAutomate ( AT_CMD_CGATT_DE_REQ );
    }
    else
    {
        // Forward command
        wm_osDebugTrace ( 1, "Unrecognized command or wrong state : forward command" );
        SND_CMD_EXT ( pCommand->StrData );
    }
  
    // Free buffer
    wm_osReleaseHeapMemory ( pb );
}

/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmTask                                                             */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
const wm_apmTask_t wm_apmTask[] =
{
{ wm_apmCustomStackSize, wm_apmCustomStack1, wm_apmAppliInit, wm_apmAppliParser },
{ wm_apmCustomStackSize, wm_apmCustomStack2, fcmTaskInit,     fcmTaskParser     },
{ 0, NULL, NULL, NULL }
};
