/********************************************************************************************/
/*  multi_app.h   -  Copyright Wavecom S.A. (c) 2003                                        */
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
/*  File       : multi_app.h                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : Multi Application functionnalities header                 */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\MultiApp\itf\multi_app.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.09.04 | DPO    | 1.1            | * New ma_SetupPinCode interface    
 * ----------+--------+----------------+-------------------------------------
 *  09.06.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.1            | * Check application start callback 
 *           |        |                | return                             
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __ADL_MULTI_APP_H__
#define __ADL_MULTI_APP_H__

/* --------- */
/* Types def */
/* --------- */

// Start handler
typedef bool ( * ma_StartFctHdlr_f ) ( u8 Port );

// Stop handler
typedef void ( * ma_StopFctHdlr_f ) ( void );

// Application list structure
typedef struct
{
    ascii *             AppName;
    ascii *             AppCmd;
    u16                 AppTrcID;
    u16                 ObjRange;
    ma_StartFctHdlr_f   AppStart;
    ma_StopFctHdlr_f    AppStop;
} ma_Element_t;

// Application Init proc
typedef void ( * ma_ApplicationHandler_f ) ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData );


/* --------- */
/* Constants */
/* --------- */

// Start/Stop object ID
#define MA_START_OBJ_ID 0


/* ---------- */
/* Prototypes */
/* ---------- */

/***************************************************************************/
/*  Function   : ma_LoadApplication                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Application Load                                          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitProc          | X |   |   | Application init proc                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ma_LoadApplication ( adl_InitType_e InitType, ma_ApplicationHandler_f InitProc );


/***************************************************************************/
/*  Function   : ma_SetupPinCode                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Setup the PIN code to send to all applications            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code string                        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ma_SetupPinCode ( ascii * PinCode );


#endif  // __ADL_MULTI_APP_H__
