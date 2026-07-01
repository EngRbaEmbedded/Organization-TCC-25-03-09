/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_ping.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:54 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_ping.h   -  Copyright eDevice (c) 2003                                               */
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
//*****************************************************************************
//
//                         e d _ p i n g . h
//
//  PING service interface.
//
//                                                  Created CB Aug/12/2003
//                                                                        
// Copyright 2003 eDevice, Inc.PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.
//*****************************************************************************

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  Aug.12.03| CB     | 00.01          | Initial revision.                  
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_PING_H__
#define __ED_PING_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define PING_STRMAXSIZE     120 // Max string length.



/**************/
/* Types      */
/**************/

// PING settings structure.
typedef struct
{
  u8    PingDelay;                      // Max delay, in seconds, during which the 
                                        // ping service will wait for an echo reply. 
  ascii PingRemote[PING_STRMAXSIZE+1];  // Remote host address in dotted-decimal notation
                                        // or alphanumeric ascii text string if DNS is 
                                        // available (up to PING_STRMAXSIZE characters).
}ed_PINGSetupParams_t;



/**************/
/* Prototypes */
/**************/

/****************************************************************************/
/*  Function   : ed_PINGSetConfig                                           */
/*--------------------------------------------------------------------------*/
/*  Object     : Set the PING settings.                                     */
/*                                                                          */
/*  Return     : 0 on success                                               */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init  */
/*                               function ed_Init() has not been called.    */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL  */
/*                                  pointer).                               */
/*               ED_ERR_PARAM_BAD_VALUE one of the parameters has an        */
/*                                      invalid value.                      */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too  */
/*                                     long.                                */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.                */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  Params            | x |   |   | Settings parameter                      */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
s8 ed_PINGSetConfig( ed_PINGSetupParams_t *Params );


/****************************************************************************/
/*  Function   : ed_PINGGetConfig                                           */
/*--------------------------------------------------------------------------*/
/*  Object     : Get the PING settings.                                     */
/*                                                                          */
/*  Return     : 0 on success                                               */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init  */
/*                               function ed_Init() has not been called.    */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL) */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  Params            |   | x |   | Settings parameters                     */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
s8 ed_PINGGetConfig( ed_PINGSetupParams_t *Params );


/*****************************************************************************/
/*  Function   : ed_PingEchoRequest                                          */
/*---------------------------------------------------------------------------*/
/*  Object     : Issues one echo request to the host specified in the PING   */
/*               settings. Starts a task to wait for an echo reply for a     */
/*               delay specified in the PING setting.                        */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if one of the input parameter is         */
/*                                  invalid.                                 */
/*               ED_ERR_STACK_BAD_CONFIG: Bad parameter configuration to     */
/*                                        retrieve an email.                 */
/*               ED_ERR_PHY_NOT_ACTIVATED the eDLib network connection is    */
/*                                        not active.                        */
/*               ED_ERR_STACK_BUSY one of the eDLib services is already      */
/*                                 active.                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib    */
/*                    |   |   |   | if an echo reply is received, or if an   */
/*                    |   |   |   | error occurs.                            */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_PingEchoRequest( ed_ResponseCbk_f pfResponseCbk);


/****************************************************************************/
/*  Function   : ed_PINGReset                                               */
/*--------------------------------------------------------------------------*/
/*  Object     :  Two purposes function:                                    */
/*                (*) resets the ICMP seqnum header field to 0.             */
/*                (*) stops the PING service if it is active.               */
/*                                                                          */
/*  Return     : 0 on success                                               */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init  */
/*                               function ed_Init() has not been called.    */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  None              |   |   |   |                                         */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
s8 ed_PingReset( void );


#endif // __ED_PING_H__

//*** END OF FILE *************************************************************