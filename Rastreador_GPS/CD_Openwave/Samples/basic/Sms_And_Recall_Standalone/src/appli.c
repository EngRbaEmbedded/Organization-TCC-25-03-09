/********************************************************************************************/
/*  Appli.c   -  Copyright Wavecom S.A. (c) 2002                                            */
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
/*  File       : Appli.c                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : SMS and Recall sample application - Standalone Mode       */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\Open-AT\Sms_And_Recall_Standalone\src\appli.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.2            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  23.10.03 | dpo    | 1.1            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  07.11.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/



/* -------- */
/* includes */
/* -------- */

#include "wm_types.h"
#include "wm_apm.h"
#include "appli.h"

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
s32 wm_apmAppliInit( wm_apmInitType_e InitType )
{
    TRACE (( 1, "Application Initialization (type %d)", InitType ));
    
    /* Subscriptions */
    /* - Intermediates */
    wm_atIntermediateSubscription ( WM_AT_INTERMEDIATE_TO_EMBEDDED );
    /* - Unsolicited */
    wm_atUnsolicitedSubscription ( WM_AT_UNSOLICITED_TO_EMBEDDED );
    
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
                    /* Go to IDLE, to wait an incoming SMS */
                    AppliState = APP_ST_IDLE;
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
        
        case APP_ST_SMS_READ :
            /* Response to SMS read : Text */
            /* Check for SMS text */
            if ( STR_CMP ( Buffer, "Recall me" ) )
            {
                /* Text OK, wait for OK response */
                AppliState = APP_ST_SMS_READ_OK;
            }
            else
            {
                /* Wrong Text, return to IDLE (do not care OK response) */
                AppliState = APP_ST_IDLE;
            }
        break;
        
        case APP_ST_SMS_READ_OK :
        {
            /* OK response to SMS read */
            /* Delete SMS */
            ascii StrCmd[ 15 ];
            wm_strcpy ( StrCmd, "at+cmgd=" );
            wm_strcat ( StrCmd, SmsNumber );
            SND_CMD ( StrCmd );
            AppliState = APP_ST_SMS_DELETE;
        }
        break;
        
        case APP_ST_SMS_DELETE :
        {
            /* OK response to SMS delete */
            /* Setup call */
            ascii StrCmd[ 30 ];
            wm_strcpy ( StrCmd, "atd" );
            wm_strcat ( StrCmd, SmsPhoneNumber );
            wm_strcat ( StrCmd, ";\r" );
            SND_CMD ( StrCmd );
            AppliState = APP_ST_SETUP_CALL;
        }
        break;
        
        case APP_ST_SETUP_CALL :
            /* Response to ATD command */
            /* return to IDLE */
            AppliState = APP_ST_IDLE;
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
                /* Go to IDLE, to wait an incoming SMS */
                AppliState = APP_ST_IDLE;
            }
        break;
        
        case APP_ST_IDLE :
            if ( STR_CMP ( Buffer + 2, "+CMTI: " ) )
            {
                ascii StrCmd[ 15 ];
                
                /* "\r\n+CMTI: "SM",X\r\n" -> Incoming SMS */
                
                /* Get SMS number */
                wm_strcpy ( SmsNumber, Buffer + 14 );
                SmsNumber[ wm_strlen ( SmsNumber ) - 1 ] = 0;
                TRACE (( 4, "Incoming SMS Number" ));
                TRACE (( 4, SmsNumber ));
                
                /* Read SMS */
                AppliState = APP_ST_SMS_READ;
                wm_strcpy ( StrCmd, "at+cmgr=" );
                wm_strcat ( StrCmd, SmsNumber );
                SND_CMD ( StrCmd );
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
        case APP_ST_SMS_READ :
            if ( STR_CMP ( Buffer, "+CMGR: " ) )
            {
                /* Read SMS response header -> "+CMGR: "REC UNREAD","XXXXXXXXX",...." */
                /* Get phone number to recall */
                u8  i = 21;
                while ( Buffer[ i ] != '"' )
                {
                    SmsPhoneNumber[ i - 21 ] = Buffer[ i ];
                    i++;
                }
                SmsPhoneNumber[ i - 21 ] = 0;
                
                TRACE (( 4, "Incoming SMS phone number" ));
                TRACE (( 4, SmsPhoneNumber ));
                
                /* Wait for response */
            }
        break;
        
        default :
            TRACE (( 1, "No treatment" ));
        break;
    }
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
