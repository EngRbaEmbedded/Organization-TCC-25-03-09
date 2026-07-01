/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_dns.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:54 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_dns.h   -  Copyright eDevice (c) 2003                                                */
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
/*                         e d _ d n s . h                                              */
/*                                                                                      */
/*  DNS parameters interface.                                                           */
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

#ifndef __ED_DNS_H__
#define __ED_DNS_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/


#define DNS_IPADDRSTRMAXSIZE 15  // Max IP string length in dotted decimal format



/**************/
/* Types      */
/**************/

// Global PPP settings structure.
typedef struct 
{
  ascii DnsServ1[DNS_IPADDRSTRMAXSIZE+1]; // Primary DNS server address

  ascii DnsServ2[DNS_IPADDRSTRMAXSIZE+1]; // Secondary DNS server address
  
}ed_dnsSetupParams_t;


/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ed_DnsSetConfig                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Set DNS settings                                          */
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
s8 ed_DnsSetConfig( ed_dnsSetupParams_t *Params );


/***************************************************************************/
/*  Function   : ed_DnsGetConfig                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Get DNS settings                                          */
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
s8 ed_DnsGetConfig( ed_dnsSetupParams_t *Params );


#endif // __ED_DNS_H__

//*** END OF FILE *************************************************************