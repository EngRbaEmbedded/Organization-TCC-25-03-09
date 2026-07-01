/********************************************************************************************/
/*  drv_global.h   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/* File    :   drv_global.h                                                 */
/*                                                                          */
/* Scope   :   Global driver library header file                            */
/*                                                                          */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\itf\drv_global.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.08.04 | DPO    | 1.1            | * New driver for M93CX6 SPI flash m
 *           |        |                | emory                              
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __DRV_GLOBAL_H__
#define __DRV_GLOBAL_H__


/***************************************/
/* Include specific driver definitions */
/***************************************/

#include "drv_ks0719.h"
#include "drv_pcf8574.h"
#include "drv_max6662.h"
#include "drv_m93cx6.h"
#include "drv_para.h"
#include "fonts.h"

/***************/
/* Trace Level */
/***************/

extern u8 drv_TraceLevel;


/***************/
/* Drivers IDs */
/***************/

typedef enum
{
    DRV_NO_ID,
    
    /********************************/
    /* I2C based peripheral drivers */
    /********************************/
    DRV_I2C_BASE = 0x1000,
    
    /*******************/
    /* I2C LCD Drivers */
    /*******************/
    DRV_I2C_LCD  = 0x1100,
    
    DRV_LCD_ON_PCF_8574,    // Parallel LCD plugged on PCF8574 remote 8 bits I/O expander
    
    /********************/
    /* I2C IO Expanders */
    /********************/
    DRV_I2C_XPDR = 0x1200,
    
    DRV_XPDR_I2C_PCF_8574,  // Philips PCF8574 remote 8 bits I/O expander
    
    /********************************/
    /* SPI based peripheral drivers */
    /********************************/
    DRV_SPI_BASE = 0x2000,
    
    /*******************/
    /* SPI LCD Drivers */
    /*******************/
    DRV_SPI_LCD  = 0x2100,
    
    DRV_LCD_SPI_KS0719,     // Samsung KS0719 SPI graphical LCD
    
    /***************/
    /* SPI Sensors */
    /***************/
    DRV_SPI_SNSR = 0x2200,
    
    DRV_SNSR_SPI_MAX66662,   // Maxim MAX6662 SPI Temperature Sensor
    
    /**********************/
    /* SPI Flash Memories */
    /*********************/
    DRV_SPI_FLASH = 0x2300,
    
    DRV_FLASH_SPI_M93CX6,   // ST M93CX6 SPI Flash Memory
    
    /*************************************/
    /* PARALLEL based peripheral drivers */
    /*************************************/
    DRV_PARA_BASE = 0x3000,
    
    DRV_LCD_PARA
    
} drv_ID_t;


/**************************/
/* Drivers Settings Union */
/**************************/

typedef union
{
    drv_Settings_PCF_8574_t         Settings_XPDR_PCF8574;
    drv_Settings_LCD_ON_PCF_8574_t  Settings_LCD_ON_PCF_8574;
    drv_Settings_LCD_SPI_KS0719_t   Settings_LCD_SPI_KS0719;
    drv_Settings_SNSR_SPI_MAX6662_t Settings_SNSR_SPI_MAX6662;
    drv_Settings_FLASH_SPI_M93CX6_t Settings_FLASH_SPI_M93CX6;
    drv_Settings_LCD_ON_PARA_t      Settings_LCD_PARA;
} drv_Settings_t;


/**********************************/
/* Drivers Write structures Union */
/**********************************/

typedef union
{
    drv_Write_PCF_8574_t            Write_XPDR_PCF8574;
    drv_Write_LCD_ON_PCF_8574_t     Write_LCD_ON_PCF_8574;
    drv_Write_LCD_SPI_KS0719_t      Write_LCD_SPI_KS0719;
    drv_Write_FLASH_SPI_M93CX6_t    Write_FLASH_SPI_M93CX6;
    drv_Write_LCD_ON_PARA_t         Write_LCD_ON_PARA;
} drv_Write_t;


/*********************************/
/* Drivers Read structures Union */
/*********************************/

typedef union
{
    drv_Read_PCF_8574_t         Read_XPDR_PCF8574;
    drv_Read_SNSR_SPI_MAX6662_t Read_SNSR_SPI_MAX6662;
    drv_Read_FLASH_SPI_M93CX6_t Read_FLASH_SPI_M93CX6;
} drv_Read_t;


/**************/
/* Prototypes */
/**************/

/* Subscribe to a driver */
bool    drv_Subscribe ( drv_ID_t ID, drv_Settings_t * pSettings );

/* Unsubscribe a driver */
bool    drv_Unsubscribe ( drv_ID_t ID );

/* Write on a peripheral */
bool    drv_Write ( drv_ID_t ID, drv_Write_t * pWriteBuffer );

/* Read from a peripheral */
bool    drv_Read ( drv_ID_t ID, drv_Read_t * pReadBuffer );

#endif // __DRV_GLOBAL_H__

