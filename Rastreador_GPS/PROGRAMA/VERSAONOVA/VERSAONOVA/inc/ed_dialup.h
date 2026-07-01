/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_dialup.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:52 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_dialup.h   -  Copyright eDevice (c) 2003                                             */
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
/*                         e d _ d i a l u p . h                                        */
/*                                                                                      */
/*  DialUp parameters interface.                                                        */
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

#ifndef __ED_DIALUP_H__
#define __ED_DIALUP_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define DIALUP_STRMAXSIZE 64  // Max string length for authentication strings.



/**************/
/* Types      */
/**************/

// Global DIALUP settings structure.
typedef struct 
{
  u8    DialSelect;                   // Select the number to establish Internet connection

  ascii DialN1[DIALUP_STRMAXSIZE+1];  // DialUp phone numbers. Selected with DialSelect field
  ascii DialN2[DIALUP_STRMAXSIZE+1];  

  ascii IspUn[DIALUP_STRMAXSIZE+1];   // User name of the ISP account
  ascii IspPw[DIALUP_STRMAXSIZE+1];   // Password associated with the DialUp user name

  u8    RedialCount;                  // Counter of redial if unsuccessful connection
  u8    RedialDelay;                  // Delay between 2 redials if unsuccessful connection

  u8    PhyTimeout;                   // Timeout if inactivity
  
} ed_dialupSetupParams_t;

// IP connection informations structure
typedef struct 
{
  u32   LocalIP;  // Local IP address of the MS only if is activated else 0
  u32   DistantIP;// Distant IP address only if is activated else 0
  u32   Gateway;  // Gateway IP address only if is activated else 0

} ed_dialupIPInfos_t;


// General informations structure
typedef enum 
{
  ED_INIT,
  ED_NO_SERVICE,
  ED_IDLE,
  ED_STARTING,
  ED_DIALING,
  ED_AUTHENTICATING,
  ED_CONNECTED,
  ED_DISCONNECTING,
} ed_state_e;

typedef struct 
{
  ed_state_e  State;    // Current state of eDlib
  ascii       Version[100];
} ed_dialupGenInfos_t;


/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ed_DialupSetConfig                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Set Dialup settings                                       */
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
s8 ed_DialupSetConfig( ed_dialupSetupParams_t *Params );


/***************************************************************************/
/*  Function   : ed_DialupGetConfig                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Get Dialup settings                                       */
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
s8 ed_DialupGetConfig( ed_dialupSetupParams_t *Params );

/***************************************************************************/
/*  Function   : ed_DialupConnectionStart                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Activates a physical connection (GSM or GPRS)             */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NOT_INIT                                           */
/*                   The eDLib cannot be used because its init function    */
/*                   ed_Init() has not been called yet.                    */
/*               ED_ERR_PIN_NOT_ENTERED                                    */
/*                   If the PIN is not already entered.                    */
/*               ED_ERR_NETWORK_KO                                         */
/*                   The product is not registered on the network.         */
/*               ED_ERR_INVALID_ARG                                        */
/*                   in case of argument is invalid (NULL pointer)         */
/*               ED_ERR_NO_GPRS                                            */
/*                   If the GPRS service is not supported by the product.  */
/*               ED_ERR_MODEM_RUNNING                                      */
/*                   GSM/GPRS module is already running                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib  */
/*                    |   |   |   | once intermediate and final result are */
/*                    |   |   |   | sent or if an error occurs             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_DialupConnectionStart(ed_ResponseCbk_f pfResponseCbk );

/***************************************************************************/
/*  Function   : ed_DialupConnectionStop                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Deactivates a physical connection (GSM or GPRS)           */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NOT_INIT                                           */
/*                   The eDLib cannot be used because its init function    */
/*                   ed_Init() has not been called yet.                    */
/*               ED_ERR_INVALID_ARG                                        */
/*                   in case of argument is invalid (NULL pointer)         */
/*               ED_ERR_PHY_NOT_ACTIVATED :                                */
/*                   The eDLib network connection is not active            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib  */
/*                    |   |   |   | once intermediate and final result are */
/*                    |   |   |   | sent or if an error occurs             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_DialupConnectionStop(ed_ResponseCbk_f pfResponseCbk );

/***************************************************************************/
/*  Function   : ed_DialupGetIpInformations                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Get current IP informations of eDlib                      */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NOT_INIT                                           */
/*                   The eDLib cannot be used because its init function    */
/*                   ed_Init() has not been called yet.                    */
/*               ED_ERR_INVALID_ARG                                        */
/*                   in case of argument is invalid (NULL pointer)         */
/*               ED_ERR_PHY_NOT_ACTIVATED :                                */
/*                   The eDLib network connection is not active            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Infos             | x | x |   | IP Informations                        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_DialupGetIpInformations(ed_dialupIPInfos_t * Infos );

/***************************************************************************/
/*  Function   : ed_DialupGetGeneralInformations                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Get current general informations of eDlib                 */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NOT_INIT                                           */
/*                   The eDLib cannot be used because its init function    */
/*                   ed_Init() has not been called yet.                    */
/*               ED_ERR_INVALID_ARG                                        */
/*                   in case of argument is invalid (NULL pointer)         */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Infos             | x | x |   | General informations from eDlib        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_DialupGetGeneralInformations(ed_dialupGenInfos_t * Infos );


#endif // __ED_DIALUP_H__

//*** END OF FILE *************************************************************