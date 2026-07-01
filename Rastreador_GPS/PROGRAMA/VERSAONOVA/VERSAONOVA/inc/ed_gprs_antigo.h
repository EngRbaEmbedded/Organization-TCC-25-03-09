/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_gprs.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:54 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_gprs.h   -  Copyright eDevice (c) 2003                                               */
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
/*                         e d _ g p r s . h                                            */
/*                                                                                      */
/*  GPRS parameters interface.                                                          */
/*                                                                                      */
/*                                                            Created OJ May/14/2003    */
/*                                                                                      */
/* Copyright  2003 eDevice, Inc.  PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.      */
/****************************************************************************************/

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 * May 14 03 | OJ     | 00.01          | Initial revision                    
 * May.09.05 | OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_GPRS_H__
#define __ED_GPRS_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define GPRS_AUTHSTRMAXSIZE 50  // Max string length for authentication strings.

#define GPRS_STRMAXSIZE 100  // Max string length



/**************/
/* Types      */
/**************/

// Global GPRS settings structure.
typedef struct 
{
  u8    Cid;
  u8    Mode;

  ascii ApnServ[GPRS_STRMAXSIZE+1];
  ascii ApnUn[GPRS_AUTHSTRMAXSIZE+1];
  ascii ApnPw[GPRS_AUTHSTRMAXSIZE+1];
  
}ed_gprsSetupParams_t;


/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ed_gprsSetConfig                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Set GPRS settings                                         */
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
s8 ed_GprsSetConfig( ed_gprsSetupParams_t *Params );


/***************************************************************************/
/*  Function   : ed_GprsGetConfig                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Get GPRS settings                                         */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)*/
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x | x |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_GprsGetConfig( ed_gprsSetupParams_t *Params );


#endif // __ED_GPRS_H__

//*** END OF FILE *************************************************************