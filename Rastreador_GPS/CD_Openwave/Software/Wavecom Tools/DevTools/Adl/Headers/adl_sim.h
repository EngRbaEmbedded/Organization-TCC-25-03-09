/********************************************************************************************/
/*  adl_sim.h   -  Copyright Wavecom S.A. (c) 2002                                          */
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
/*  File       : adl_sim.h                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL functions dealing with SIM service                    */
/*                                                                         */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_sim.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  17.03.04 | DPO    | 1.3            | * New adl_simGetState API          
 * ----------+--------+----------------+-------------------------------------
 *  30.07.03 | dpo    | 1.2            | * New unsubscribe API              
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_SIM_H__
#define __ADL_SIM_H__

/*********/
/* Types */
/*********/

// SIM event handler
typedef void (* adl_simHdlr_f)(u8 Event);

// SIM states
typedef enum
{
    ADL_SIM_STATE_INIT,         // Service init state (PIN state not known yet)
    ADL_SIM_STATE_REMOVED,      // SIM removed
    ADL_SIM_STATE_INSERTED,     // SIM inserted (PIN state not known yet)
    ADL_SIM_STATE_FULL_INIT,    // SIM Full Init done
    ADL_SIM_STATE_PIN_ERROR,    // SIM error state
    ADL_SIM_STATE_PIN_OK,       // PIN code OK, waiting for full init
    ADL_SIM_STATE_PIN_WAIT,     // SIM inserted, PIN code not entered yet

    /* Always last State */
    ADL_SIM_STATE_LAST
} adl_simState_e;


/*************/
/* Constants */
/*************/

// SIM Events
enum
{
    ADL_SIM_EVENT_REMOVED = 1,
    ADL_SIM_EVENT_INSERTED,
    ADL_SIM_EVENT_FULL_INIT,
    ADL_SIM_EVENT_PIN_ERROR,
    ADL_SIM_EVENT_PIN_OK,
    ADL_SIM_EVENT_PIN_WAIT,
    ADL_SIM_EVENT_PIN_NO_ATTEMPT,

    /* Always last Event */
    ADL_SIM_EVENT_LAST
};


/*************/
/* Functions */
/*************/

/***************************************************************************/
/*  Function   : adl_simSubscribe                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : SIM service subscription function                         */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handler           | x |   |   | handler                                */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | x |   |   | PinCode                                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void adl_simSubscribe ( adl_simHdlr_f Handler, ascii * PinCode );

/***************************************************************************/
/*  Function   : adl_simUnsubscribe                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : SIM service unsubscription function                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handler           | x |   |   | handler                                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void adl_simUnsubscribe ( adl_simHdlr_f Handler );

/***************************************************************************/
/*  Function   : adl_simGetState                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : SIM service Current State                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
adl_simState_e adl_simGetState ( void );

#endif
