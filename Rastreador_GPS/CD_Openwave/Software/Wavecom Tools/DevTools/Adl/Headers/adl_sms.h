/********************************************************************************************/
/*  adl_sms.h   -  Copyright Wavecom S.A. (c) 2002                                          */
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
/*  File       : adl_sms.h                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL functions dealing with SMS service                    */
/*                                                                         */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_sms.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  30.07.03 | dpo    | 1.2            | * New unsubscribe API              
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_SMS_H__
#define __ADL_SMS_H__

/*********/
/* Types */
/*********/

typedef bool ( * adl_smsHdlr_f ) ( ascii * SmsTel, ascii * SmsTimeOrLength, ascii * SmsText );
typedef void ( * adl_smsCtrlHdlr_f ) ( u8 Event, u16 Nb );


/*************/
/* Constants */
/*************/

/* SMS mode */
#define ADL_SMS_MODE_PDU            0x00
#define ADL_SMS_MODE_TEXT           0x01

/* Events */
#define ADL_SMS_EVENT_SENDING_OK    0
#define ADL_SMS_EVENT_SENDING_ERROR 1
#define ADL_SMS_EVENT_SENDING_MR    2



/*************/
/* Functions */
/*************/

/***************************************************************************/
/*  Function   : adl_smsSubscribe                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to the SMS service                              */
/*                                                                         */
/*  Return     : Positive or null handle on success                        */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsHandler        | x |   |   | SMS handler                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsCtrlHandler    | x |   |   | SMS control handler                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  Mode              | x |   |   | SMS mode                               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_smsSubscribe( adl_smsHdlr_f SmsHandler, adl_smsCtrlHdlr_f SmsCtrlHandler, u8 Mode );



/***************************************************************************/
/*  Function   : adl_smsSend                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Send a SMS in text or PDU mode                            */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_UNKNOWN_HDL if handle is unknown              */
/*               ADL_RET_ERR_BAD_STATE if product is not ready to send SMS */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | SMS service handle                     */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsTel            | x |   |   | Destination address to send SMS        */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsText           | x |   |   | SMS text or PDU                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  Mode              | x |   |   | SMS mode                               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_smsSend( u8 Handle, ascii * SmsTel, ascii * SmsText, u8 Mode );



/***************************************************************************/
/*  Function   : adl_smsUnsubscribe                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from the SMS service                          */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handler is unknown*/
/*               ADL_RET_ERR_NOT_SUBSCRIBED if the service is not          */
/*                                          subscribed                     */
/*               ADL_RET_ERR_BAD_STATE if service is processing an SMS     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | SMS service handle                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_smsUnsubscribe( u8 Handle );

#endif
