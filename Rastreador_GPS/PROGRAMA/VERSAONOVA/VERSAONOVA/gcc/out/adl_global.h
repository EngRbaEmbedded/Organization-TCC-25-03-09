/********************************************************************************************/
/*  adl_global.h   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/* File    :   adl_global.h                                                 */
/*                                                                          */
/* Scope   :   ADL global header file                                       */
/*                                                                          */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_global.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.03.05 | DPO    | 1.10.1.0       | * WAP API removed                  
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.10           | * Include adl_gps.h file           
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.9            | * Include adl_wap.h file           
 * ----------+--------+----------------+-------------------------------------
 *  20.11.03 | dpo    | 1.8            | * Import wm_snd.h file             
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.7            | * New A&D service                  
 * ----------+--------+----------------+-------------------------------------
 *  25.08.03 | dpo    | 1.6            | * New String service               
 * ----------+--------+----------------+-------------------------------------
 *  18.07.03 | dpo    | 1.5            | * New Application Safe Mode service
 * ----------+--------+----------------+-------------------------------------
 *  14.01.03 | slr    | 1.4            | Add GPRS service                   
 * ----------+--------+----------------+-------------------------------------
 *  04.10.02 | dpo    | 1.2            | * Include wm_gprs.h file           
 * ----------+--------+----------------+-------------------------------------
 *  24.09.02 | dpo    | 1.1            | * Include wm_scmem.h file          
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_GLOBAL_H__
#define __ADL_GLOBAL_H__

#include "wm_types.h"		// Wavecom types definitions
#include "wm_stdio.h"		// Wavecom standart input/output definitions
#include "wm_list.h"        // Wavecom List and Stack API definitions
#include "wm_snd.h"         // Wavecom Sound API definitions
#include "adl_str.h"        // String service
#include "adl_at.h"         // Wavecom ADL API definitions

#include "adl_traces.h" 	// Traces macros definition
#include "adl_memory.h" 	// Memory management functions
#include "adl_error.h"  	// Error functions and definitions
#include "adl_flash.h"  	// Flash Objects management
#include "adl_gpio.h"   	// Gpio management
#include "adl_bus.h"    	// Bus management
#include "adl_fcm.h"    	// FCM management

#include "adl_AppliInit.h"
#include "adl_UnSoHandler.h"
#include "adl_RspHandler.h"
#include "adl_CmdHandler.h"
#include "adl_CmdStackHandler.h"
#include "adl_TimerHandler.h"

#include "adl_sim.h"            // SIM service
#include "adl_sms.h"            // SMS service
#include "adl_call.h"           // CALL service
#include "adl_gprs.h"           // GPRS service
#include "adl_safe.h"           // Application safe mode service
#include "adl_ad.h"             // Application & Data storage service
#include "adl_gps.h"            // GPS service

#endif // __ADL_GLOBAL_H__

