/********************************************************************************************/
/*  drv_pcf8574.c   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/*  File       : drv_pcf8574.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : I2C IO Expander PCF 8574 related drivers definition       */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Drivers\src\drv_pcf8574.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.10.03 | dpo    | 1.3            | * Update to handle u32 Gpio IDs    
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.2            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  30.01.03 | dpo    | 1.1            | * LCD on PCF8574 driver update     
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

/* Driver Table reference */
extern drv_Table_t drv_Table[];


/*************************/
/* LCD on PCF8574 driver */
/*************************/
#define THIS_DRV            DRV_LCD_ON_PCF_8574
#define THIS_DRV_STNGS      Settings_LCD_ON_PCF_8574
#define DDRAM_ADDRESS       0x80
#define OPT_ONLY_MSB        0x40
#define OPT_WRITE_DATA      0x20
#define PCF_FRAME_LEN       5
#define PCF_FRAME_DBL_LEN   ( 2 * PCF_FRAME_LEN )

void drv_LCD_ON_PCF_8574_WriteViaPCF( u8 Options, u8 * Data )
{
    /* Write one or several bytes to LCD, via PCF 8574 */
    drv_Write_PCF_8574_t *  WBuffer;
    u8  Len = 0, MaxLen, Mask;
    
    if ( Options & OPT_ONLY_MSB )
    {
        /* Write only the first byte 4 MSB */
        MaxLen = PCF_FRAME_LEN;
    }
    else
    {
        /* Normal writing */
        MaxLen = ( Options & 0x1F ) * PCF_FRAME_DBL_LEN;
    }
    
    /* Fill WBuffer */
    WBuffer = adl_memGet ( ( u16 ) ( sizeof ( drv_Write_PCF_8574_t ) + MaxLen ) );
    WBuffer->DataLen = MaxLen;
    while ( Len < MaxLen )
    {
        if ( !( ( Len / PCF_FRAME_LEN ) % 2 ) )
        {
            /* MSB of the the Data byte */
            Mask = Data [ Len / PCF_FRAME_DBL_LEN ] >> 4;
        }
        else
        {
            /* LSB of the the Data byte */
            Mask = Data [ Len / PCF_FRAME_DBL_LEN ] & 0x0F;
        }
        
        /* Update mask for Write Data (LCD RS pin state) */
        Mask |= ( Options & OPT_WRITE_DATA );
        
        /* Fill Buffer */
        WBuffer->Data [ Len++ ] = 0x40 | Mask; // R/W : 1 ; E : 0
        WBuffer->Data [ Len++ ] = 0x00 | Mask; // R/W : 0 ; E : 0
        WBuffer->Data [ Len++ ] = 0x80 | Mask; // R/W : 0 ; E : 1
        WBuffer->Data [ Len++ ] = 0x00 | Mask; // R/W : 0 ; E : 0
        WBuffer->Data [ Len++ ] = 0x40 | Mask; // R/W : 1 ; E : 0
    }
    
    /* Write on PCF Driver */
    drv_Write ( DRV_XPDR_I2C_PCF_8574, ( drv_Write_t * ) WBuffer );
    
    /* Release Buffer */
    adl_memRelease ( WBuffer );
}

void drv_LCD_ON_PCF_8574_Init( void )
{
    u8  CommandToWrite [ 3 ];
    
    /* Idle : first call */
    TRACE (( drv_TraceLevel, "LCD On PCF8574 Driver subscription (LCD Settings : %.2X)", Settings.LCDSettings ));
    
    /* Subscribe to PCF8574 driver */
    if ( !drv_Subscribe ( DRV_XPDR_I2C_PCF_8574, ( drv_Settings_t * ) &( Settings.XpdrSettings ) ) )
    {
        /* Error while subscribing driver */
        DRV_STATE_EXT = DRV_ST_NOT_LOADED;
    }
    else
    {
        /* First Init 8-bits mode */
        CommandToWrite[ 0 ] = 0x30;
        drv_LCD_ON_PCF_8574_WriteViaPCF ( 1, CommandToWrite );
        
        /* Init 4-bits mode : write 4 MSB of 0x20 on LCD, via PCF 8574 */
        CommandToWrite[ 0 ] = 0x20;
        drv_LCD_ON_PCF_8574_WriteViaPCF ( OPT_ONLY_MSB, CommandToWrite );
            
        /* Set LCD Settings */
        /* 1 or 2 lines */
        CommandToWrite[ 0 ] = 0x20 | ( Settings.LCDSettings & LCD_OPT_2LINES );
        /* Cursor and Blink On / Off */
        CommandToWrite[ 1 ] = 0x0C | ( Settings.LCDSettings & ( LCD_OPT_CURSOR | LCD_OPT_BLINK ) );
        /* Clear Display and return home */
        CommandToWrite[ 2 ] = 0x01;
        drv_LCD_ON_PCF_8574_WriteViaPCF ( 3, CommandToWrite );
    }
}

void drv_LCD_ON_PCF_8574_Close( void )
{
    TRACE (( drv_TraceLevel, "LCD On PCF8574 Driver unsubscription" ));
    
    /* Unsubscribe from expander driver */
    drv_Unsubscribe ( DRV_XPDR_I2C_PCF_8574 );
}

void drv_LCD_ON_PCF_8574_Write( drv_Write_t * pWrite )
{
    drv_Write_LCD_ON_PCF_8574_t * WriteBuffer = &( pWrite->Write_LCD_ON_PCF_8574 );
    u8 Address = WriteBuffer->Address | DDRAM_ADDRESS;
    
    TRACE (( drv_TraceLevel, "Write on LCD via PCF8574 (Address : %.2X)", WriteBuffer->Address ));
    
    /* First Set DD-RAM Address */
    drv_LCD_ON_PCF_8574_WriteViaPCF ( 1, &Address );
    
    /* Then Send datas */
    drv_LCD_ON_PCF_8574_WriteViaPCF ( ( u8 ) ( WriteBuffer->DataLen | OPT_WRITE_DATA ), WriteBuffer->Data );
}

#undef DDRAM_ADDRESS
#undef OPT_ONLY_MSB
#undef OPT_WRITE_DATA
#undef PCF_FRAME_LEN
#undef PCF_FRAME_DBL_LEN
#undef THIS_DRV_STNGS
#undef THIS_DRV



/******************/
/* PCF8574 driver */
/******************/
#define THIS_DRV        DRV_XPDR_I2C_PCF_8574
#define THIS_DRV_STNGS  Settings_XPDR_PCF8574
#define SLAVE_ADDRESS   0x20


void drv_XPDR_I2C_PCF8574_Init ( void )
{
    /* Idle : first call */
    TRACE (( drv_TraceLevel, "PCF8574 Driver subscription (SCL : %.8X ; SDA : %.8X ; Slv Addre : %.2X)", Settings.I2C_SCL, Settings.I2C_SDA, Settings.SlvAddr ));
    
    /* Open I2C bus */
    DRV_HANDLE = adl_busSubscribe ( ADL_BUS_TYPE_I2C_SOFT | SLAVE_ADDRESS | ( Settings.SlvAddr & 0x0F ),
                                    ADL_IO_ID_U32_TO_U16 ( Settings.I2C_SDA )
                                  | ( ADL_IO_ID_U32_TO_U16 ( Settings.I2C_SCL ) << 16 ) );
                                    
    /* Test Handle */
    if ( DRV_HANDLE < 0 )
    {
        /* Error while opening bus */
        DRV_STATE_EXT = DRV_ST_NOT_LOADED;
        DRV_HANDLE = ERROR;
    }
}

void drv_XPDR_I2C_PCF8574_Close ( void )
{
    TRACE (( drv_TraceLevel, "PCF8574 Driver unsubscription" ));
    
    /* Close I2C bus */
    adl_busUnsubscribe ( DRV_HANDLE );
    
    /* Reset Handle */
    DRV_HANDLE = ERROR;
}

void drv_XPDR_I2C_PCF8574_Write ( drv_Write_t * pWrite )
{
    drv_Write_PCF_8574_t * WriteBuffer = &( pWrite->Write_XPDR_PCF8574 );
    
    TRACE (( drv_TraceLevel, "Write on PCF8574" ));
    
    /* Write on I2C bus */
    adl_busWrite ( DRV_HANDLE, 0x00, WriteBuffer->DataLen, ( void * ) WriteBuffer->Data );
}

void drv_XPDR_I2C_PCF8574_Read ( drv_Read_t * pRead )
{
    drv_Read_PCF_8574_t * ReadBuffer = &( pRead->Read_XPDR_PCF8574 );
    
    TRACE (( drv_TraceLevel, "Read from PCF8574" ));
    
    /* Read from I2C bus */
    adl_busRead ( DRV_HANDLE, 0x00, ReadBuffer->DataLen, ( void * ) ReadBuffer->Data );
}


#undef SLAVE_ADDRESS
#undef THIS_DRV_STNGS
#undef THIS_DRV
