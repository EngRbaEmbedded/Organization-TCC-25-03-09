/********************************************************************************************/
/*  call_monitoring.c   -  Copyright Wavecom S.A. (c) 2002                                  */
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
/*  File       : call_monitoring.c                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL Call Monitoring Sample                                */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Call_Monitoring\src\call_monitoring.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  27.09.04 | DPO    | 1.6            | * Forwards NO CARRIER & Setup error
 *           |        |                |  events                            
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.5            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.4            | * Use Multi-App process * Flash API
 *           |        |                |  update                            
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  06.06.03 | dpo    | 1.2            | * Trace connection speed on data ca
 *           |        |                | ll setup OK                        
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.1            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  18.12.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "multi_app.h"
#include "call_monitoring.h"

/* variables */
static u16 type_rsp;
static u8 CMON_TRACE_LEVEL;
static ascii bigbuf[50], smallbuf[30];
static bool str_tobe_saved, flag_cmon_log = FALSE;
static u8 CMON_Call_ID = 0;

/* Constants */

// Application Name
static const ascii * cmon_name = "Wavecom Call Monitoring";

// Commands strings
static const ascii * CMON_CMD_START = "at+CMONSTART";

static const ascii * _CMON_CMD_WOCM = "at+WOCM";
#define CMON_CMD_WOCM   ( ascii * ) _CMON_CMD_WOCM

// Flash Object IDs
#define OBJ_CALL_MONITORING_BASE  1

// Max call log number
#define CMON_MAX_LOG_NB 7

// Log "full" flags macros
u8 CallLogFullTab;
#define GET_LOG_FULL_FLAG(_X_)      ( CallLogFullTab &  ( u8 )  ( 1 << _X_ ) )
#define SET_LOG_FULL_FLAG(_X_)      ( CallLogFullTab |= ( u8 )  ( 1 << _X_ ) )
#define RESET_LOG_FULL_FLAG(_X_)    ( CallLogFullTab &= ( u8 ) ~( 1 << _X_ ) )




/***************************************************************************/
/*  Function   : cmon_run                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool cmon_run ( u8 Port )
{
    TRACE (( CMON_TRACE_LEVEL, "Start Call Monitoring application" ));
    
    // Subscribe to WOCM command
    adl_atCmdSubscribe ( CMON_CMD_WOCM, Cmd_CMON_Handler, ADL_CMD_TYPE_TEST|ADL_CMD_TYPE_READ|ADL_CMD_TYPE_PARA|0x0021);
    
    // Subscribe to call service
    adl_callSubscribe ( CALL_CMON_Handler );
    
    return TRUE;
}



/***************************************************************************/
/*  Function   : cmon_stop                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Stop Application Function                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void cmon_stop ( void )
{
    TRACE (( CMON_TRACE_LEVEL, "Stop Call Monitoring application" ));
    
    // Unsubscribe from WOCM command
    adl_atCmdUnSubscribe ( CMON_CMD_WOCM, Cmd_CMON_Handler );
    
    // Unsubscribe from call service
    adl_callUnsubscribe ( CALL_CMON_Handler );
}



/***************************************************************************/
/*  Function   : cmon_init                                                 */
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
void cmon_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    CMON_TRACE_LEVEL = ApplicationData->AppTrcID;

    TRACE (( CMON_TRACE_LEVEL, "Call Monitoring sample init" ));
    TRACE (( CMON_TRACE_LEVEL, __DATE__ ));
    TRACE (( CMON_TRACE_LEVEL, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = cmon_name;
    ApplicationData->AppCmd = CMON_CMD_START;
    ApplicationData->ObjRange = CMON_MAX_LOG_NB;
    ApplicationData->AppStart = cmon_run;
    ApplicationData->AppStop  = cmon_stop;
}




/***************************************************************************/
/*  Function   : CMONReportHandler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Call Monitoring normal Report Handler                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*   atrsp            |   |   |   |  buffer                                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void CMONReportHandler(ascii *atrsp)
{
    ascii buf[80];
    
    wm_strcpy(buf, "\r\n+WOCM:");
    wm_strcat(buf, atrsp+6);
    wm_strcat(buf, ",0\r\n");
    adl_atSendResponse(type_rsp, buf);
    
    if (flag_cmon_log)
    {
        CMON_update_log(buf);
    }
}

/***************************************************************************/
/*  Function   : FINALReportHandler                                        */
/*-------------------------------------------------------------------------*/
/*  Objet      :Call Monitoring final Report Handler                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  bigptr            |   |   |   |  buffer                                */
/*--------------------+---+---+---+----------------------------------------*/
/*  smallptr          |   |   |   |  buffer                                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void FINALReportHandler(ascii *bigptr, ascii *smallptr)
{
    ascii buf[80];
    
    wm_strcpy(buf, "\r\n+WOCM:");
    wm_strcat(buf, bigptr+6);
    wm_strcat(buf, ",");
    wm_strcat(buf, smallptr);
    wm_strcat(buf, "\r\n");
    buf[13] = '6';
    adl_atSendResponse(type_rsp, buf);
    
    if (flag_cmon_log)
    {
        CMON_update_log(buf);
        SET_LOG_FULL_FLAG(CMON_Call_ID);
    }
}

/***************************************************************************/
/*  Function   : Cmd_CMON_Handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Call Monitoring Command Handler                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Cmd_CMON_Handler(adl_atCmdPreParser_t *paras)
{
	ascii Buff[50], *Log;
	u8 ID, RetVal = 0;
	ascii *param0, *param1=NULL;
	s32 iparam0, iparam1, Len;

    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST:
            wm_sprintf ( Buff, "\r\n%s: (0-3),(1-7)\r\n", CMON_CMD_WOCM + 2 );
            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Buff );
        break;   

        case ADL_CMD_TYPE_READ:
        {
            for (ID=0; ID < CMON_MAX_LOG_NB; ID++)
                if (adl_flhExist( cmon_name, (u16)(ID+OBJ_CALL_MONITORING_BASE)) )
                    RetVal |= 1 << ID;

            wm_sprintf ( Buff, "\r\n%s: %d,\"%.2X\"\r\n", CMON_CMD_WOCM + 2, flag_cmon_log, RetVal );
            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Buff );
        }
        break;
    
        case ADL_CMD_TYPE_PARA:
        {
            param0 = ADL_GET_PARAM(paras, 0);
            iparam0 = (u8)wm_atoi(param0);
            if (paras->NbPara == 2)
            {
                param1 = ADL_GET_PARAM(paras, 1);
                iparam1 = (u8)wm_atoi(param1)-1;
            }

            if ( ( !param0 )                                    // param0 existence
              || ( ( iparam0 < 0 ) || ( iparam0 > 3 ) )         // param0 range value
              || ( ( iparam0  > 1 ) && !param1 )                // param1 existence
              || ( ( iparam0 <= 1 ) &&  param1 )
              || ( param1 && ( (iparam1<0) || (iparam1>6) ) ) ) // param1 range value
            {
                adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nWRONG PARAMETERS\r\n");
                return;
            }
            else
            {
                switch ( iparam0 )
                {
                    case 0 :
                        flag_cmon_log = FALSE;
                        for (ID=0; ID < CMON_MAX_LOG_NB ;ID++)
                            adl_flhErase ( cmon_name, (u16)(ID+OBJ_CALL_MONITORING_BASE) );
                    break;
                    
                    case 1 :
                        flag_cmon_log = TRUE;
                    break;
                    
                    case 2 :
                        Len = adl_flhExist ( cmon_name, (u16)(iparam1+OBJ_CALL_MONITORING_BASE) );
                        if ( Len )
                        {
                            TRACE (( CMON_TRACE_LEVEL, "existing Log (size %d)", Len ));
                            Log = adl_memGet((u16)(Len+10));
                            adl_flhRead ( cmon_name, (u16)(iparam1+OBJ_CALL_MONITORING_BASE), (u16)Len, (u8*)Log );
                            wm_strcat(Log, "\r\n");
                            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Log);
                            adl_memRelease(Log);
                        }
                        else
                            TRACE (( CMON_TRACE_LEVEL, "empty Log : %d", iparam1+1 ));
                    break;
                    
                    case 3 :
                        TRACE (( CMON_TRACE_LEVEL, "delete Log : %d", iparam1+1 ));
                        adl_flhErase ( cmon_name, (u16)(iparam1+OBJ_CALL_MONITORING_BASE) );
                    break;
                }
            }
        }
        break;
    }
    adl_atSendStdResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
}

/***************************************************************************/
/*  Function   : Res_CMON_Handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Call Monitoring Response Handler                          */
/*                                                                         */
/*  Return     : FALSE, don't forward the subscribed responses             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding responses parameter           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool Res_CMON_Handler(adl_atResponse_t *paras)
{
    ascii *rsp;
    
    rsp = (ascii *)adl_memGet(paras->StrLength);
    wm_strRemoveCRLF(rsp, paras->StrData, paras->StrLength);
    if(!wm_strncmp(rsp, "+CLCC: ", 7))
    {
        if(str_tobe_saved)
        {
            str_tobe_saved = FALSE;
            wm_strcpy(bigbuf, rsp);
        }
        CMONReportHandler(rsp);
    }
    else if(!wm_strncmp(rsp, "+CEER: Error", 12))
    {
        wm_strcpy(smallbuf, rsp+13);
        FINALReportHandler(bigbuf, smallbuf);
    }
    adl_memRelease(rsp);
    return FALSE;
}

/***************************************************************************/
/*  Function   : CALL_CMON_Handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Call Monitoring Call Service Events Handler               */
/*                                                                         */
/*  Return     : sReturn to or not to forward the Event                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from Call Service               */
/*--------------------+---+---+---+----------------------------------------*/
/*  Call_ID           |   |   |   |  Call ID                               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 CALL_CMON_Handler(u16 Event, u32 Call_ID)
{
    s8 sReturn;
        
    sReturn = ADL_CALL_NO_FORWARD;       // by default - not forwarding answer to ext app

    switch (Event)
    {
        case ADL_CALL_EVENT_SETUP_OK_FROM_EXT:  // atd from ext - OK
        case ADL_CALL_EVENT_SETUP_OK:  // atd from int - OK
            TRACE (( CMON_TRACE_LEVEL, "Call Setup OK (speed %d)", Call_ID ));
        case ADL_CALL_EVENT_ANSWER_OK_FROM_EXT:  // ata from ext - OK/CONNECT
            sReturn = ADL_CALL_FORWARD;  // forwarding answer to ext app
        case ADL_CALL_EVENT_ANSWER_OK:  // ata from int - OK/CONNECT
            type_rsp = ADL_AT_UNS;  // send as unsolicited response
            adl_atCmdCreate("at+clcc", FALSE, Res_CMON_Handler, "*", NULL);
        break;

     	case ADL_CALL_EVENT_RING_VOICE:  // voice phone call ringing
        case ADL_CALL_EVENT_RING_DATA:  // data phone call ringing
            str_tobe_saved = TRUE;  // saving string for final update
	        type_rsp = ADL_AT_UNS;  // send as unsolicited response
            adl_atCmdCreate("at+clcc", FALSE, Res_CMON_Handler, "*", NULL);
        break;

        case ADL_CALL_EVENT_NEW_ID:  // Wind: 5,X
            CMON_Call_ID = Call_ID-1;
            str_tobe_saved = TRUE;  // saving string for final update
	    case ADL_CALL_EVENT_ALERTING:  // Wind: 2
            type_rsp = ADL_AT_INT;  // send as intermediate response
            adl_atCmdCreate("at+clcc", FALSE, Res_CMON_Handler, "*", NULL);
        break;

 	    case ADL_CALL_EVENT_HANGUP_OK_FROM_EXT:  // ath from ext - OK
        case ADL_CALL_EVENT_HANGUP_OK:           // ath from int - OK
            sReturn = ADL_CALL_FORWARD;  // forwarding answer to ext app
	    
        case ADL_CALL_EVENT_RELEASE_ID:  // Wind: 6,X
            type_rsp = ADL_AT_UNS;  // send as unsolicited response
            adl_atCmdCreate("at+ceer", FALSE, Res_CMON_Handler, "*", NULL);
        break;

        default :
            // NO CARRIER event, SETUP error events...
            sReturn = ADL_CALL_FORWARD;  // just forward answer to ext app
	    break;
    }

    return sReturn;
}

/***************************************************************************/
/*  Function   : CMON_update_log                                           */
/*-------------------------------------------------------------------------*/
/*  Objet      : Call Monitoring Update of Log                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  buffer            |   |   |   |  buffer to be saved in the log         */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void CMON_update_log(ascii *buffer)
{
    ascii *Log;
    u16 ObjLen = adl_flhExist ( cmon_name, (u16)(CMON_Call_ID+OBJ_CALL_MONITORING_BASE) );
        
    if(ObjLen&&!GET_LOG_FULL_FLAG(CMON_Call_ID))
    {
        TRACE (( CMON_TRACE_LEVEL, "existing Log (size %d)", ObjLen ));
        Log=(ascii *)adl_memGet((u16)(ObjLen+wm_strlen(buffer)));
        adl_flhRead ( cmon_name, (u16)(CMON_Call_ID+OBJ_CALL_MONITORING_BASE), (u16)ObjLen, (u8*)Log );
        wm_strcat(Log, buffer);
        adl_flhWrite ( cmon_name, (u16)(CMON_Call_ID+OBJ_CALL_MONITORING_BASE), (u16)(ObjLen+wm_strlen(buffer)), (u8*)Log );
        adl_memRelease(Log);
    }
    else
    {
        if ( !ObjLen )
            TRACE (( CMON_TRACE_LEVEL, "emptying Log " ));
        else
            TRACE (( CMON_TRACE_LEVEL, "over writing Log " ));
        RESET_LOG_FULL_FLAG(CMON_Call_ID);
        adl_flhWrite ( cmon_name, (u16)(CMON_Call_ID+OBJ_CALL_MONITORING_BASE), (u16)(wm_strlen(buffer)+1), (u8*)buffer );
    }    
}
