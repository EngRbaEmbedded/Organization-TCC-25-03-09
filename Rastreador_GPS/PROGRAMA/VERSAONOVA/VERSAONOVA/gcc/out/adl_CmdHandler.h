/********************************************************************************************/
/*  adl_CmdHandler.h   -  Copyright Wavecom S.A. (c) 2002                                   */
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
/*  File       : adl_CmdHandler.h                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL functions dealing with commands                       */
/*                                                                         */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_CmdHandler.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  21.07.03 | dpo    | 1.3            | * New ROOT option for command subsc
 *           |        |                | ription                            
 * ----------+--------+----------------+-------------------------------------
 *  30.04.03 | dpo    | 1.2            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_ATCMD_H__
#define __ADL_ATCMD_H__

#define     ADL_TYPE_NONE	0x0000
/* Command Types */
#define     ADL_CMD_TYPE_PARA	0x0100
#define     ADL_CMD_TYPE_TEST	0x0200
#define     ADL_CMD_TYPE_READ	0x0400
#define     ADL_CMD_TYPE_ACT    0x0800
#define     ADL_CMD_TYPE_ROOT   0x1000

typedef void (*adl_atCmdHandler_t)(adl_atCmdPreParser_t *);
// Subscribing to a command
s16 adl_atCmdSubscribe(ascii *Cmdstr, adl_atCmdHandler_t Cmdhdl, u16 Cmdopt);
// Unsubscribing to a command
s16 adl_atCmdUnSubscribe(ascii *Cmdstr, adl_atCmdHandler_t Cmdhdl);

// Macro to get the requested parameter
#define ADL_GET_PARAM(_P_,_i_)  ( ( ascii * ) wm_lstGetItem ( _P_->ParaList, _i_ ) )

#endif
