/********************************************************************************************/
/*  drivers.c   -  Copyright Wavecom S.A. (c) 2002                                          */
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
/*  File       : drivers.c                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : peripheral drivers functions                              */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\src\drivers.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.08.04 | DPO    | 1.1            | * New driver for M93CX6 SPI flash m
 *           |        |                | emory                              
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* includes */
/* -------- */

#include "adl_global.h"
#include "drv_global.h"
#include "drivers.h"


#define NSTNGS  ( drv_Settings_t * ) NULL
#define NCLBCK  ( void * ) NULL
#define NWRITE  ( drv_Write_t * ) NULL



/* ---------- */
/* prototypes */
/* ---------- */

/* PCF8574 IO Expander driver */
extern void drv_XPDR_I2C_PCF8574_Init   ( void );
extern void drv_XPDR_I2C_PCF8574_Close  ( void );
extern void drv_XPDR_I2C_PCF8574_Write  ( drv_Write_t * );
extern void drv_XPDR_I2C_PCF8574_Read   ( drv_Read_t * );

/* LCD on PCF8574 driver */
extern void drv_LCD_ON_PCF_8574_Init    ( void );
extern void drv_LCD_ON_PCF_8574_Close   ( void );
extern void drv_LCD_ON_PCF_8574_Write   ( drv_Write_t * );

/* KS0719 SPI LCD driver */
extern void drv_LCD_SPI_KS0719_Init    ( void );
extern void drv_LCD_SPI_KS0719_Close   ( void );
extern void drv_LCD_SPI_KS0719_Write   ( drv_Write_t * );

/* MAX6662 SPI Temperature Sensor driver */
extern void drv_SNSR_SPI_MAX6662_Init   ( void );
extern void drv_SNSR_SPI_MAX6662_Close  ( void );
extern void drv_SNSR_SPI_MAX6662_Read   ( drv_Read_t * );

/* M93CX6 SPI Flash Memory driver */
extern void drv_FLASH_SPI_M93CX6_Init   ( void );
extern void drv_FLASH_SPI_M93CX6_Close  ( void );
extern void drv_FLASH_SPI_M93CX6_Read   ( drv_Read_t * );
extern void drv_FLASH_SPI_M93CX6_Write  ( drv_Write_t * );

/* PARA LCD driver */
extern void drv_LCD_PARA_Init    ( void );
extern void drv_LCD_PARA_Close   ( void );
extern void drv_LCD_PARA_Write   ( drv_Write_t * );


/* --------- */
/* variables */
/* --------- */
drv_Table_t drv_Table [] =
{
/*--------------------+------------------+-------+--------+--------+----------------------------+---------------------------+---------------------------+---------------------------*/
/* Driver ID          | Driver State     | Stng  | Handle | Handle1| Init function              | Close function            | Write function            | Read function             */
/*--------------------+------------------+-------+--------+--------+----------------------------+---------------------------+---------------------------+---------------------------*/
{ DRV_LCD_ON_PCF_8574,  DRV_ST_NOT_LOADED, NSTNGS, ERROR,   ERROR,   drv_LCD_ON_PCF_8574_Init,    drv_LCD_ON_PCF_8574_Close,  drv_LCD_ON_PCF_8574_Write,  NCLBCK                    },
{ DRV_XPDR_I2C_PCF_8574,DRV_ST_NOT_LOADED, NSTNGS, ERROR,   ERROR,   drv_XPDR_I2C_PCF8574_Init,   drv_XPDR_I2C_PCF8574_Close, drv_XPDR_I2C_PCF8574_Write, drv_XPDR_I2C_PCF8574_Read },
{ DRV_LCD_SPI_KS0719,   DRV_ST_NOT_LOADED, NSTNGS, ERROR,   ERROR,   drv_LCD_SPI_KS0719_Init,     drv_LCD_SPI_KS0719_Close,   drv_LCD_SPI_KS0719_Write,   NCLBCK                    },
{ DRV_SNSR_SPI_MAX66662,DRV_ST_NOT_LOADED, NSTNGS, ERROR,   ERROR,   drv_SNSR_SPI_MAX6662_Init,   drv_SNSR_SPI_MAX6662_Close, NCLBCK,                     drv_SNSR_SPI_MAX6662_Read },
{ DRV_FLASH_SPI_M93CX6 ,DRV_ST_NOT_LOADED, NSTNGS, ERROR,   ERROR,   drv_FLASH_SPI_M93CX6_Init,   drv_FLASH_SPI_M93CX6_Close, drv_FLASH_SPI_M93CX6_Write, drv_FLASH_SPI_M93CX6_Read },
{ DRV_LCD_PARA,         DRV_ST_NOT_LOADED, NSTNGS, ERROR,   ERROR,   drv_LCD_PARA_Init,           drv_LCD_PARA_Close,         drv_LCD_PARA_Write,         NCLBCK                    },

/* All drivers before this line */                                  
{ DRV_NO_ID,            DRV_ST_NOT_LOADED, NSTNGS, ERROR,   ERROR,   NCLBCK,                      NCLBCK,                     NCLBCK,                     NCLBCK                    }
};






/***************************************************************************/
/*  Function   : drv_Subscribe                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to a peripheral driver                          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Driver ID                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  pSettings         | x |   |   | Settings structure                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool drv_Subscribe( drv_ID_t ID, drv_Settings_t * pSettings )
{
    bool    bReturn = FALSE;
    u8      drvID;
    
    TRACE (( drv_TraceLevel, "Driver Subscription : %.4X", ID ));
    
    /* Check Settings */
    if ( !pSettings )
    {
        TRACE (( drv_TraceLevel, "Settings error" ));
        return FALSE;
    }
    
    /* Run driver initialization function */
    if ( ( drvID = drv_Search ( ID ) ) == 0xFF )
    {
        TRACE (( drv_TraceLevel, "Unknown driver ID" ));
    }
    else if ( drv_Table [ drvID ].State != DRV_ST_NOT_LOADED )
    {
        TRACE (( drv_TraceLevel, "Driver already loaded" ));
    }
    else
    {
        /* Init settings */
        drv_Table [ drvID ].pSettings = pSettings;
        
        /* Set State */
        drv_Table [ drvID ].State = DRV_ST_LOADED;
        
        /* Driver found */
        drv_Table [ drvID ].drvInit();
        
        /* Check Driver State */
        if ( drv_Table [ drvID ].State == DRV_ST_LOADED )
        {
            TRACE (( drv_TraceLevel, "Driver now loaded" ));
            bReturn = TRUE;
        }
        else
        {
            TRACE (( drv_TraceLevel, "Error : Driver not loaded" ));
        }
    }
    
    return bReturn;
}






/***************************************************************************/
/*  Function   : drv_Unsubscribe                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from a peripheral driver                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Driver ID                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool drv_Unsubscribe( drv_ID_t ID )
{
    bool    bReturn = FALSE;
    u8      drvID;
    
    TRACE (( drv_TraceLevel, "Driver Unsubscription : %.4X", ID ));
    
    /* Run driver close function */
    if ( ( drvID = drv_Search ( ID ) ) == 0xFF )
    {
        TRACE (( drv_TraceLevel, "Unknown driver ID" ));
    }
    else if ( drv_Table [ drvID ].State != DRV_ST_LOADED )
    {
        TRACE (( drv_TraceLevel, "Driver not loaded" ));
    }
    else
    {
        /* Driver found */
        drv_Table [ drvID ].drvClose();
        
        /* Set State */
        drv_Table [ drvID ].State = DRV_ST_NOT_LOADED;
        
        TRACE (( drv_TraceLevel, "Driver now unloaded" ));
        bReturn = TRUE;
    }
    
    return bReturn;
}









/***************************************************************************/
/*  Function   : drv_Write                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Write on a peripheral                                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Driver ID                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  pWriteBuffer      | x |   |   | Writing buffer                         */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool drv_Write( drv_ID_t ID, drv_Write_t * pWriteBuffer )
{
    bool    bReturn = FALSE;
    u8      drvID;
    
    TRACE (( drv_TraceLevel, "Driver Write : %.4X", ID ));
    
    /* Check if driver is subscribed */
    if ( ( drvID = drv_Search ( ID ) ) == 0xFF )
    {
        TRACE (( drv_TraceLevel, "Unknown driver ID" ));
    }
    else if ( drv_Table [ drvID ].State != DRV_ST_LOADED )
    {
        TRACE (( drv_TraceLevel, "Driver not loaded" ));
    }
    else if ( !drv_Table [ drvID ].drvWrite )
    {
        TRACE (( drv_TraceLevel, "No Write Operation possible with this driver" ));
    }
    else
    {
        /* Write on Driver */
        drv_Table [ drvID ].drvWrite ( pWriteBuffer );
        TRACE (( drv_TraceLevel, "Write OK" ));
        bReturn = TRUE;
    }
    
    return bReturn;
}






/***************************************************************************/
/*  Function   : drv_Read                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Write on a peripheral                                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Driver ID                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  pReadBuffer       | x |   |   | Reading buffer                         */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool drv_Read ( drv_ID_t ID, drv_Read_t * pReadBuffer )
{
    bool    bReturn = FALSE;
    u8      drvID;
    
    TRACE (( drv_TraceLevel, "Driver Read : %.4X", ID ));
    
    /* Check if driver is subscribed */
    if ( ( drvID = drv_Search ( ID ) ) == 0xFF )
    {
        TRACE (( drv_TraceLevel, "Unknown driver ID" ));
    }
    else if ( drv_Table [ drvID ].State != DRV_ST_LOADED )
    {
        TRACE (( drv_TraceLevel, "Driver not loaded" ));
    }
    else if ( !drv_Table [ drvID ].drvRead )
    {
        TRACE (( drv_TraceLevel, "No Read Operation possible with this driver" ));
    }
    else
    {
        /* Read on Driver */
        drv_Table [ drvID ].drvRead ( pReadBuffer );
        TRACE (( drv_TraceLevel, "Read OK" ));
        bReturn = TRUE;
    }
    
    return bReturn;
}









/***************************************************************************/
/*  Function   : drv_Search                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Search driver table ID                                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Driver ID                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
u8 drv_Search( drv_ID_t ID )
{
    u8  i = 0;
    
    while ( drv_Table [ i ].ID )
    {
        if ( drv_Table [ i++ ].ID == ID )
        {
            return --i;
        }
    }
    
    return 0xFF;
}


