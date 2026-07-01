/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_udpsocket.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:56 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_udpsocket.h   -  Copyright eDevice (c) 2003                                          */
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
//                         e d _ u d p s o c k e t . h
//
//  UDP SOCKET service interface.
//
//                                                  Created CB Aug/20/2003
//                                                                        
// Copyright 2003 eDevice, Inc.PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.
//*****************************************************************************

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  Aug.20.03| CB     | 00.01          | Initial revision.                  
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_UDPSOCKET_H__
#define __ED_UDPSOCKET_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define UDPSOCK_STRMAXSIZE  120 // Max string length.


/**************/
/* Types      */
/**************/

// UDP SOCKET settings structure.
typedef struct
{
  u16   UdpPort;                       // UDP local or remote port number.
  u16   UdpTxDelay;                    // Delay(expressed in ms) before the 
                                       // socket flushes the characters to 
                                       // transmit to the remote entity.
  ascii UdpServ[UDPSOCK_STRMAXSIZE+1]; // Remote peer address in dotted-decimal
                                       // notation or alphanumeric ascii text
                                       // string if DNS is available (up to
                                       // UDPSOCK_STRMAXSIZE characters)
                                       // OR
                                       // IP filter on incoming connection in
                                       // dotted-decimal notation.
}ed_UdpSocketSetupParams_t;


/**************/
/* Prototypes */
/**************/

/*****************************************************************************/
/*  Function   : ed_UdpSocketSetConfig                                       */
/*---------------------------------------------------------------------------*/
/*  Object     : Set the UDP SOCKET settings.                                */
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
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            | x |   |   | Settings parameter                       */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_UdpSocketSetConfig( ed_UdpSocketSetupParams_t *Params );


/*****************************************************************************/
/*  Function   : ed_UdpSocketGetConfig                                       */
/*---------------------------------------------------------------------------*/
/*  Object     : Get the UDP SOCKET settings.                                */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            |   | x |   | Settings parameters                      */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_UdpSocketGetConfig( ed_UdpSocketSetupParams_t *Params ); 


/*****************************************************************************/
/*  Function   : ed_SocketUDPStart                                           */
/*---------------------------------------------------------------------------*/
/*  Object     : create a UDP session in active mode or in listen mode.      */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if one of the input parameter is         */
/*                                  invalid.                                 */
/*               ED_ERR_STACK_BAD_CONFIG: Bad parameter configuration.       */
/*               ED_ERR_PHY_NOT_ACTIVATED the eDLib network connection is    */
/*                                        not active.                        */
/*               ED_ERR_STACK_BUSY one of the eDLib services is already      */
/*                                 active.                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Listen            | x |   |   | 1: eDLib must create a UDP session in    */
/*                    |   |   |   | listen mode                              */
/*                    |   |   |   | else: eDLib must create a UDP session in */
/*                    |   |   |   | active mode to the UDP remote host.      */
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib    */
/*                    |   |   |   | once the UDP session is started, or if   */
/*                    |   |   |   | an error occurs.                         */
/*  pfDataHnd         | x |   |   | Data transfer callback called by the     */
/*                    |   |   |   | eDLib to give the data received from the */
/*                    |   |   |   | remote to the eDLib user or to confirm   */
/*                    |   |   |   | the eDLib user that the UDP socket is    */
/*                    |   |   |   | closed.                                  */
/*  pfDataRequest     | x |   |   | Data transfer callback called by the     */
/*                    |   |   |   | eDLib everytime it can send new data     */
/*                    |   |   |   | to the remote entity.                    */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_SocketUDPStart(u8 Listen, ed_ResponseCbk_f pfResponseCbk, 
                     ed_DataHandler_f pfDataHnd, 
                     ed_DataRequest_f pfDataRequest);


/*****************************************************************************/
/*  Function   : ed_SocketLUDPStop                                           */
/*---------------------------------------------------------------------------*/
/*  Object     : close a UDP socket that is currently in listen mode.        */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if one of the input parameter is         */
/*                                  invalid.                                 */
/*               ED_ERR_NO_LISTEN if no UDP socket was opened in listen mode */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib    */
/*                    |   |   |   | once the socket is closed.               */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_SocketLUDPStop( ed_ResponseCbk_f pfResponseCbk);



#endif // __ED_UDPSOCKET_H__

//*** END OF FILE *************************************************************