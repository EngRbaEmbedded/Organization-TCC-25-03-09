/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_socket.h $ $Revision: 1.2 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:56 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_socket.h   -  Copyright eDevice (c) 2003                                             */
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
//                         e d _ s o c k e t . h
//
//  TCP SOCKET service interface.
//
//                                                  Created CB May/22/2003
//                                                                        
// Copyright 2003 eDevice, Inc.PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.
//*****************************************************************************

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  May.22.03| CB     | 00.01          | Initial revision.                  
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_SOCKET_H__
#define __ED_SOCKET_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define SOCK_STRMAXSIZE 120 // Max string length.


/**************/
/* Types      */
/**************/

// TCP SOCKET settings structure.
typedef struct
{
  u16   TcpPort;                    // TCP local or remote port number.
  u16   TcpTxDelay;                 // Delay(expressed in ms) before the socket
                                    // flushes the characters to transmit to 
                                    // the remote entity. 
  ascii TcpServ[SOCK_STRMAXSIZE+1]; // Remote peer address in dotted-decimal
                                    // notation or alphanumeric ascii text
                                    // string if DNS is available (up to
                                    // SOCK_STRMAXSIZE characters)
                                    // OR
                                    // IP filter on incoming connection in
                                    // dotted-decimal notation.
}ed_SocketSetupParams_t;


/**************/
/* Prototypes */
/**************/

/*****************************************************************************/
/*  Function   : ed_SocketSetConfig                                          */
/*---------------------------------------------------------------------------*/
/*  Object     : Set a TCP SOCKET settings.                                  */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL   */
/*                                  pointer).                                */
/*               ED_ERR_PARAM_BAD_VALUE one of the parameters has an         */
/*                                      invalid value.                       */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too   */
/*                                     long.                                 */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.                 */
/*               ED_ERR_SERVICE_ALREADY_RUNNING the input parameter cannot be*/
/*                set because this TCP socket is up & running.               */
/*               ED_ERR_INVALID_ID   The id parameter is invalid.            */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  id                | x |   |   | Socket id(one out of 10, cf type TEdIds, */
/*                    |   |   |   | ED_ID_TCPSOCKET_id).                     */
/*                    |   |   |   |                                          */
/*  Params            | x |   |   | Settings parameter                       */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_SocketSetConfig(TeDHandle id, ed_SocketSetupParams_t *Params);


/*****************************************************************************/
/*  Function   : ed_SocketGetConfig                                          */
/*---------------------------------------------------------------------------*/
/*  Object     : Get the TCP SOCKET settings.                                */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)  */
/*               ED_ERR_INVALID_ID   The id parameter is invalid.            */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  id                | x |   |   | Socket id(one out of 10, cf type TEdIds, */
/*                    |   |   |   | ED_ID_TCPSOCKET_id).                     */
/*                    |   |   |   |                                          */
/*  Params            | x |   |   | Settings parameter                       */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_SocketGetConfig(TeDHandle id, ed_SocketSetupParams_t *Params);


/*****************************************************************************/
/*  Function   : ed_SocketTCPStart                                           */
/*---------------------------------------------------------------------------*/
/*  Object     : open a remote TCP socket or start a listening TCP socket.   */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if one of the input parameter is         */
/*                                  invalid.                                 */
/*               ED_ERR_STACK_BAD_CONFIG: Bad parameter configuration.       */
/*               ED_ERR_PHY_NOT_ACTIVATED the eDLib network connection is    */
/*                                        not active.                        */
/*               ED_ERR_INVALID_ID   The id parameter is invalid(whether its */
/*                value is wrong or the corresponding socket is already up). */
/*               ED_ERR_MEMALLOC_FAILED not enough memory to run a new socket*/
/*               ED_ERR_SOCKET_CREATION_BUSY there can only be one socket    */
/*                creation at a time.                                        */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  id                | x |   |   | Socket id(one out of 10, cf type TEdIds, */
/*                    |   |   |   | ED_ID_TCPSOCKET_id).                     */
/*                    |   |   |   |                                          */
/*  Listen            | x |   |   | 1:eDLib must open a listening TCP socket */
/*                    |   |   |   | else: eDLib tries to open a TCP          */
/*                    |   |   |   |  connection to the specified TCP server. */
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib    */
/*                    |   |   |   | once the SOCKET connection is opened,    */
/*                    |   |   |   | or if an error occurs.                   */
/*  pfDataHnd         | x |   |   | Data transfer callback called by the     */
/*                    |   |   |   | eDLib to give the data received from the */
/*                    |   |   |   | remote to the eDLib user or to inform    */
/*                    |   |   |   | the eDLib user that the remote closed    */
/*                    |   |   |   | the socket.                              */
/*  pfDataRequest     | x |   |   | Data transfer callback called by the     */
/*                    |   |   |   | eDLib everytime it can send new data     */
/*                    |   |   |   | to the remote entity.                    */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_SocketTCPStart(TeDHandle id, u8 Listen, ed_ResponseCbk_f pfResponseCbk,
                     ed_DataHandler_f pfDataHnd, 
                     ed_DataRequest_f pfDataRequest);


/*****************************************************************************/
/*  Function   : ed_SocketLTCPStop                                           */
/*---------------------------------------------------------------------------*/
/*  Object     : close a TCP socket that is currently in listen mode.        */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if one of the input parameter is         */
/*                                  invalid.                                 */
/*               ED_ERR_NO_LISTEN if the TCP socket is not opened in listen  */
/*                                   mode.                                   */
/*               ED_ERR_INVALID_ID   The id parameter is invalid.            */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  id                | x |   |   | Socket id(one out of 10, cf type TEdIds, */
/*                    |   |   |   | ED_ID_TCPSOCKET_id).                     */
/*                    |   |   |   |                                          */
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib    */
/*                    |   |   |   | once the socket is closed.               */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_SocketLTCPStop(TeDHandle id, ed_ResponseCbk_f pfResponseCbk);



#endif // __ED_SOCKET_H__

//*** END OF FILE *************************************************************