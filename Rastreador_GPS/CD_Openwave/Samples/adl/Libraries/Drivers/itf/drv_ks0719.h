/********************************************************************************************/
/*  drv_ks0719.h   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/* File    :   drv_ks0719.h                                                 */
/*                                                                          */
/* Scope   :   SPI LCD Samsung KS 0719 driver definitions                   */
/*                                                                          */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\itf\drv_ks0719.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __DRV_KS0719_H__
#define __DRV_KS0719_H__

/*******************/
/* Driver Settings */
/*******************/

typedef struct
{
    u32                 RS_Gpio;    // Gpio used for RS input
    u32                 CS_Used;    // Used Chip Select
} drv_Settings_LCD_SPI_KS0719_t;

/*********************/
/* KS0719 Dimensions */
/*********************/

#define KS0719_NB_ROWS      105
#define KS0719_NB_COLS      160
#define KS0719_LINE_HEIGHT  8
#define KS0719_NB_LINES     ( ( KS0719_NB_ROWS / KS0719_LINE_HEIGHT ) + 1 )



/**************************/
/* Driver Write structure */
/**************************/

typedef struct
{
    u8  XPos;       // Horizontal position
    u8  YPos;       // Vertical position
    u16 Options;    // Write options
    u16 DataLen;    // Length of data to write
    u8  Data[ 1 ];  // Data to write
} drv_Write_LCD_SPI_KS0719_t;

/*****************/
/* Write Options */
/*****************/

#define LCD_SPI_TEXT        0x0100
#define LCD_SPI_GR_WIDTH    0x0200
#define LCD_SPI_CLEAR       0x0400



#endif // __DRV_KS0719_H__

