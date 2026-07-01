/********************************************************************************************/
/*  Telemetry.h   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/*  File       : Telemetry.h                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Telemetry\inc\telemetry.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.10.03 | dpo    | 1.2            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.1            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  22.11.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


#ifndef __APPLI_H__
#define __APPLI_H__                                                        


/* ------------------------------------------------------------------ */
/*                              Timer                                 */
/* ------------------------------------------------------------------ */

#define GPIO_POLLING_TIMER  0



/* ------------------------------------------------------------------ */
/*                              Messages                              */
/* ------------------------------------------------------------------ */

#define MSG_START_GPIO_POLLING  0   // Start Gpio polling message
#define MSG_SEND_SMS_REPORT     1   // Send SMS report message

// Messages structures
typedef struct
{
    u32 GpioLabel;
} msg_StartGpio_t;

typedef struct
{
    u8  NewReadValue;
} msg_SendSms_t;



/* ------------------------------------------------------------------- */
/*                              Types                                  */
/* ------------------------------------------------------------------- */

/**********************/
/* Application States */
/**********************/
typedef enum
{
    APP_ST_INIT,
    APP_ST_WAIT_WIND4,
    APP_ST_WAIT_TEL_CMD,
    APP_ST_CGMR,
    APP_ST_READ_GPIO,
    APP_ST_CMGS,
    APP_ST_CMGS_WAIT_OK
} AppliState_t;



/* ------------------------------------------------------------------- */
/*                             Prototypes                              */
/* ------------------------------------------------------------------- */
void parse_ResponseToEmbedded       ( ascii * Buffer );
void parse_UnsolicitedToEmbedded    ( ascii * Buffer );
void parse_IntermediateToEmbedded   ( ascii * Buffer );
void parse_PreCommandToEmbedded     ( ascii * Buffer );
void parse_Timer                    ( u8 TimerId );
AppliState_t GetAppliState          ( void );

s32 GpioParser( wm_apmMsg_t * pMessage );
s32 GpioInit( wm_apmInitType_e InitType );




#endif /* __APPLI_H__ */

