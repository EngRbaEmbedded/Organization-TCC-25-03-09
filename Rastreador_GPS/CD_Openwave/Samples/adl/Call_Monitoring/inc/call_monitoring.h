/********************************************************************************************/
/*  call_monitoring.h   -  Copyright Wavecom S.A. (c) 2002                                  */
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
/*  File       : call_monitoring.h                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : ADL Call Monitoring Sample                                */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Call_Monitoring\inc\call_monitoring.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.3            | * Use Multi-App process            
 * ----------+--------+----------------+-------------------------------------
 *  06.06.03 | dpo    | 1.2            | * Call handler prototype update    
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.1            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  18.12.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __ADL_EXAMPLE_CALL_MONITORING__
#define __ADL_EXAMPLE_CALL_MONITORING__

/* prototypes */
// Call Monitoring Command Handler
void Cmd_CMON_Handler(adl_atCmdPreParser_t *paras);
// Call Monitoring Start Up Command Handler
void Cmd_CMONSTART_Handler(adl_atCmdPreParser_t *paras);
// Call Monitoring Reponse Handler
bool Res_CMON_Handler(adl_atResponse_t *paras);
// Call Monitoring Call Service Events Handler
s8 CALL_CMON_Handler(u16 Event, u32 Call_ID);
// Call Monitoring Handler of normal report
void CMONReportHandler(ascii *atrsp);
// Call Monitoring Handler of final report
void FINALReportHandler(ascii *bigptr, ascii *smallptr);
// Call Monitoring Handler of log
void CMON_update_log(ascii *buffer);

/***************************************************************************/
/*  Function   : cmon_init                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Application entry point                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code to use on SIM service subs.   */
/*--------------------+---+---+---+----------------------------------------*/
/*  ApplicationData   | X | X |   | Application data struct to fill        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void cmon_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData );

#endif
