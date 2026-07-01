/********************************************************************************************/
/*  at_send.h   -  Copyright Wavecom S.A. (c) 2003                                          */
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
/*  File       : at_send.h                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : AT commands / responses macros                            */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Common\itf\at_send.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.02.04 | DPO    | 1.2            | * New SND_UNS macro                
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.1            | * New SND_INT macro                
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


#ifndef __AT_SEND_H__
#define __AT_SEND_H__                                                        


#ifdef __AT_SEND_VAR__
#define DefExtern
#else
#define DefExtern extern
#endif


/* ------------------------------------------------------------------- */
/*                              Variables                              */
/* ------------------------------------------------------------------- */

DefExtern wm_ioPort_e CurrentPort;        // Current port used : must be set on each CMD_PRE_PARSER message

/* ------------------------------------------------------------------- */
/*                              Macros                                 */
/* ------------------------------------------------------------------- */

/*********************/
/* Debug Trace Macro */
/*********************/
#define TRACE(_X_)          wm_osDebugTrace _X_

/**********************/
/* Send Command Macro */
/**********************/
#define _SND_CMD(_X_,_dest_)    {\
                                TRACE (( 3, "Send Command (rsp on flow %d)", CurrentPort ));\
                                TRACE (( 2, _X_ ));\
                                wm_atSendCommand ( ( u16 ) ( wm_strlen ( _X_ ) + 1 ), _dest_ | ( CurrentPort << 4 ), _X_ );\
                                }
#define SND_CMD(_X_)        _SND_CMD(_X_,WM_AT_SEND_RSP_TO_EMBEDDED)
#define SND_CMD_EXT(_X_)    _SND_CMD(_X_,WM_AT_SEND_RSP_TO_EXTERNAL)

#define SND_RSP(_X_)        wm_atSendRspExternalAppExt ( ( u16 ) ( wm_strlen ( _X_ ) + 1 ), _X_, CurrentPort )
#define SND_INT(_X_)        wm_atSendIntermediateExternalAppExt ( ( u16 ) ( wm_strlen ( _X_ ) + 1 ), _X_, CurrentPort )
#define SND_UNS(_X_)        wm_atSendUnsolicitedExternalApp ( ( u16 ) ( wm_strlen ( _X_ ) + 1 ), _X_ )

/***************************/
/* String comparison Macro */
/***************************/
#define STR_CMP(_X_,_Y_)    ( !wm_strnicmp ( _X_, _Y_, wm_strlen ( _Y_ ) ) )

/*************************************/
/* Intermediates subscription Macros */
/*************************************/
#define INT_BRD             wm_atIntermediateSubscription ( WM_AT_INTERMEDIATE_BROADCAST )
#define INT_EMB             wm_atIntermediateSubscription ( WM_AT_INTERMEDIATE_TO_EMBEDDED )

#undef DefExtern

#endif /* __AT_SEND_H__ */

