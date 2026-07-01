/********************************************************************************************/
/*  lcd_clock.h   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/*  File       : lcd_clock.h                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : ADL LCD clock Sample                                      */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\LCD_Clock\inc\lcd_clock.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  09.12.03 | dpo    | 1.3            | * Add application entry point proto
 *           |        |                | type                               
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.2   Dec 08 2003 15:04:34   dpo
 * * Use Multi-App process
 * * New Flash API
 *  10.01.03 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __ADL_EXAMPLE_LCD_CLOCK__
#define __ADL_EXAMPLE_LCD_CLOCK__                                                        

#include "drv_global.h"

// Flash Object IDs
#define OBJ_LCD_CLOCK_BASE  1

enum
{
    LCD_CLOCK_OBJECT_FLASH_YEAR = OBJ_LCD_CLOCK_BASE,
    LCD_CLOCK_OBJECT_FLASH_TYPE,
    LCD_CLOCK_OBJECT_FLASH_MAX
};

// Index of time strings
enum
{
    TIME_YEAR,
    TIME_MONTH,
    TIME_DAY,
    TIME_HOUR,
    TIME_MINUTE,
    TIME_SECOND,
    TIME_LAST
};

enum
{
    APP_ST_IDLE,
    APP_ST_GET_FIRST_TIME,
    APP_ST_CNUM,
    APP_ST_SEND_SMS,
    APP_ST_SET_CCLK
};

// LCD Drivers structure
typedef struct
{
    drv_ID_t        drvID;
    drv_Settings_t  *drvSettings;
} lcd_drv_t;


/* Prototypes */
// LCD clock 'at+lcdstart' Command Handler 
void Cmd_LCDSTART_Handler(adl_atCmdPreParser_t *paras);
// LCD clock 'at+lcdset' Command Handler 
void Cmd_LCDSET_Handler(adl_atCmdPreParser_t *paras);
// LCD clock Reponse Handler
bool Res_CLOCK_Handler(adl_atResponse_t *paras);
// LCD clock Timer Handler
void Tmr_CLOCK_Handler(u8 paras);
// LCD clock SIM Service Events Handler
void SIM_CLOCK_handler(u8 Event);
// LCD clock SMS Service Event Handler
void SMS_CLOCK_ctrl_Handler(u8 Event, u16 Nb);
// LCD clock SMS Service Data Handler
bool SMS_CLOCK_Handler(ascii *SmsTel, ascii *SmsTimeOrLength, ascii *SmsText);
// LCD clock function to write the clock data on the lcd
void lcd_write_data(u8 Position, ascii *String);
// LCD clock driver initialization
void lcd_clock_driver_init(void);

/***************************************************************************/
/*  Function   : lcdclk_init                                               */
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
void lcdclk_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData );

#endif
