/********************************************************************************************/
/*  adl_TimerHandler.h   -  Copyright Wavecom S.A. (c) 2002                                 */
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
/*  File       : adl_TimerHandler.h                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL functions dealing with timers                         */
/*                                                                         */
/*
 * $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\adk\itf\adl_TimerHandler.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  30.04.03 | dpo    | 1.3            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  10.12.02 | dpo    | 1.2            | * Ticks timer processing           
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_TIMER_H__
#define __ADL_TIMER_H__


/*************/
/* Constants */
/*************/

/* Timer type */
#define ADL_TMR_TYPE_100MS  0   // 100ms granularity timer
#define ADL_TMR_TYPE_TICK   1   // 18.5ms ticks granularity timer



/*********/
/* Types */
/*********/

typedef void (*adl_tmrHandler_t)( u8 );

typedef struct
{
    u8	             TimerId;
    bool             bCyclic;
    u8               TimerType;
    u32              TimerValue;
    adl_tmrHandler_t TimerHandler;
} adl_tmr_t;



/**************/
/* Prototypes */
/**************/

// Subscribing to a timer
adl_tmr_t *adl_tmrSubscribe ( bool bCyclic, u32 TimerValue, u8 TimerType, adl_tmrHandler_t Timerhdl );

// Unsubscribing to a timer
s32 adl_tmrUnSubscribe ( adl_tmr_t *t, adl_tmrHandler_t Timerhdl, u8 TimerType );

#endif
