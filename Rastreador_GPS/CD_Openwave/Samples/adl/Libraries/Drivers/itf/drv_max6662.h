/********************************************************************************************/
/*  drv_max6662.h   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/* File    :   drv_max6662h                                                 */
/*                                                                          */
/* Scope   :   SPI Maxim MAX 6662 Temperature Sensor driver definitions     */
/*                                                                          */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\itf\drv_max6662.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __DRV_MAX6662_H__
#define __DRV_MAX6662_H__

/*******************/
/* Driver Settings */
/*******************/

typedef struct
{
    u32 CS_Used;    // Used Chip Select
} drv_Settings_SNSR_SPI_MAX6662_t;



/*************************/
/* Driver Read structure */
/*************************/

typedef struct
{
    s16     Temp;       // Read Temperature
    u8      Digit;      // Temperature precision digits
    bool    bTOverFlag; // TOver Flag value
    bool    bTHighFlag; // THigh Flag value
    bool    bTMaxFlag;  // TMax Flag value
} drv_Read_SNSR_SPI_MAX6662_t;


#endif // __DRV_MAX6662_H__

