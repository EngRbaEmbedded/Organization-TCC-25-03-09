/********************************************************************************************/
/*  adl_traces.h   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/* File    :   adl_traces.h                                                 */
/*                                                                          */
/* Scope   :   Traces levels and Macros definition                          */
/*                                                                          */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_traces.c>>}}*/

/*       adl_trcDump ()                                                     */

/*{{SHUT_OUT_HEAD_END<<adl_traces.c>>}}*/
/*
 * $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\adk\itf\adl_traces.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  17.11.04 | DPO    | 1.6            | *   Resolution for 26823: New FULL_
 *           |        |                | TRACE & FULL_DUMP macros in debug s
 *           |        |                | ervice.                            
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.5            | * Added : internal ADL trace levels
 *           |        |                |  information                       
 * ----------+--------+----------------+-------------------------------------
 *  03.05.04 | DPO    | 1.4            | * Automatic prototype updates      
 * ----------+--------+----------------+-------------------------------------
 *  26.11.03 | dpo    | 1.3            | * Trace function update            
 * ----------+--------+----------------+-------------------------------------
 *  02.12.02 | dpo    | 1.2            | * Minor update                     
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_TRACES_H__
#define __ADL_TRACES_H__


/* Within Remote Task Environment, always define Debug Flag */
#ifdef __REMOTETASKS__
#ifndef __DEBUG_APP__
#define __DEBUG_APP__
#endif
#endif


/***********************/
/* Debug Traces Macros */
/***********************/

#ifdef __DEBUG_APP__
/* With the __DEBUG_APP__ flag, define TRACE and DUMP macros */

extern s32 adlint_osDebugTrace ( u8 Level, const char *Format, ... );

#define TRACE(_X_)          adlint_osDebugTrace _X_
#define DUMP(_lvl_,_P_,_L_) adl_trcDump ( _lvl_, ( u8 * ) _P_, _L_ )


#else
/* Without the __DEBUG_APP__ flag, TRACE and DUMP macros  */

#define TRACE(_X_)
#define DUMP(_lvl_,_P_,_L_)

#endif



/****************************/
/* Full Debug Traces Macros */
/****************************/

#ifdef __DEBUG_FULL__
/* With the __DEBUG_FULL__ flag, define FULL_TRACE and FULL_DUMP macros */

extern s32 adlint_osDebugTrace ( u8 Level, const char *Format, ... );

#define FULL_TRACE(_X_)          adlint_osDebugTrace _X_
#define FULL_DUMP(_lvl_,_P_,_L_) adl_trcDump ( _lvl_, ( u8 * ) _P_, _L_ )


#else
/* Without the __DEBUG_FULL__ flag, FULL_TRACE and FULL_DUMP macros  */

#define FULL_TRACE(_X_)
#define FULL_DUMP(_lvl_,_P_,_L_)

#endif



/* ------------------------------------------------------------------- */
/*                          Trace Levels                               */
/* ------------------------------------------------------------------- */

#define ADL_TRC_LEVEL_ERROR     20
#define ADL_TRC_LEVEL_MEMORY    21
#define ADL_TRC_LEVEL_FLASH     22
#define ADL_TRC_LEVEL_GPIO      23
#define ADL_TRC_LEVEL_BUS       24
#define ADL_TRC_LEVEL_FCM       25
#define ADL_TRC_LEVEL_SMS       26
#define ADL_TRC_LEVEL_CALL      27
#define ADL_TRC_LEVEL_AT        28
#define ADL_TRC_LEVEL_SAFE      29
#define ADL_TRC_LEVEL_SIM       30
#define ADL_TRC_LEVEL_GPRS      31
#define ADL_TRC_LEVEL_WAP       31
#define ADL_TRC_LEVEL_AD        32
#define ADL_TRC_LEVEL_GPS       32

#define ADL_SAMPLE_TRACE 1


/**************/
/* Prototypes */
/**************/

/*{{SHUT_OUT_BODY_BEGIN<<adl_traces.c>>}}*/


/***************************************************************************/
/*  Function   : adl_trcDump                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Dump the requested address on the requested length        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  level             | x |   |   | Trace level on which print the trace   */
/*--------------------+---+---+---+----------------------------------------*/
/*  DumpBuffer        | x |   |   | Buffer to dump                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  DumpLength        | x |   |   | Buffer length                          */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

void adl_trcDump( u8 level, u8 * DumpBuffer, u16 DumpLength );





/*{{SHUT_OUT_BODY_END<<adl_traces.c>>}}*/

#endif // __ADL_TRACES_H__

