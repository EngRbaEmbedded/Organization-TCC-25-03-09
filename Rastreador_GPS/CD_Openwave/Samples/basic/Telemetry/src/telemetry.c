/********************************************************************************************/
/*  Telemtry.c   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/*  File       : Telemetry.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Telemetry sample application                              */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Telemetry\src\telemetry.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.9            | * Add Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.8            | * Update for Q2400 product         
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.7            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  24.10.03 | dpo    | 1.6            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  24.07.03 | dpo    | 1.5            | * Product detection update         
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.4            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  09.04.03 | dpo    | 1.3            | * Update product type detection    
 * ----------+--------+----------------+-------------------------------------
 *  11.12.02 | dpo    | 1.2            | * Product detection update         
 * ----------+--------+----------------+-------------------------------------
 *  26.11.02 | dpo    | 1.1            | * Gpio Label update                
 * ----------+--------+----------------+-------------------------------------
 *  22.11.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/



/* -------- */
/* includes */
/* -------- */

#include "wm_types.h"
#include "wm_apm.h"
#include "telemetry.h"
#include "get_product.h"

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



/* ------------------------------------------------------------------- */
/*                              Variables                              */
/* ------------------------------------------------------------------- */
static ascii            PhoneNumber[ 21 ];  // SMS phone number
static AppliState_t     AppliState;         // Application Main State
static u8               LastValue;          // Lasr IO read value





/***************************************************************************/
/*  Function   : wm_apmAppliInit                                           */
/*-------------------------------------------------------------------------*/
/*  Objet      : Customer application initialisation                       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Init              |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 wm_apmAppliInit( wm_apmInitType_e InitType )
{
    TRACE (( 1, "Telemetry Sample Application" ));
    TRACE (( 1, "Application Initialization (type %d)", InitType ));
    
    /* Subscriptions */
    /* - Intermediates */
    wm_atIntermediateSubscription ( WM_AT_INTERMEDIATE_BROADCAST );
    /* - Unsolicited */
    wm_atUnsolicitedSubscription ( WM_AT_UNSOLICITED_BROADCAST );
    /* - Commands    */
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_EMBEDDED_TREATMENT );
    
    /* Appli State Initialization */
    AppliState = APP_ST_INIT;
    
    /* Set +CMEE, +WIND commands, and request status with +WSTR */
    SND_CMD ( "at+wind=1023;+cmee=1;+wstr=1\r" );
    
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
s32 wm_apmAppliParser( wm_apmMsg_t * pMessage )
{
    TRACE (( 1, "Application Parser (Message type %d, AppliState : %d)", pMessage->MsgTyp, AppliState ));
    
    /* Test for AT related message */
    if ( WM_APM_GET_MESSAGE_TYPE_OFFSET ( pMessage->MsgTyp ) == WM_AT_API_BASE )
    {
        /* String to display */
        TRACE (( 2, pMessage->Body.ATResponse.StrData ));
    }
    
    /* Message Parser */
    switch ( pMessage->MsgTyp )
    {
        case WM_AT_RESPONSE :
            /* =============== */
            TRACE (( 1, "-> Response" ));
            parse_ResponseToEmbedded ( pMessage->Body.ATResponse.StrData );
        break;
        
        
        case WM_AT_UNSOLICITED :
            /* =============== */
            TRACE (( 1, "-> Unsolicited" ));
            parse_UnsolicitedToEmbedded ( pMessage->Body.ATUnsolicited.StrData );
        break;
        
        
        case WM_AT_INTERMEDIATE :
            /* =============== */
            TRACE (( 1, "-> Intermediate" ));
            parse_IntermediateToEmbedded ( pMessage->Body.ATIntermediate.StrData );
        break;
        
        
        case WM_AT_CMD_PRE_PARSER :
            /* =============== */
            CurrentPort = pMessage->Body.ATCmdPreParser.Source;
            TRACE (( 1, "-> Command from %d", CurrentPort ));
            parse_PreCommandToEmbedded ( pMessage->Body.ATCmdPreParser.StrData );
        break;
        
        
        case WM_USER_MSG_BASE | MSG_SEND_SMS_REPORT :
        {
            ascii CmdStr [ 30 ];
            /* Subscribe to intermediates in embedded mode */
            /* Only the embedded app will receive the "> " intermediate */
            LastValue = (( msg_SendSms_t * )( pMessage->Body.UserMsg ))->NewReadValue;
            TRACE (( 2, "-> Send SMS report (new value is %d)", LastValue ));
            INT_EMB;
            
            /* Send SMS */
            wm_sprintf ( CmdStr, "at+cmgs=%s\r", PhoneNumber );
            SND_CMD ( CmdStr );
            AppliState = APP_ST_CMGS;
        }
        break;
        
        
        default :
            /* =============== */
            TRACE (( 1, "-> Unknown" ));
        break;
    
    } /* switch ( pMessage->MsgTyp ) */
    
    TRACE (( 1, "Application Parser End (AppliState : %d)", AppliState ));
    
    return OK;
}








/***************************************************************************/
/*  Function   : parse_ResponseToEmbedded                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : treat response to embedded                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Buffer            | X |   |   |  buffer to treat                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void parse_ResponseToEmbedded( ascii * Buffer )
{
    switch ( AppliState )
    {
        case APP_ST_INIT :
            /* Response to initialization command */
            if ( STR_CMP ( Buffer + 2, "+WSTR: " ) )
            {
                /* Status request response "\r\n+WSTR: 1,X\r\n" */
                if ( Buffer[ 11 ] == '2' )
                {
                    /* "+WSTR: 1,2" -> initialization complete */
                    /* Wait Tel Command */
                    AppliState = APP_ST_WAIT_TEL_CMD;
                }
                else
                {
                    /* Initialization not complete : wait +WIND: 4 unsolicited */
                    AppliState = APP_ST_WAIT_WIND4;
                }
            }
            else
            {
                /* OK response : do not care */
            }
        break;
        
        case APP_ST_CGMR :
            /* Response to at+cgmr command */
            if ( !STR_CMP ( Buffer + 2, "OK" ) )
            {
                /* Version Label */
                /* \r\nXXX_09gg.2xx or .3xx */
                msg_StartGpio_t MsgBody;
                
                /* Switch on product type */
                switch ( get_product ( Buffer ) )
                {
                    case PRODUCT_Q24X0 :
                    case PRODUCT_Q24X6 :
                        TRACE (( 2, "Q24X6 Quik module" ));
                        MsgBody.GpioLabel = WM_IO_Q24X6_GPIO_0;
                    break;

                    case PRODUCT_Q25X1 :
                        TRACE (( 2, "Q25X1 Quik module" ));
                        MsgBody.GpioLabel = WM_IO_Q25X1_GPIO_0;
                    break;
                    
                    case PRODUCT_Q2XX3 :
                        TRACE (( 2, "Q24X3 or Q23X3 Quik module" ));
                        MsgBody.GpioLabel = WM_IO_Q24X3_GPIO_0;
                    break;

                    case PRODUCT_P32X6 :
                        TRACE (( 2, "P32X6 Pac module" ));
                        MsgBody.GpioLabel = WM_IO_P32X6_GPIO_0;
                    break;

                    case PRODUCT_P3XX3 :
                        TRACE (( 2, "P32X3 or P31X3 Pac module" ));
                        MsgBody.GpioLabel = WM_IO_P32X3_GPIO_0;
                    break;
                    
                    case PRODUCT_P51X6 :
                        TRACE (( 2, "P51X6 Pac module" ));
                        MsgBody.GpioLabel = WM_IO_P51X6_GPIO_0;
                    break;
                }
                
                /* Send Startup message to Gpio task */
                wm_osSendMsg ( WM_OS_TASK_2, MSG_START_GPIO_POLLING, sizeof ( msg_StartGpio_t ), &MsgBody );
                AppliState = APP_ST_READ_GPIO;
            }
            else
            {
                /* OK response : do not care */
            }
        break;
        
        case APP_ST_CMGS_WAIT_OK :
            if ( STR_CMP ( Buffer + 2, "OK" ) )
            {
                /* SMS correctly sent */
                TRACE (( 2, "Report SMS OK" ));
                wm_atSendUnsolicitedExternalApp ( 20, "\r\nReport SMS Sent\r\n" );
            }
            else
            {
                /* SMS error */
                TRACE (( 2, "Report SMS error" ));
                wm_atSendUnsolicitedExternalApp ( 24, "\r\nReport SMS not sent\r\n" );
            }
            
            /* Reset State */
            AppliState = APP_ST_READ_GPIO;
            
            /* Subscribe to intermediates in broadcast mode */
            INT_BRD;
        break;
        
        default :
            TRACE (( 1, "No treatment" ));
        break;
    }
}









/***************************************************************************/
/*  Function   : parse_UnsolicitedToEmbedded                               */
/*-------------------------------------------------------------------------*/
/*  Object     : treat unsolicited to embedded                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Buffer            | X |   |   |  buffer to treat                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void parse_UnsolicitedToEmbedded( ascii * Buffer )
{
    switch ( AppliState )
    {
        case APP_ST_WAIT_WIND4 :
            if ( STR_CMP ( Buffer + 2, "+WIND: 4" ) )
            {
                /* Initialization complete */
                /* Wait Tel Command */
                AppliState = APP_ST_WAIT_TEL_CMD;
            }
        break;
        
        default :
            TRACE (( 1, "No treatment" ));
        break;
    }
}












/***************************************************************************/
/*  Function   : parse_IntermediateToEmbedded                              */
/*-------------------------------------------------------------------------*/
/*  Object     : treat intermediate to embedded                            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Buffer            | X |   |   |  buffer to treat                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void parse_IntermediateToEmbedded( ascii * Buffer )
{
    switch ( AppliState )
    {
        case APP_ST_CMGS :
            if ( STR_CMP ( Buffer + 2, "> " ) )
            {
                /* Enter SMS text */
                ascii TxtStr [ 100 ];
                wm_sprintf ( TxtStr, "New gpio value : %d\x1a", LastValue );
                SND_CMD ( TxtStr );
                AppliState = APP_ST_CMGS_WAIT_OK;
            }
        break;
        
        default :
            TRACE (( 1, "No treatment" ));
        break;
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
void parse_PreCommandToEmbedded( ascii * Buffer )
{
    if ( STR_CMP ( Buffer, "AT+TEL=" ) )
    {
        TRACE (( 2, "AT+TEL command" ));
        
        /* AT+TEL command */
        switch ( AppliState )
        {
            case APP_ST_WAIT_TEL_CMD :
            {
                /* Get Phone Number */
                ascii TelBuffer [ 50 ];
                wm_strGetParameterString ( TelBuffer, Buffer, 1 );
                
                /* Check Phone Number */
                if ( !wm_isphonestring ( TelBuffer ) )
                {
                    TRACE (( 2, "Phone number has a bad format" ));
                    SND_RSP( "\r\nERROR\r\n" );
                }
                else
                {
                    /* Store Phone Number */
                    wm_strcpy ( PhoneNumber, TelBuffer );
                    TRACE (( 2, "Phone number is OK" ));
                    SND_RSP( "\r\nOK\r\n" );
                    
                    /* Send AT+CGMR */
                    SND_CMD ( "at+cgmr\r" );
                    AppliState = APP_ST_CGMR;
                }
            }
            break;
            
            default :
                /* Reply ERROR */
                TRACE (( 2, "Wrong state for AT+TEL" ));
                SND_RSP( "\r\nERROR\r\n" );
            break;
        }
    }
    else
    {
        /* Other commands : transmit to AT */
        SND_CMD_EXT ( Buffer );
    }
}


/***************************************************************************/
/*  Function   : GetAppliState                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Return current Application state for other tasks          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
AppliState_t GetAppliState ( void )
{
    // Just return current Applistate
    return AppliState;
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
{ wm_apmCustomStackSize, wm_apmCustomStack2, GpioInit,        GpioParser        },
{ 0, NULL, NULL, NULL }
};
