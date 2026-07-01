/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_answer.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:52 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_answer.h   -  Copyright eDevice (c) 2003                                             */
/*                                                                                          */
/*                                                                                          */
/* DISCLAIMER OF WARRANTY                                                                   */
/* ======================                                                                   */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by eDevice in relation to the Software of the uses to which it may be put by you,        */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. eDevice shall furthermore be under no obligation           */
/* to provide support of any nature for the Software and the Documentation.                 */
/*                                                                                          */
/* LIMIT OF LIABILITY                                                                       */
/* ==================                                                                       */
/* In no event shall eDevice be liable for any loss or damages whatsoever or howsoever      */
/* caused arising directly or indirectly in connection with this licence, the Software,     */
/* its use or otherwise except to the extent that such liability may not be lawfully        */
/* excluded. Notwithstanding the generality of the foregoing, eDevice expressly             */
/* excludes liability for indirect, special, incidental or consequential loss or damage     */
/* which may arise in respect of the Software or its use, or in respect of other equipment  */
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.  */
/*                                                                                          */
/********************************************************************************************/

/****************************************************************************************/
/*                                                                                      */
/*                         e d _ a n s w e r . h                                        */
/*                                                                                      */
/*  Answer incoming calls parameters interface.                                                        */
/*                                                                                      */
/*                                                            Created OJ May/14/2003    */
/*                                                                                      */
/* Copyright  2003 eDevice, Inc.  PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.      */
/****************************************************************************************/

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  May.14.03| OJ     | 00.01          | Initial revision.                  
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_ANSWER_H__
#define __ED_ANSWER_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define ANSWER_STRMAXSIZE 64  // Max string length



/**************/
/* Types      */
/**************/

// Global ANSWER settings structure.
typedef struct 
{

  u8                AnswerMode;
  u8                CallbackTimer;
  ascii             CallScreenNum[ANSWER_STRMAXSIZE+1];
  u8                RingCount;
  ed_ResponseCbk_f  ResponseCbk;
  
} ed_answerSetupParams_t;


/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ed_AnswerSetConfig                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Set Answer parameters                                     */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL */
/*                                  pointer).                              */
/*               ED_ERR_PARAM_BAD_VALUE The input Params->Id field value   */
/*                                      is invalid.                        */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too */
/*                                     long.                               */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.               */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x |   |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_AnswerSetConfig( ed_answerSetupParams_t *Params );


/***************************************************************************/
/*  Function   : ed_AnswerGetConfig                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Get Answer settings                                       */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)*/
/*               ED_ERR_PARAM_BAD_VALUE The input Params->Id field value   */
/*                                      is invalid.                        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x | x |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_AnswerGetConfig( ed_answerSetupParams_t *Params );

/***************************************************************************/
/*  Function   : ed_Accept                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Accept manually an incoming call                          */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)*/
/*               ED_ERR_MODEM_RUNNING if GSM/GPRS module is already running*/
/*               ED_ERR_INVALID_RING_TYPE in case of invalid ring type     */
/*                                (voice or undefined incoming call        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response Callback                      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_Accept(ed_ResponseCbk_f pfResponseCbk );


#endif // __ED_ANSWER_H__

//*** END OF FILE *************************************************************