/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_common.h $ $Revision: 1.2 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:52 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_common.h   -  Copyright eDevice (c) 2003                                             */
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
//                         e d _ c o m m o n . h                               
//
//  eDLib services common interface.
//
//                                                       Created CB Apr/29/2003
//
// Copyright 2003 eDevice,Inc. PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.
//*****************************************************************************

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  Apr.29.03| CB     | 00.01          | Initial revision.                  
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_COMMON_H__
#define __ED_COMMON_H__


#include "wm_types.h"   // Wavecom types definitions

/*************/
/* Constants */
/*************/

// Pre-defined services id.
enum TEdIds
{
  ED_ID_TCPSOCKET_1 = 0,
  ED_ID_TCPSOCKET_2,
  ED_ID_TCPSOCKET_3,
  ED_ID_TCPSOCKET_4,
  ED_ID_TCPSOCKET_5,
  ED_ID_TCPSOCKET_6,
  ED_ID_TCPSOCKET_7,
  ED_ID_TCPSOCKET_8,
  ED_ID_TCPSOCKET_9,
  ED_ID_TCPSOCKET_10,
  ED_ID_INCOMING,
  ED_ID_ACCEPT,
  ED_ID_DIALUP_START,
  ED_ID_DIALUP_STOP,
  ED_ID_SMTP_SENDMAIL,
  ED_ID_SMTP_PUTMAIL,
  ED_ID_POP3_GETMAIL,
  ED_ID_FTP_GET,
  ED_ID_FTP_PUT,
  ED_ID_UDPSOCKET,
  ED_ID_PING
};

/**************/
/* Types      */
/**************/

// Handle per service.
typedef int TeDHandle;

/*****************************************************************************/
/*  Object  : Common Response Code callback function pointer type. Called    */
/*            by the eDlib to inform the eDLib user of events and status of  */
/*            the current session.                                           */
/*                                                                           */
/*  Return  : None.                                                          */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  ResponseCode      | x |   |   | Message code.                            */
/*  id                | x |   |   | Handle uniquely identifying the service  */
/*                    |   |   |   | issuing this call.                       */
/*--------------------+---+---+---+------------------------------------------*/
typedef void (* ed_ResponseCbk_f)(s32 ResponseCode, TeDHandle id);

/*****************************************************************************/
/*  Object  : Common Data Request callback function pointer type. Called     */
/*            by the eDlib to inform the eDLib user that it can send new     */
/*            data.                                                          */
/*                                                                           */
/*  Return  : None.                                                          */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  MaxLen            | x |   |   | Maximum number of Bytes that can be sent */
/*                    |   |   |   | now (using the ed_SendData() function).  */
/*  id                | x |   |   | Handle uniquely identifying the service  */
/*                    |   |   |   | issuing this call.                       */
/*--------------------+---+---+---+------------------------------------------*/
typedef void (* ed_DataRequest_f)(u16 MaxLen, TeDHandle id);


/***************************************************************************/
/*  Object  : Common Data reception callback function pointer type.        */
/*                                                                         */
/*  Return  : Number of Bytes consumed by the callback. The leftover data  */
/*            will be handed over at the next call, with eventually new    */
/*            data.                                                        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  pBData            | x |   |   | Pointer on the received data. When set */
/*                    |   |   |   | to NULL, the retrieval is completed;   */
/*                    |   |   |   | this callback won't be called anymore. */
/*  DataLen           | x |   |   | Number of received Bytes.              */
/*                    |   |   |   | When equal to 0, the retrieval is      */
/*                    |   |   |   | completed; this callback won't be      */
/*                    |   |   |   | called anymore.                        */
/*  id                | x |   |   | Handle uniquely identifying the service*/
/*                    |   |   |   | issuing this call.                     */
/*--------------------+---+---+---+----------------------------------------*/
typedef u16 (* ed_DataHandler_f)(u16 DataLen, u8 *pBData, TeDHandle id);




/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ed_SendData                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Send data through one of the eDLib services.              */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if one of the input parameter is       */
/*                                  invalid.                               */
/*               ED_ERR_INVALID_CALL This function cannot be called now    */
/*                                   (because no matching ed_DataRequest_f */
/*                                   callback call was issued or because   */
/*                                   no eDLib service is currently active).*/
/*               ED_ERR_INVALID_SIZE The DataLen parameter is greater than */
/*                                   expected.                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  pBData            | x |   |   | Pointer on the data to send. The data  */
/*                    |   |   |   | zone must be freed by the eDLib user.  */
/*  DataLen           | x |   |   | Size of the data to send.              */
/*                    |   |   |   | Must be =< MaxLen parameter given with */
/*                    |   |   |   | the previous ed_DataRequest_f callback */
/*                    |   |   |   | call.                                  */
/*  bEnd              | x |   |   | boolean. When set to 1, flag to tell   */
/*                    |   |   |   | the eDlib that it is the last block of */
/*                    |   |   |   | data to send for the current session.  */
/*                    |   |   |   | Once this bool is set, the eDlib won't */
/*                    |   |   |   | request data anymore.                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_SendData( u8 *pBData, u16 DataLen, bool bEnd );


/***************************************************************************/
/*  Function   : ed_SendDataExt                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Send data through one of the eDLib services.              */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if one of the input parameter is       */
/*                                  invalid.                               */
/*               ED_ERR_INVALID_CALL This function cannot be called now    */
/*                                   (because no matching ed_DataRequest_f */
/*                                   callback call was issued or because   */
/*                                   no eDLib service is currently active).*/
/*               ED_ERR_INVALID_SIZE The DataLen parameter is greater than */
/*                                   expected.                             */
/*               ED_ERR_INVALID_ID   The id parameter is invalid.          */
/*               ED_ERR_ID_INACTIVE  The service represented by the id is  */
/*                                   currently inactive.                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  pBData            | x |   |   | Pointer on the data to send. The data  */
/*                    |   |   |   | zone must be freed by the eDLib user.  */
/*  DataLen           | x |   |   | Size of the data to send.              */
/*                    |   |   |   | Must be =< MaxLen parameter given with */
/*                    |   |   |   | the previous ed_DataRequest_f callback */
/*                    |   |   |   | call.                                  */
/*  bEnd              | x |   |   | boolean. When set to 1, flag to tell   */
/*                    |   |   |   | the eDlib that it is the last block of */
/*                    |   |   |   | data to send for the current session.  */
/*                    |   |   |   | Once this bool is set, the eDlib won't */
/*                    |   |   |   | request data anymore.                  */
/*  id                | x |   |   | Handle uniquely identifying the service*/
/*                    |   |   |   | this call is destined to.              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_SendDataExt( u8 *pBData, u16 DataLen, bool bEnd, TeDHandle id);


/***************************************************************************/
/*  Function   : ed_Init                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Initialized eDlib                          .              */
/*                                                                         */
/*  Return     : ED_ENTRY_LEVEL_TCP_IP or ED_HIGH_LEVEL_INTERNET on success*/
/*               ED_ERR_TCPIP_ALREADYUSED The eDlib init function ed_Init()*/
/*                                 was already init                        */
/*               ED_ERR_WM_UNABLE_SUBS_EVENT The eDlib init function failed*/
/*                             to subscribe Wavecom Core Software services */
/*               ED_ERR_PARAMREAD_E2P An error occured during the eDlib    */
/*                             parameters restoration from EEPROM          */
/*                                                                         */
/***************************************************************************/
s8 ed_Init(void);


#endif // __ED_COMMON_H__

//*** END OF FILE *************************************************************