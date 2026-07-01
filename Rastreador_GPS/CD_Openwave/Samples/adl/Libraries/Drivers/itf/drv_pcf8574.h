/********************************************************************************************/
/*  drv_pcf8574.h   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/* File    :   drv_pcf8574.h                                                */
/*                                                                          */
/* Scope   :   I2C IO Expander Philips PCF 8574 related drivers definition  */
/*                                                                          */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\itf\drv_pcf8574.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __DRV_PCF8574_H__
#define __DRV_PCF8574_H__


/********************/
/* Drivers Settings */
/********************/

typedef struct
{
    u32 I2C_SDA;    // Used gpio for SDA
    u32 I2C_SCL;    // Used gpio for SCL
    u8  SlvAddr;    // Used Slave Address (A0, A1 and A2 pin values)
} drv_Settings_PCF_8574_t;

typedef struct
{
    drv_Settings_PCF_8574_t XpdrSettings;   // IO Expander settings
    u8                      LCDSettings;    // Cursor and Blink On/Off, 1 or 2 lines
} drv_Settings_LCD_ON_PCF_8574_t;

/***************/
/* LCD options */
/***************/
#define LCD_OPT_2LINES  0x08
#define LCD_OPT_CURSOR  0x02
#define LCD_OPT_BLINK   0x01
#define LCD_2ND_LINE    0x40



/***********************************/
/* Drivers Write & Read structures */
/***********************************/

typedef struct
{
    u16 DataLen;    // Length of data to write
    u8  Data[ 1 ];  // Data to write
} drv_Write_PCF_8574_t, drv_Read_PCF_8574_t;

typedef struct
{
    u8  Address;    // DD-RAM Address
    u16 DataLen;    // Length of data to write
    u8  Data[ 1 ];  // Data to write
} drv_Write_LCD_ON_PCF_8574_t;



#endif // __DRV_PCF8574_H__

