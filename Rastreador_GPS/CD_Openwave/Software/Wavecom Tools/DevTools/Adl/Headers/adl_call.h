/********************************************************************************************/
/*  adl_call.h   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/*  File       : adl_call.h                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL functions dealing with call service                   */
/*                                                                         */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_call.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  27.09.04 | DPO    | 1.7            | * New events for Call Setup errors 
 * ----------+--------+----------------+-------------------------------------
 *  30.07.03 | dpo    | 1.6            | * New unsubscribe API * New answer 
 *           |        |                | API * New events                   
 * ----------+--------+----------------+-------------------------------------
 *  12.06.03 | dpo    | 1.5            | * New DATA_FLAG constant           
 * ----------+--------+----------------+-------------------------------------
 *  06.06.03 | dpo    | 1.4            | * Call handler prototype update    
 * ----------+--------+----------------+-------------------------------------
 *  13.12.02 | fdn    | 1.3            | * Now Call ID is available         
 * ----------+--------+----------------+-------------------------------------
 *  06.11.02 | dpo    | 1.2            | * New ADL_CALL_EVENT_ANSWER_OK_AUTO
 *           |        |                |  event on autoanswer               
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_CALL_H__
#define __ADL_CALL_H__

/*********/
/* Types */
/*********/

typedef s8 ( * adl_callHdlr_f ) ( u16 Event, u32 Call_ID );


/*************/
/* Constants */
/*************/

/* Call mode */
#define ADL_CALL_MODE_VOICE           0x00
#define ADL_CALL_MODE_DATA            0x01

/* Events */
enum
{
	ADL_CALL_EVENT_RING_VOICE,          // 0
	ADL_CALL_EVENT_RING_DATA,
	ADL_CALL_EVENT_NEW_ID,
	ADL_CALL_EVENT_RELEASE_ID,
	ADL_CALL_EVENT_ALERTING,
	ADL_CALL_EVENT_NO_CARRIER,          // 5
	ADL_CALL_EVENT_NO_ANSWER,
	ADL_CALL_EVENT_BUSY,
	ADL_CALL_EVENT_SETUP_OK,
	ADL_CALL_EVENT_ANSWER_OK,
	ADL_CALL_EVENT_HANGUP_OK,           // 10
	ADL_CALL_EVENT_SETUP_OK_FROM_EXT,
	ADL_CALL_EVENT_ANSWER_OK_FROM_EXT,
	ADL_CALL_EVENT_HANGUP_OK_FROM_EXT,
	ADL_CALL_EVENT_AUDIO_OPENNED,
	ADL_CALL_EVENT_ANSWER_OK_AUTO,      // 15
	ADL_CALL_EVENT_RING_GPRS,
	ADL_CALL_EVENT_SETUP_FROM_EXT,
    ADL_CALL_EVENT_SETUP_ERROR_NO_SIM,
    ADL_CALL_EVENT_SETUP_ERROR_PIN_NOT_READY,
    ADL_CALL_EVENT_SETUP_ERROR          // 20
};

/* Flags */
#define ADL_CALL_DATA_FLAG  0x80000000
#define ADL_CALL_GPRS_FLAG  0x40000000

/* Value returned by the handler */
enum
{
    ADL_CALL_FORWARD,
    ADL_CALL_NO_FORWARD,
    ADL_CALL_NO_FORWARD_ATH,
    ADL_CALL_NO_FORWARD_ATA
};


/*************/
/* Functions */
/*************/

/***************************************************************************/
/*  Function   : adl_callSubscribe                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to the call service                             */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CallHandler       | x |   |   | Call handler                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_callSubscribe ( adl_callHdlr_f CallHandler );


/***************************************************************************/
/*  Function   : adl_callUnsubscribe                                       */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from the call service                         */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handler is unknown*/
/*               ADL_RET_ERR_NOT_SUBSCRIBED if the service is not          */
/*                                          subscribed                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CallHandle        | x |   |   | Call handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_callUnsubscribe ( adl_callHdlr_f CallHandler );

/***************************************************************************/
/*  Function   : adl_callSetup                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Setup a call                                              */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  PhoneNum          | x |   |   | Phone number to dial                   */
/*--------------------+---+---+---+----------------------------------------*/
/*  Mode              | x |   |   | Call mode                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_callSetup ( ascii * PhoneNum, u8 Mode );

/***************************************************************************/
/*  Function   : adl_callHangup                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Hangup a call                                             */
/*                                                                         */
/*  Return     : OK                                                        */
/*                                                                         */
/***************************************************************************/
s8 adl_callHangup ( void );

/***************************************************************************/
/*  Function   : adl_callAnswer                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Answer a call                                             */
/*                                                                         */
/*  Return     : OK                                                        */
/*                                                                         */
/***************************************************************************/
s8 adl_callAnswer ( void );

#endif
