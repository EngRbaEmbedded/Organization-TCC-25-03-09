/********************************************************************************************/
/*  gpiotask.c   -  Copyright Wavecom S.A. (c) 2003                                         */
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
/*  File       : gpiotask.c                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Gpio polling task                                         */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Telemetry\src\gpiotask.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.10.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/



/* -------- */
/* includes */
/* -------- */

#include "wm_types.h"
#include "wm_apm.h"
#include "telemetry.h"
#include "get_product.h"
#include "at_send.h"


/* ------------------------------------------------------------------- */
/*                              Variables                              */
/* ------------------------------------------------------------------- */
static s32  IOHandle;           // Gpio Allocated Handle
static u32  IOLabel;            // Gpio Label to read
static u8   IOLastValue = 2;    // Gpio last read value




/***************************************************************************/
/*  Function   : GpioInit                                                  */
/*-------------------------------------------------------------------------*/
/*  Objet      : Gpio Task initialisation                                  */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Init              |   |   |   |  Application start mode reason         */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s32 GpioInit( wm_apmInitType_e InitType )
{
    TRACE (( 1, "Gpio task startup : wait for START msg" ));
    
    return OK;
}




/***************************************************************************/
/*  Function   : GpioParser                                                */
/*-------------------------------------------------------------------------*/
/*  Objet      : Gpio task body                                            */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s32 GpioParser( wm_apmMsg_t * pMessage )
{
    TRACE (( 1, "Gpio task Parser (Message type %d, AppliState : %d)", pMessage->MsgTyp, GetAppliState() ));
    
    /* Message Parser */
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /* =============== */
            TRACE (( 1, "-> Timer" ));
            parse_Timer ( pMessage->Body.OSTimer.Ident );
        break;
        
        case WM_USER_MSG_BASE | MSG_START_GPIO_POLLING :
        {
            wm_ioConfig_t IOConfig;
            
            // Startup Gpio polling
            TRACE (( 2, "-> Startup Gpio polling" ));
            
            /* Fill Config structure */
            IOConfig.eLabel.Q24X6_Label = IOLabel = (( msg_StartGpio_t * )( pMessage->Body.UserMsg ))->GpioLabel;
            IOConfig.eDirection = WM_IO_INPUT;
            
            /* Allocate Gpio */
            IOHandle = wm_ioAllocate ( 1, &IOConfig );
            TRACE (( 2, "Gpio Handle : %d", IOHandle ));
            
            wm_osStartTimer ( GPIO_POLLING_TIMER, TRUE, 30 );
        }
        break;

        default :
            /* =============== */
            TRACE (( 1, "-> Unknown" ));
        break;
    
    } /* switch ( pMessage->MsgTyp ) */
    
    TRACE (( 1, "Gpio task Parser End (AppliState : %d)", GetAppliState() ));
    
    return OK;
}








/***************************************************************************/
/*  Function   : parse_Timer                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : treat Timer                                               */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  TimerId           | X |   |   |  Timer ID to treat                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void parse_Timer( u8 TimerId )
{
    switch ( GetAppliState() )
    {
        case APP_ST_READ_GPIO :
            if ( TimerId == GPIO_POLLING_TIMER )
            {
                /* Read Gpio */
                s32 ReadValue = wm_ioSingleRead ( IOHandle, IOLabel );
                TRACE (( 2, "Gpio read value : %d", ReadValue ));
                
                /* Check value */
                if ( ( ReadValue >= 0 )
                  && ( ReadValue != IOLastValue ) )
                {
                    ascii UnsStr [ 100 ];
                    msg_SendSms_t MsgBody;
                    
                    /* New Gpio Value */
                    TRACE (( 2, "New Value !" ));
                    IOLastValue = ReadValue;
                    wm_sprintf ( UnsStr, "\r\nNew gpio read value : %d\r\n", ReadValue );
                    wm_atSendUnsolicitedExternalApp ( ( u16 ) ( wm_strlen ( UnsStr ) + 1 ), UnsStr );
                    
                    /* Send Report SMS message */
                    MsgBody.NewReadValue = IOLastValue;
                    wm_osSendMsg ( WM_OS_TASK_1, MSG_SEND_SMS_REPORT, sizeof ( msg_SendSms_t ), &MsgBody );
                }
            }
        break;
        
        default :
            TRACE (( 1, "No treatment" ));
        break;
    }
}
