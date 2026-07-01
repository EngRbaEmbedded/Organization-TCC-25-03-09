/********************************************************************************************/
/*  adl_fcm.h   -  Copyright Wavecom S.A. (c) 2002                                          */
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

/****************************************************************************/
/* File    :   adl_fcm.h                                                    */
/*                                                                          */
/* Scope   :   FCM common constants and fonctions                           */
/*                                                                          */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_fcm.c>>}}*/

/*       adl_fcmSubscribe ()                                                */
/*       adl_fcmUnsubscribe ()                                              */
/*       adl_fcmSwitchV24State ()                                           */
/*       adl_fcmSendDataExt ()                                              */
/*       adl_fcmSendData ()                                                 */
/*       adl_fcmReleaseCredits ()                                           */
/*       adl_fcmGetStatus ()                                                */

/*{{SHUT_OUT_HEAD_END<<adl_fcm.c>>}}*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_fcm.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  17.11.04 | DPO    | 1.9            | *   Resolution for 26586: adl_fcmSu
 *           |        |                | bscribe on closed UART returns OK  
 * ----------+--------+----------------+-------------------------------------
 *  29.10.03 | dpo    | 1.8            | * New FCM interface                
 * ----------+--------+----------------+-------------------------------------
 *  30.07.03 | dpo    | 1.7            | * New extended send data API       
 * ----------+--------+----------------+-------------------------------------
 *  12.06.03 | dpo    | 1.6            | * New V24 switch "from call" events
 * ----------+--------+----------------+-------------------------------------
 *  10.06.03 | dpo    | 1.5            | * New GPRS preferred constant      
 * ----------+--------+----------------+-------------------------------------
 *  15.05.03 | dpo    | 1.4            | * New adl_fcmGetStatus() API       
 * ----------+--------+----------------+-------------------------------------
 *  04.12.02 | dpo    | 1.3            | * New adl_fcmReleaseCredits() API a
 *           |        |                | dded                               
 * ----------+--------+----------------+-------------------------------------
 *  09.10.02 | dpo    | 1.1            | * Flow types modification          
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_FCM_H__
#define __ADL_FCM_H__


/*************/
/* Constants */
/*************/

/* Specific FCM service error codes */
#define ADL_FCM_RET_ERROR_GSM_GPRS_ALREADY_OPENNED  ADL_RET_ERR_SPECIFIC_BASE
#define ADL_FCM_RET_ERR_WAIT_RESUME                 ADL_RET_ERR_SPECIFIC_BASE - 1

#define ADL_FCM_RET_OK_WAIT_RESUME                  OK + 1

#define ADL_FCM_RET_BUFFER_EMPTY                    OK + 2
#define ADL_FCM_RET_BUFFER_NOT_EMPTY                OK + 3

/* Flow types */
typedef enum
{
    ADL_FCM_FLOW_GSM_DATA,
    ADL_FCM_FLOW_GPRS,
    ADL_FCM_FLOW_V24_UART1,
    ADL_FCM_FLOW_V24_UART2,
    ADL_FCM_FLOW_V24_USB,
    
    ADL_FCM_FLOW_LAST
} adl_fcmFlow_e;

// Flow subscribed as slave only
#define ADL_FCM_FLOW_SLAVE  0x20

// Constants for compatibility
#define ADL_FCM_FLOW_V24_MASTER ADL_FCM_FLOW_V24_UART1
#define ADL_FCM_FLOW_V24        ( ADL_FCM_FLOW_V24_UART1 | ADL_FCM_FLOW_SLAVE )

/* GPRS preferred on V24 Master subscription */
// Constant kept for compatibility ; not used anymore
#define ADL_FCM_FLOW_GPRS_PREFERRED 0x80

/* V24 State */
#define ADL_FCM_V24_STATE_AT    0
#define ADL_FCM_V24_STATE_DATA  1

/* FCM Events */
typedef enum
{
    ADL_FCM_EVENT_FLOW_OPENNED,
    ADL_FCM_EVENT_FLOW_CLOSED,
    ADL_FCM_EVENT_V24_DATA_MODE,
    ADL_FCM_EVENT_V24_DATA_MODE_EXT,
    ADL_FCM_EVENT_V24_AT_MODE,
    ADL_FCM_EVENT_V24_AT_MODE_EXT,
    ADL_FCM_EVENT_RESUME,
    ADL_FCM_EVENT_MEM_RELEASE,
    ADL_FCM_EVENT_V24_DATA_MODE_FROM_CALL,
    ADL_FCM_EVENT_V24_AT_MODE_FROM_CALL
} adl_fcmEvent_e;



/*********/
/* Types */
/*********/

/* FCM control events handler */
typedef bool ( * adl_fcmCtrlHdlr_f ) ( adl_fcmEvent_e Event );

/* FCM data events handler */
typedef bool ( * adl_fcmDataHdlr_f ) ( u16 DataSize, u8 * Data );

/* FCM flow ways */
typedef enum
{
    ADL_FCM_WAY_FROM_EMBEDDED,
	ADL_FCM_WAY_TO_EMBEDDED
} adl_fcmWay_e;

/* FCM block type */
typedef struct
{
    u16 Reserved1[4];
	u16 DataLength;     /* Data length */
	u16 Reserved2[5];
	u8  Data[1];        /* Data to send */
} adl_fcmDataBlock_t;




/*************/
/* Functions */
/*************/

/*{{SHUT_OUT_BODY_BEGIN<<adl_fcm.c>>}}*/


/***************************************************************************/
/*  Function   : adl_fcmSubscribe                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to fcm Service on requested flow                */
/*                                                                         */
/*  Return     : Flow handle on success                                    */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_ALREADY_SUBSCRIBED if flow is not free        */
/*               ADL_RET_ERR_NOT_SUBSCRIBED if V24 master is not subscribed*/
/*               ADL_FCM_RET_ERROR_GSM_GPRS_ALREADY_OPENNED if GSM or GPRS */
/*                                                  flow is already opened */
/*               ADL_RET_ERR_BAD_STATE if a required UART flow was not     */
/*                              previously opened with the AT+WMFM command */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Flow              | x |   |   | Flow to open                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CtrlHandler       | x |   |   | FCM control events handler             */
/*--------------------+---+---+---+----------------------------------------*/
/*  DataHandler       | x |   |   | FCM data events handler                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_fcmSubscribe ( adl_fcmFlow_e Flow, adl_fcmCtrlHdlr_f CtrlHandler, adl_fcmDataHdlr_f DataHandler );



/***************************************************************************/
/*  Function   : adl_fcmUnsubscribe                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from fcm Service and requested flow           */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown */
/*               ADL_RET_ERR_NOT_SUBSCRIBED if flow is already unsubscribed*/
/*               ADL_RET_ERR_BAD_STATE if the flow is not ready            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Flow Handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_fcmUnsubscribe ( u8 Handle );



/***************************************************************************/
/*  Function   : adl_fcmSwitchV24State                                     */
/*-------------------------------------------------------------------------*/
/*  Object     : Change serial state to AT mode or Data mode               */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown */
/*               ADL_RET_ERR_BAD_HDL if the handle provided is not the V24 */
/*                                   Master one                            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Flow Handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  State             | x |   |   | V24 state                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_fcmSwitchV24State ( u8 Handle, u8 State );



/***************************************************************************/
/*  Function   : adl_fcmSendDataExt                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Send a data packet on requested flow                      */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_FCM_RET_OK_WAIT_RESUME if last credit was used        */
/*          -> WARNING, on these result codes, the packet memory will be   */
/*             released by Wavecom Core Software                           */
/*                                                                         */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown */
/*               ADL_RET_ERR_BAD_STATE if the flow is not ready            */
/*               ADL_FCM_RET_ERR_WAIT_RESUME if there is no more credit    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Flow Handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  DataBlock         | x |   |   | Data block to send                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_fcmSendDataExt ( u8 Handle, adl_fcmDataBlock_t * DataBlock );



/***************************************************************************/
/*  Function   : adl_fcmSendData                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Send a data packet on requested flow                      */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_FCM_RET_OK_WAIT_RESUME if last credit was used        */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown */
/*               ADL_RET_ERR_BAD_STATE if the flow is not ready            */
/*               ADL_FCM_RET_ERR_WAIT_RESUME if there is no more credit    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Flow Handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  Data              | x |   |   | Data buffer to send                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  DataLen           | x |   |   | Data buffer length                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_fcmSendData ( u8 Handle, u8 * Data, u16 DataLen );



/***************************************************************************/
/*  Function   : adl_fcmReleaseCredits                                     */
/*-------------------------------------------------------------------------*/
/*  Object     : Release credits for requested flow handle                 */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown */
/*               ADL_RET_ERR_BAD_HDL if the handle provided is a V24 handle*/
/*                                   (not master V24, GSM or GPRS handle)  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Flow Handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  NbCredits         | x |   |   | Number of credits to release           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_fcmReleaseCredits ( u8 Handle, u8 NbCredits );



/***************************************************************************/
/*  Function   : adl_fcmGetStatus                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Get buffer status for requested flow handle               */
/*                                                                         */
/*  Return     : ADL_FCM_RET_BUFFER_EMPTY if the requested flow & way      */
/*                                        buffer is empty                  */
/*               ADL_FCM_RET_BUFFER_NOT_EMPTY if the requested flow & way  */
/*                                        buffer is not empty              */
/*               ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown */
/*               ADL_RET_ERR_PARAM if the Way value is out of range        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Flow Handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  Way               | x |   |   | Way from which get the buffer status   */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_fcmGetStatus ( u8 Handle, adl_fcmWay_e Way );





/*{{SHUT_OUT_BODY_END<<adl_fcm.c>>}}*/



#endif // __ADL_FCM_H__

