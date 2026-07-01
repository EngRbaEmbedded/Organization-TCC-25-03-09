/********************************************************************************************/
/*  duplex_data.h   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/*  File       : duplex_data.h                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : ADL Half/Full Duplex Data Sample                          */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Duplex_Data\inc\duplex_data.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.2            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  18.12.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __ADL_EXAMPLE_DUPLEX_DATA__
#define __ADL_EXAMPLE_DUPLEX_DATA__

enum
{
    APP_MODE_SLAVE,
    APP_MODE_MASTER,
    
    /* Always last State !! */
    APP_MODE_ERROR = 255
};

/* prototypes */
// Full / Half Duplex Data Call Service Events Handler
s8 CALL_DATA_Handler(u16 Event, u32 Call_ID);
// Full / Half Duplex Data Command Handler
void Cmd_DATA_Handler(adl_atCmdPreParser_t *paras);
// Full / Half Duplex Data Start Up Command Handler
void Cmd_DATASTART_Handler(adl_atCmdPreParser_t *paras);
// Full / Half Duplex V24 Data Handler
bool FCM_V24_data_Handler(u16 datalength, u8 *data);
// Full / Half Duplex V24 Control Handler
bool FCM_V24_ctrl_Handler(u8 event);
// Full / Half Duplex GSM Data Handler
bool FCM_GSM_data_Handler(u16 datalength, u8 *data);
// Full / Half Duplex GSM Control Handler
bool FCM_GSM_ctrl_Handler(u8 event);
// Full / Half Duplex Data transfer Timer Handler
void Tmr_DATA_Handler(u8 timer_id);
// Full / Half Duplex Data Send
void data_Send(void);

/***************************************************************************/
/*  Function   : dxdata_init                                               */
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
void dxdata_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData );

#endif
