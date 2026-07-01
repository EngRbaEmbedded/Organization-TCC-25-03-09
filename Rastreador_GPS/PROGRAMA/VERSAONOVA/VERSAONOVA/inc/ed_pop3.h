/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_pop3.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:56 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_pop3.h   -  Copyright eDevice (c) 2003                                               */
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
//                         e d _ p o p 3 . h
//
//  POP3 e-mail services interface.
//
//                                                  Created CB May/12/2003
//                                                                        
// Copyright 2003 eDevice, Inc.PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.
//*****************************************************************************

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  May.12.03| CB     | 00.01          | Initial revision.                  
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_POP3_H__
#define __ED_POP3_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define POP3_STRMAXSIZE     120 // Max string length.

#define POP3_AUTHSTRMAXSIZE 64  // Max string length for authentication strings.



/**************/
/* Types      */
/**************/

// POP3 e-mail settings structure.
typedef struct
{
  u16   Pop3Port;                       // POP3 server port number.
  bool  bPop3HeaderMode;                // Flag set to get the e-mail header(1) or not(0).
  ascii Pop3Serv[POP3_STRMAXSIZE+1];    // POP3 server address in dotted-decimal notation
                                        // or alphanumeric ascii text string if DNS is 
                                        // available (up to POP3_STRMAXSIZE characters).
  ascii Pop3Un[POP3_AUTHSTRMAXSIZE+1];  // POP3 user name.
  ascii Pop3Pw[POP3_AUTHSTRMAXSIZE+1];  // POP3 password associated with the Pop3Un field.
}ed_POP3SetupParams_t;



/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ed_POP3SetConfig                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Set the POP3 e-mail settings.                             */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL */
/*                                  pointer).                              */
/*               ED_ERR_PARAM_BAD_VALUE one of the parameters has an       */
/*                                      invalid value.                     */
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
s8 ed_POP3SetConfig( ed_POP3SetupParams_t *Params );


/***************************************************************************/
/*  Function   : ed_POP3GetConfig                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Get the POP3 e-mail settings.                             */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)*/
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            |   | x |   | Settings parameters                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_POP3GetConfig( ed_POP3SetupParams_t *Params );


/*****************************************************************************/
/*  Function   : ed_GetMail                                                  */
/*---------------------------------------------------------------------------*/
/*  Object     : Initiate the retrieval of the first mail on the POP3        */
/*               account specified in the POP3 settings.                     */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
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
/*                    |   |   |   | once the POP3 connection is opened,      */
/*                    |   |   |   | or once the e-mail is fully retrieved,   */
/*                    |   |   |   | or if an error occurs.                   */
/*  pfDataHnd         | x |   |   | Data transfer callback called by the     */
/*                    |   |   |   | eDLib to give the email content to the   */
/*                    |   |   |   | eDLib user and to signify the end of the */
/*                    |   |   |   | transfer.                                */ 
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_GetMail( ed_ResponseCbk_f pfResponseCbk, ed_DataHandler_f pfDataHnd );



#endif // __ED_POP3_H__

//*** END OF FILE *************************************************************