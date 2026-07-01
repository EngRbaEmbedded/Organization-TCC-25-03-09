/********************************************************************************************/
/*  drv_93cx6.h   -  Copyright Wavecom S.A. (c) 2004                                        */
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
/* File    :   drv_93cx6.h                                                  */
/*                                                                          */
/* Scope   :   SPI ST M93CX6 Flash Memory driver definitions                */
/*                                                                          */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Drivers\itf\drv_m93cx6.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.08.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __DRV_STM93CX6_H__
#define __DRV_STM93CX6_H__


// Known flash types
typedef enum
{
    FLASH_SPI_M93C46_06,    // M93C46 & M93C06 types
    FLASH_SPI_M93C56_66,    // M93C56 & M93C66 types
    FLASH_SPI_M93C76_86,    // M93C76 & M93C86 types
    
    FLASH_SPI_M93CX6_LAST
} drv_FLASH_SPI_M93CX6_e;


/*******************/
/* Driver Settings */
/*******************/

typedef struct
{
    u32     CS_Used;                // Used Chip Select
    bool    bWord;                  // Word mode (TRUE) or Byte mode (FALSE)
    drv_FLASH_SPI_M93CX6_e  Type;   // Flash type
} drv_Settings_FLASH_SPI_M93CX6_t;



/*******************************/
/* Driver Read/Write structure */
/*******************************/

typedef struct
{
    u32     Address;    // Byte/Word to read Address
    union
    {
        u8  Byte;           // In byte format
        u16 Word;           // In word format
    }       Data;       // Data field
} drv_Read_FLASH_SPI_M93CX6_t, drv_Write_FLASH_SPI_M93CX6_t;


#endif // __DRV_STM93CX6_H__

