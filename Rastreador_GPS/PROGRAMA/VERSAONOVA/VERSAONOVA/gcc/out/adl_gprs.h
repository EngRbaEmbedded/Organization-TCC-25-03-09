/********************************************************************************************/
/*  adl_gprs.h   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/*  File       : adl_gprs.h                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL functions dealing with gprs service                   */
/*                                                                         */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_gprs.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  30.07.03 | dpo    | 1.3            | * New unsubscribe API              
 * ----------+--------+----------------+-------------------------------------
 *  10.06.03 | dpo    | 1.2            | * Add UNREG events                 
 * ----------+--------+----------------+-------------------------------------
 *  15.05.03 | dpo    | 1.1            | * Add return codes information     
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_GPRS_H__
#define __ADL_GPRS_H__

/*********/
/* Types */
/*********/

typedef s8 (*adl_gprsHdlr_f)(u16 Event,u8 Cid);

#define ADL_GPRS_CID_NOT_DEFINED -3
#define ADL_NO_GPRS_SERVICE -4

#define ADL_CID_NOT_EXIST 5

/*************/
/* Constants */
/*************/


/* Events */
enum
{
    ADL_GPRS_EVENT_RING_GPRS,               // 0
    ADL_GPRS_EVENT_NW_CONTEXT_DEACT,
    ADL_GPRS_EVENT_ME_CONTEXT_DEACT,
    ADL_GPRS_EVENT_NW_DETACH,
    ADL_GPRS_EVENT_ME_DETACH,
    ADL_GPRS_EVENT_NW_CLASS_B,              // 5
    ADL_GPRS_EVENT_NW_CLASS_CG,
    ADL_GPRS_EVENT_NW_CLASS_CC,
    ADL_GPRS_EVENT_ME_CLASS_B,
    ADL_GPRS_EVENT_ME_CLASS_CG,
    ADL_GPRS_EVENT_ME_CLASS_CC,             // 10
    ADL_GPRS_EVENT_NO_CARRIER,
    ADL_GPRS_EVENT_DEACTIVATE_OK,
    ADL_GPRS_EVENT_DEACTIVATE_OK_FROM_EXT,
    ADL_GPRS_EVENT_ANSWER_OK,
    ADL_GPRS_EVENT_ANSWER_OK_FROM_EXT,      // 15
    ADL_GPRS_EVENT_ACTIVATE_OK,
    ADL_GPRS_EVENT_GPRS_DIAL_OK_FROM_EXT,
    ADL_GPRS_EVENT_ACTIVATE_OK_FROM_EXT,
    ADL_GPRS_EVENT_HANGUP_OK_FROM_EXT,
    ADL_GPRS_EVENT_DEACTIVATE_KO,           // 20
    ADL_GPRS_EVENT_DEACTIVATE_KO_FROM_EXT,
    ADL_GPRS_EVENT_ACTIVATE_KO_FROM_EXT,
    ADL_GPRS_EVENT_ACTIVATE_KO,
    ADL_GPRS_EVENT_ANSWER_OK_AUTO,
    ADL_GPRS_EVENT_SETUP_OK,                // 25
    ADL_GPRS_EVENT_SETUP_KO,
    ADL_GPRS_EVENT_ME_ATTACH,
    ADL_GPRS_EVENT_ME_UNREG,
    ADL_GPRS_EVENT_ME_UNREG_SEARCHING
};

/* Value returned by the handler */
enum
{
    ADL_GPRS_FORWARD,
    ADL_GPRS_NO_FORWARD,
    ADL_GPRS_NO_FORWARD_ATH,
    ADL_GPRS_NO_FORWARD_ATA
};


// Structure containing the parameters to setup a PDP context
typedef struct
{
    // Address of the Provider GPRS Gateway GGSN
    ascii* APN;
    // Login of the GPRS account	
    ascii* Login;
    // Password of the GPRS account
    ascii* Password;
    // Optional Fixed IP address of the MS
    ascii* FixedIP;	
}
adl_gprsSetupParams_t;


// Structure containing the informations of a Context Identifier
typedef struct
{
    // Local IP address of the MS (only if is activated, else 0)
    u32 LocalIP;
    // First DNS IP address (only if is activated, else 0) 
    u32 DNS1;
    // Second DNS IP address (only if is activated, else 0)
    u32 DNS2;
    // Gateway IP address (only if is activated, else 0)
    u32 Gateway;	
}
adl_gprsInfosCid_t;



/*************/
/* Functions */
/*************/

/***************************************************************************/
/*  Function   : adl_gprsSubscribe                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to the gprs service                             */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  GprsHandler       | x |   |   | Gprs handler                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_gprsSubscribe( adl_gprsHdlr_f );



/***************************************************************************/
/*  Function   : adl_gprsUnsubscribe                                       */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from the gprs service                         */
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
/*  GprsHandler       | x |   |   | Gprs handler                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_gprsUnsubscribe( adl_gprsHdlr_f );



/***************************************************************************/
/*  Function   : adl_gprsSetup                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Setup a PDP Context                                       */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_BAD_STATE if service is on processing         */
/*               ADL_RET_ERR_PIN_KO if PIN code is not entered or          */
/*                                  if "WIND: 4" event has not yet occured */
/*	             ADL_GPRS_CID_NOT_DEFINED if the Cid hasn't been setup     */
/*               ADL_NO_GPRS_SERVICE if the GPRS is not supported          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Cid               | x |   |   | Cid to Setup                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x |   |   | Struct with the parameters  for setup  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_gprsSetup(u8 , adl_gprsSetupParams_t );



/***************************************************************************/
/*  Function   : adl_gprsAct                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Activate a previously setup a PDP Context                 */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_BAD_STATE if service is on processing         */
/*               ADL_RET_ERR_PIN_KO if PIN code is not entered or          */
/*                                  if "WIND: 4" event has not yet occured */
/*	             ADL_GPRS_CID_NOT_DEFINED if the Cid hasn't been setup     */
/*               ADL_NO_GPRS_SERVICE if the GPRS is not supported          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Cid               | x |   |   | Cid to activate                        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_gprsAct(u8);



/***************************************************************************/
/*  Function   : adl_gprsDeact                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Deactivate a PDP context                                  */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_BAD_STATE if service is on processing         */
/*               ADL_RET_ERR_PIN_KO if PIN code is not entered or          */
/*                                  if "WIND: 4" event has not yet occured */
/*	             ADL_GPRS_CID_NOT_DEFINED if the Cid hasn't been setup     */
/*               ADL_NO_GPRS_SERVICE if the GPRS is not supported          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Cid               | x |   |   | Cid to deactivate                      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_gprsDeact(u8);



/***************************************************************************/
/*  Function   : adl_gprsGetCidInformations                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Get informations about a context identifier 			   */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_BAD_STATE if service is on processing         */
/*               ADL_RET_ERR_PIN_KO if PIN code is not entered or          */
/*                                  if "WIND: 4" event has not yet occured */
/*	             ADL_GPRS_CID_NOT_DEFINED if the Cid hasn't been setup     */
/*               ADL_NO_GPRS_SERVICE if the GPRS is not supported          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Cid               | x |   |   | The Cid which want to know the infos   */
/*--------------------+---+---+---+----------------------------------------*/
/*  Infos             |   | x |   | The Infos which want to know           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_gprsGetCidInformations (u8 ,adl_gprsInfosCid_t *);

#endif
