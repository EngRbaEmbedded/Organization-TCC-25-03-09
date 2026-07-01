/********************************************************************************************/
/*  telemetry.h   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/*  File       : telemetry.h                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : ADL Telemetry Sample                                      */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Telemetry\inc\telemetry.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.2            | * Use Multi-App process * New Flash
 *           |        |                |  API                               
 * ----------+--------+----------------+-------------------------------------
 *  13.08.03 | dpo    | 1.1            | * Update Flash Object IDs          
 * ----------+--------+----------------+-------------------------------------
 *  19.12.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __ADL_EXAMPLE_TELEMETRY__
#define __ADL_EXAMPLE_TELEMETRY__                                                        

// Flash Object IDs
#define TELE_OBJECT_FLASH_TEL   ( u16 ) ( 1 )
#define TELE_OBJECT_FLASH_IOSET ( u16 ) ( 2 )



/* prototypes */
// Telemetry 'at+tel' Command Handler 
void Cmd_TEL_Handler(adl_atCmdPreParser_t *paras);
// Telemetry 'at+telestart' Command Handler 
void Cmd_IOSET_Handler(adl_atCmdPreParser_t *paras);
// Telemetry SIM Service Events Handler
void SIM_TELE_handler(u8 Event);
// Telemetry SMS Service Event Handler
void SMS_TELE_ctrl_Handler(u8 Event, u16 Nb);
// Telemetry SMS Service Data Handler
bool SMS_TELE_Handler(ascii *SmsTel, ascii *SmsTimeOrLength, ascii *SmsText);
// Telemetry GPIO Service Handler
void GPIO_TELE_handler(u8 gpio_handle, u32 gpio_result);
// Telemetry function to set the new set of gpio
void io_Reset(void);
// Telemetry function to send a report with the state of gpio
void io_Report(void);
// Telemetry table to get the definition of a gpio with its index
u32 io_Table(u8 AT_Index);


/***************************************************************************/
/*  Function   : tele_init                                                 */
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
void tele_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData );


#endif


