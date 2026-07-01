/********************************************************************************************/
/*  Appli.h   -  Copyright Wavecom S.A. (c) 2002                                            */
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
/*  File       : Appli.h                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Sms_And_Recall_Cooperative\inc\appli.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.10.03 | dpo    | 1.2            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.1            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  07.11.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


#ifndef __APPLI_H__
#define __APPLI_H__                                                        


/* ------------------------------------------------------------------ */
/*                              Timer                                 */
/* ------------------------------------------------------------------ */

#define WAIT_CMD_TIME_OUT   0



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
    APP_ST_IDLE,
    APP_ST_SMS_READ,
    APP_ST_SMS_READ_OK,
    APP_ST_SMS_DELETE,
    APP_ST_SETUP_CALL,
    APP_ST_WAIT_RECALL_CMD
} AppliState_t;



/* ------------------------------------------------------------------- */
/*                             Prototypes                              */
/* ------------------------------------------------------------------- */
void parse_ResponseToEmbedded       ( ascii * Buffer );
void parse_UnsolicitedToEmbedded    ( ascii * Buffer );
void parse_IntermediateToEmbedded   ( ascii * Buffer );
void parse_PreCommandToEmbedded     ( ascii * Buffer );
void parse_Timer                    ( u8 TimerId );



/* ------------------------------------------------------------------- */
/*                              Variables                              */
/* ------------------------------------------------------------------- */
AppliState_t    AppliState;             // Application Main State
ascii           SmsNumber[ 5 ];         // Sms received number in SIM memory
ascii           SmsPhoneNumber[ 21 ];   // Incoming SMS phone number


#endif /* __APPLI_H__ */

