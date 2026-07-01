/********************************************************************************************/
/*  main.c   -  Copyright Wavecom S.A. (c) 2002                                             */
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
/*  File       : main.c                                                    */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL Main                                                  */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Multi_Appli\src\main.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  31.03.05 | DPO    | 1.7.1.0        | *   Resolution for 28153: WAP sampl
 *           |        |                | es to be removed from SDK          
 * ----------+--------+----------------+-------------------------------------
 *  24.09.04 | DPO    | 1.7            | * Include Gps sample               
 * ----------+--------+----------------+-------------------------------------
 *  24.08.04 | DPO    | 1.6            | * Add External Storage application 
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.5            | * New Wap sample                   
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.4            | * New Multi-App process            
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  21.07.03 | dpo    | 1.2            | * New Secured Control sample       
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.1            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  10.01.03 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "multi_app.h"

#include "call_monitoring.h"
#include "duplex_data.h"
#include "ext_storage.h"
#include "sms_automaton.h"
#include "telemetry.h"
#include "temperature.h"
#include "lcd_clock.h"
#include "lcd_game.h"
#include "appdwl.h"
#include "secured_control.h"
#include "dtmf.h"
#include "gps.h"


/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmCustomStack                                                      */
/*  wm_apmCustomStackSize                                                  */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
u32 wm_apmCustomStack[512];
const u16 wm_apmCustomStackSize = sizeof(wm_apmCustomStack);

// Libraries Trace levels definition, required for link
u8 dwl_TraceLevel = 15; // Download Library Trace Level
u8 drv_TraceLevel = 16; // Drivers Library
u8 key_TraceLevel = 17; // Keyboard Library
u8 drw_TraceLevel = 18; // Draw Library

/***************************************************************************/
/*  Function   : adl_main                                                  */
/*-------------------------------------------------------------------------*/
/*  Objet      : Customer ADL application initialisation                   */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  adlInitType       |   |   |   |  Application starting mode             */
/***************************************************************************/
void adl_main ( adl_InitType_e adlInitType )
{    
    /* Multi-Application test application */
    TRACE (( 1, "Multi-Application sample main" ));
    TRACE (( 1, __DATE__ ));
    TRACE (( 1, __TIME__ ));
    
    // Load Call Monitoring sample
    ma_LoadApplication ( adlInitType, cmon_init );
    
    // Load Duplex Data sample
    ma_LoadApplication ( adlInitType, dxdata_init );

    // Load SMS automaton sample
    ma_LoadApplication ( adlInitType, smsauto_init );
    
    // Load Telemetry sample
    ma_LoadApplication ( adlInitType, tele_init );

    // Load Temperature sample
    ma_LoadApplication ( adlInitType, temp_init );
    
    // Load LCD Clock sample
    ma_LoadApplication ( adlInitType, lcdclk_init );

    // Load Application Download sample
    ma_LoadApplication ( adlInitType, appdwl_init );
    
    // Load Secured Control sample
    ma_LoadApplication ( adlInitType, sc_init );
    
    // Load DTMF Keyboard sample
    ma_LoadApplication ( adlInitType, dk_init );
    
    // Load LCD Game sample
    ma_LoadApplication ( adlInitType, gam_init );
    
    // Load External Storage sample
    ma_LoadApplication ( adlInitType, es_init );
    
    // Load Gps sample
    ma_LoadApplication ( adlInitType, gps_init );
}
