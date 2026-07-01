/********************************************************************************************/
/*  drv_ks0719.c   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/*  File       : drv_ks0719.c                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : SPI LCD Samsung KS 0719 driver                            */
/*                                                                         */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\src\drv_ks0719.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.3            | * Add Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.2            | * Update for Q2400 product         
 * ----------+--------+----------------+-------------------------------------
 *  10.04.03 | dpo    | 1.1            | * Update SPI speed according to pro
 *           |        |                | duct type                          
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
#include "fonts.h"

/* Driver Table reference */
extern drv_Table_t drv_Table[];


/*************************/
/* KS0719 SPI LCD driver */
/*************************/
#define THIS_DRV        DRV_LCD_SPI_KS0719
#define THIS_DRV_STNGS  Settings_LCD_SPI_KS0719

void drv_LCD_SPI_KS0719_Write_Command( u16 Len, u8 * Data )
{
    /* Set RS signal to 0 for command */
    adl_ioWrite ( DRV_HANDLE1, Settings.RS_Gpio, 0 );
    
    /* Send command on SPI bus */
    adl_busWrite ( DRV_HANDLE, 0x00, Len, Data );
}

void drv_LCD_SPI_KS0719_Write_Data( u8 XPos, u8 YPos, u16 Len, u8 * Data )
{
    u8  PositionCommand[ 3 ];
    
    /* Set Position Command buffer */
    PositionCommand[ 0 ] = 0xB0 | ( YPos & 0x0F );  // Set LCD Row
    PositionCommand[ 1 ] = 0x10 | ( XPos >> 4 );    // Set LCD Column MSB
    PositionCommand[ 2 ] = 0x00 | ( XPos & 0x0F );  // Set LCD Column LSB
        
    /* Set Position */
    drv_LCD_SPI_KS0719_Write_Command ( 3, PositionCommand );
        
    /* Set RS signal to 1 for Data */
    adl_ioWrite ( DRV_HANDLE1, Settings.RS_Gpio, Settings.RS_Gpio );
        
    /* Send data on SPI bus */
    adl_busWrite ( DRV_HANDLE, 0x00, Len, Data );
}

void drv_LCD_SPI_KS0719_Clear( void )
{
    u8 * ClearTemplate = NULL;
    u8 i;
    
    TRACE (( drv_TraceLevel, "KS0719 LCD Driver Clear" ));

    /* Fill Clear Template */
    ClearTemplate = adl_memGet ( KS0719_NB_COLS );
    for ( i = 0 ; i < KS0719_NB_COLS ; i++ )
    {
        ClearTemplate[ i ] = 0;
    }
    
    /* Clear each line */
    for ( i = 0 ; i < KS0719_NB_LINES ; i++ )
    {
        /* Clear line */
        drv_LCD_SPI_KS0719_Write_Data ( 0, i, KS0719_NB_COLS, ClearTemplate );
    }
        
    /* Release Memory */
    adl_memRelease ( ClearTemplate );
}

void drv_LCD_SPI_KS0719_Init( void )
{
    u32 Spi_Speed;
    adl_ioProductTypes_e ProductType = adl_ioGetProductType();
    
    /* Idle : first call */
    TRACE (( drv_TraceLevel, "KS0719 LCD Driver subscription (RS : %.8X ; CS %.8X)", Settings.RS_Gpio, Settings.CS_Used ));
        
    /* Test product type to get the maximum SPI Clock speed */
    if ( ( ProductType == ADL_IO_PRODUCT_TYPE_Q24X0 )
      || ( ProductType == ADL_IO_PRODUCT_TYPE_Q24X6 )
      || ( ProductType == ADL_IO_PRODUCT_TYPE_P32X6 )
      || ( ProductType == ADL_IO_PRODUCT_TYPE_Q25X1 ) )
    {
        Spi_Speed = ADL_BUS_SPI_SCL_SPEED_13Mhz;
    }
    else
    {
        Spi_Speed = ADL_BUS_SPI_SCL_SPEED_3_25Mhz;
    }
    
    /* Open SPI bus */
    DRV_HANDLE = adl_busSubscribe ( ADL_BUS_TYPE_SPI | Settings.CS_Used,
                                    Spi_Speed | ADL_BUS_SPI_CLK_MODE_3 );
        
    /* Allocate RS Gpio */
    DRV_HANDLE1 = adl_ioSubscribe( Settings.RS_Gpio, 0, 0, 0, ( adl_ioHdlr_f ) NULL );
        
    /* Check Handles */
    if ( ( DRV_HANDLE < 0 ) || ( DRV_HANDLE1 < 0 ) )
    {
        /* Error on bus or gpio open */
        DRV_STATE_EXT = DRV_ST_NOT_LOADED;
        if ( DRV_HANDLE >= 0 )
        {
            adl_busUnsubscribe ( DRV_HANDLE );
        }
        if ( DRV_HANDLE1 >= 0 )
        {
            adl_ioUnsubscribe ( DRV_HANDLE1 );
        }
        DRV_HANDLE = ERROR;
        DRV_HANDLE1 = ERROR;
    }
    else
    {
        u8  InitBuffer[ 25 ], i = 0;
        
        /* Set Initialization buffer */
        InitBuffer[ i++ ] = 0xE2;   // reset
        InitBuffer[ i++ ] = 0xE2;   // reset
        InitBuffer[ i++ ] = 0x48;   // set partial display duty ratio
        InitBuffer[ i++ ] = 0x69;   //  2nd byte
        InitBuffer[ i++ ] = 0xA0;   // ADC select : 0
        InitBuffer[ i++ ] = 0xC0;   // SHL select : 0
        InitBuffer[ i++ ] = 0x44;   // set initial COM0 register
        InitBuffer[ i++ ] = 0x00;   //  2nd byte
        InitBuffer[ i++ ] = 0x40;   // set initial display line register
        InitBuffer[ i++ ] = 0x00;   //  2nb byte
        InitBuffer[ i++ ] = 0xA4;   // entire display : normal
        InitBuffer[ i++ ] = 0xA6;   // reverse display : normal
        InitBuffer[ i++ ] = 0xAB;   // oscillator start
        InitBuffer[ i++ ] = 0x67;   // select DCDC step up
        InitBuffer[ i++ ] = 0x25;   // select regulator resistor
        InitBuffer[ i++ ] = 0x57;   // select LCD bias
        InitBuffer[ i++ ] = 0x2F;   // power control
        InitBuffer[ i++ ] = 0xAF;   // Display ON
        InitBuffer[ i++ ] = 0xAC;   // Set static indicator mode
        InitBuffer[ i++ ] = 0x81;   //  2nd byte
        InitBuffer[ i++ ] = 0x25;   // select regulator resistor
        
        /* Write initialization buffer */
        drv_LCD_SPI_KS0719_Write_Command ( i, InitBuffer );

        /* Clear Display */
        drv_LCD_SPI_KS0719_Clear();
    }
}

void drv_LCD_SPI_KS0719_Close( void )
{
    TRACE (( drv_TraceLevel, "KS0719 LCD Driver unsubscription" ));
        
    /* Close SPI bus */
    adl_busUnsubscribe ( DRV_HANDLE );

    /* Release RS gpio */
    adl_ioUnsubscribe ( DRV_HANDLE1 );

    DRV_HANDLE = ERROR;
    DRV_HANDLE1 = ERROR;
}

void drv_LCD_SPI_KS0719_Write( drv_Write_t * pWrite )
{
    u8 * sBuffer = NULL;
    u16 sLen = 0;
    
    drv_Write_LCD_SPI_KS0719_t * WriteBuffer = &( pWrite->Write_LCD_SPI_KS0719 );
        
    TRACE (( drv_TraceLevel, "KS0719 LCD Driver write (X %d ; Y %d ; Mode %d)", WriteBuffer->XPos, WriteBuffer->YPos, WriteBuffer->Options ));
        
    /* Test mode */
    if ( WriteBuffer->Options & LCD_SPI_CLEAR )
    {
        /* Clear Mode */
        drv_LCD_SPI_KS0719_Clear();
        return;
    }
    else if ( WriteBuffer->Options & LCD_SPI_TEXT )
    {
        u8  i, j, CurPos = 0;
        u8  *PicBuffer;
        
        /* Text mode */
        sLen = WriteBuffer->DataLen * ( FONT_CHR_AND_SP_W );
        sBuffer = adl_memGet ( sLen );
        
        /* Fill buffer from font table */
        for ( i = 0 ; i < WriteBuffer->DataLen ; i++ )
        {
            if ( ( PicBuffer = font_GetPicture ( WriteBuffer->Data[ i ] ) ) != NULL )
            {
                /* Picture found, copy it to buffer */
                wm_memcpy ( ( ascii * ) ( sBuffer + CurPos ), ( ascii * ) ( PicBuffer ), FONT_CHAR_WIDTH );
                
                /* Update CurPos */
                CurPos += FONT_CHAR_WIDTH;
                
                /* Add spaces */
                for ( j = 0 ; j < FONT_SPACE_WIDTH ; j++ )
                {
                    sBuffer[ CurPos++ ] = 0;
                }
            }
        }
    }
    else
    {
        /* Graphical mode */
        
        if ( ( WriteBuffer->Options & LCD_SPI_GR_WIDTH )
          && ( WriteBuffer->Options & 0x00FF ) )
        {
            /* Multi-Line mode, only available in API mode */
            u8  LineOffset = 0,
                LineOffsetMax = WriteBuffer->DataLen / ( WriteBuffer->Options & 0x00FF );

            for ( LineOffset = 0 ; LineOffset < LineOffsetMax ; LineOffset++ )
            {
                /* Display Each Line */
                drv_LCD_SPI_KS0719_Write_Data ( WriteBuffer->XPos,
                                                ( u8 ) ( WriteBuffer->YPos + LineOffset ),
                                                ( u16 ) ( WriteBuffer->Options & 0x00FF ),
                                                WriteBuffer->Data + ( ( WriteBuffer->Options & 0x00FF ) * LineOffset ) );
            }

            return;
        }
        else
        {
            /* Single-Line mode */
            sLen = WriteBuffer->DataLen;
            sBuffer = adl_memGet ( sLen );
            wm_memcpy ( ( ascii * ) ( sBuffer ), ( ascii * ) ( WriteBuffer->Data ), sLen );
        }
    }
    
    /* Write data on bus */
    drv_LCD_SPI_KS0719_Write_Data ( WriteBuffer->XPos, WriteBuffer->YPos, sLen, sBuffer );
    
    /* Release memory */
    adl_memRelease ( sBuffer );
    sLen = 0;
}

#undef THIS_DRV_STNGS
#undef THIS_DRV

