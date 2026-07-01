/********************************************************************************************/
/*  ping.h   -  Copyright Wavecom S.A. (c) 2002                                  */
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
/*  File       : ping.h													   */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : ADL Ping GPRS Sample									   */
/*                                                                         */
/*
    $
*/    
/****************************************************************************/

#ifndef __ADL_EXAMPLE_PING_GPRS__
#define __ADL_EXAMPLE_PING_GPRS__


/* prototypes */

// GPRS Command Handler
s8 GPRS_Handler(u16 Event,u8 Cid);

// FCM Comand Handler
/* FCM control events handler */
bool FCM_ControlHandler( u8 Event);
/* FCM data events handler */
bool FCM_DataHandler( u16 DataLen, u8 * Data);

// Ping Timer Handler
void Ping_TimerHandler ( u8 ID );

// Ping GPRS Start Up Command Handler
void Cmd_PING_Handler(adl_atCmdPreParser_t *paras);
// Customer application initialisation
void adl_main ( adl_InitType_e  InitType );

#endif
