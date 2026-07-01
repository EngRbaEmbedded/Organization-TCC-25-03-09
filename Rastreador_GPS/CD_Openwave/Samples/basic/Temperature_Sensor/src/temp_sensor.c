/********************************************************************************************/
/*  temp_sensor.c   -  Copyright Wavecom S.A. (c) 2002										*/
/*																							*/
/*																							*/
/* DISCLAIMER OF WARRANTY																    */
/* ======================																    */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by Wavecom S.A. in relation to the Software of the uses to which it may be put by you,   */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. Wavecom S.A. shall furthermore be under no obligation      */
/* to provide support of any nature for the Software and the Documentation.				    */
/*																						    */
/* LIMIT OF LIABILITY																	    */
/* ==================																		*/
/* In no event shall Wavecom S.A. be liable for any loss or damages whatsoever or howsoever	*/
/* caused arising directly or indirectly in connection with this licence, the Software,		*/
/* its use or otherwise except to the extent that such liability may not be lawfully		*/
/* excluded. Notwithstanding the generality of the foregoing, Wavecom S.A. expressly		*/
/* excludes liability for indirect, special, incidental or consequential loss or damage		*/
/* which may arise in respect of the Software or its use, or in respect of other equipment	*/
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.	*/
/*																						    */
/********************************************************************************************/

/***************************************************************************/
/*  File       : temp_sensor.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Temperature_Sensor\src\temp_sensor.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.9            | * Add Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.8            | * Update for Q2400 product         
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.7            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  27.10.03 | dpo    | 1.6            | * Update for Open-AT V4            
 * ----------+--------+----------------+-------------------------------------
 *  24.07.03 | dpo    | 1.5            | * Product detection update         
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.4            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  09.04.03 | dpo    | 1.3            | * Update SPI processing            
 * ----------+--------+----------------+-------------------------------------
 *  11.12.02 | dpo    | 1.2            | * Product detection update         
 * ----------+--------+----------------+-------------------------------------
 *  02.12.02 | dpo    | 1.1            | * Bus access mode update           
 * ----------+--------+----------------+-------------------------------------
 *  14.11.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"
#include "get_product.h"


/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmCustomStack                                                      */
/*  wm_apmCustomStackSize                                                  */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
#define wm_apmCustomStackSize   1024
u32 wm_apmCustomStack[ wm_apmCustomStackSize / 4 ];


/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/

/* SPI bus configuration */
wm_busSPI1Settings_t SPIBusSettings =
{
    WM_BUS_SPI_SCL_SPEED_3_25Mhz,   // Clock Speed
    WM_BUS_SPI_SCK_MODE_0,          // Clock Mode
    0,                              // Chip Select -> To be defined according to product type
    WM_BUS_SPI_CS_POL_LOW,          // Chip Select Polarity
    WM_BUS_SPI_MSB_FIRST,           // Send Msb first
    0,                              // Gpio Index -> To be defined according to product type
    WM_BUS_SPI_FRAME_HANDLING       // Gpio Handling
};

wm_busAccess_t SPI_AccessMode =
{
    0,              // No Address
    0,              // Opcode, to be set according to pruduct type
    8,              // 8 bits opcode length
    0,              // No Address
};

/* SPI bus handle */
s32 SPIBusHandle;

/* Temperature stored */
s16 Temp_stored;
u16 Digit_stored;

/* Timer IDs */
#define TIMER_INIT  1
#define TIMER_READ  2


/***************************************************************************/
/*  Function   : wm_apmAppliInit                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application initialisation                       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 wm_apmAppliInit ( wm_apmInitType_e  InitType )
{
    wm_osDebugTrace ( 1, "Embedded : Appli Init" );
    
    /* Start Init Timer to get product type */
    wm_osStartTimer ( TIMER_INIT, FALSE, 5 );
    
    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliParser                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Customer task body                                        */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 wm_apmAppliParser ( wm_apmMsg_t * pMessage )
{
    switch (pMessage->MsgTyp)
    {
        case WM_OS_TIMER :
            switch ( pMessage->Body.OSTimer.Ident )
            {
                case TIMER_INIT :
                    /* Get product type */
                    wm_atSendCommand ( 9, WM_AT_SEND_RSP_TO_EMBEDDED, "at+cgmr\r" );
                break;
                
                case TIMER_READ :
                {
                    /*==================*/
                    s32 ReadResult;
                    u16 TempBuff, Digit;
                    s16 Temp;
                    ascii UnsStr [ 256 ];
                    u8 ReadBuffer[ 2 ];
                    
                    /* Read temperature */
                    ReadResult = wm_busRead ( SPIBusHandle, &SPI_AccessMode, ReadBuffer, 2 );
                    wm_osDebugTrace ( 1, "Read temperature result : %d", ReadResult );
                    
                    /* Format TempBuff */
                    TempBuff =  ( u16 ) ( ReadBuffer[ 0 ] ) << 8;
                    TempBuff += ( u16 ) ( ReadBuffer[ 1 ] );
                    
                    /* Get sign flag */
                    Temp     = TempBuff & 0x1000 ? -1 : 1;
                    
                    /* Get Temperature value */
                    TempBuff &= 0x7FFF;
                    TempBuff >>= 3;
                
                    /* Get Temperature */
                    Temp *= TempBuff >> 4;
                    
                    /* Get Temperature digit */
                    Digit = ( ( ( u32 ) ( TempBuff & 0x000F ) ) * 625 ) / 100;
                    
                    if ( ( Temp_stored != Temp )
                      || ( Digit_stored != Digit ) )
                    {
                        /* Store new temperature */
                        Temp_stored = Temp;
                        Digit_stored = Digit;
                        
                        /* Print temperature */
                        wm_sprintf ( UnsStr, "\r\n+TEMP: %d,%.2d °C\r\n", Temp, Digit );
                        wm_atSendUnsolicitedExternalApp ( ( u16 ) ( wm_strlen ( UnsStr ) + 1 ), UnsStr );
                    }
                }
                break;
            }
        break;
        
        case WM_AT_RESPONSE :
        {
            u32 BusType = WM_BUS_SPI1;
            if ( wm_strncmp ( pMessage->Body.ATResponse.StrData + 2, "OK", 2 ) )
            {
                /* Not OK response : product version */
                /* XXX_09gx.yyyy -> yyyy is the product type */
                wm_osDebugTrace ( 1, "Product Type :" );
                wm_osDebugTrace ( 1, pMessage->Body.ATResponse.StrData );
                
                /* Switch on product type */
                switch ( get_product ( pMessage->Body.ATResponse.StrData ) )
                {
                    case PRODUCT_Q24X0 :
                    case PRODUCT_Q24X6 :
                        wm_osDebugTrace ( 1, "Q24X6 Quik module" );
                        
                        /* Use GPO 3 as chip select */
                        wm_osDebugTrace ( 1, "Use GPO 3 as chip select" );
                        SPIBusSettings.ChipSelect = WM_BUS_SPI_ADDRESS_CS_GPIO;
                        SPIBusSettings.GpioChipSelect = WM_IO_Q24X6_GPO_3;
                        wm_osDebugTrace ( 1, "CS : %.8X", SPIBusSettings.GpioChipSelect );
                        
                        /* Opcode on 32 bits */
                        SPI_AccessMode.Opcode = ( u32 ) ( 0xC1L ) << 24;    // Read Temp Register from the MAX 6662
                    break;
                    
                    case PRODUCT_Q25X1 :
                        wm_osDebugTrace ( 1, "Q25X1 Quik module" );
                        
                        /* Use GPO 3 as chip select */
                        wm_osDebugTrace ( 1, "Use GPO 3 as chip select" );
                        SPIBusSettings.ChipSelect = WM_BUS_SPI_ADDRESS_CS_GPIO;
                        SPIBusSettings.GpioChipSelect = WM_IO_Q25X1_GPO_3;
                        wm_osDebugTrace ( 1, "CS : %.8X", SPIBusSettings.GpioChipSelect );
                        
                        /* Opcode on 32 bits */
                        SPI_AccessMode.Opcode = ( u32 ) ( 0xC1L ) << 24;    // Read Temp Register from the MAX 6662
                    break;
                    
                    case PRODUCT_Q2XX3 :
                        wm_osDebugTrace ( 1, "Q24X3 or Q23X3 Quik module" );
                        
                        /* Use SPI_EN as chip select */
                        wm_osDebugTrace ( 1, "Use SPI_EN as chip select" );
                        SPIBusSettings.ChipSelect = WM_BUS_SPI_ADDRESS_SPI_EN;
                        
                        /* Opcode on 8 bits */
                        SPI_AccessMode.Opcode = 0xC1;    // Read Temp Register from the MAX 6662
                    break;

                    case PRODUCT_P32X6 :
                        wm_osDebugTrace ( 1, "P32X6 Pac module" );
                        
                        /* Use GPIO 8 as chip select */
                        wm_osDebugTrace ( 1, "Use GPIO 8 as chip select" );
                        SPIBusSettings.ChipSelect = WM_BUS_SPI_ADDRESS_CS_GPIO;
                        SPIBusSettings.GpioChipSelect = WM_IO_P32X6_GPIO_8;
                        
                        /* Opcode on 32 bits */
                        SPI_AccessMode.Opcode = ( u32 ) ( 0xC1L ) << 24;    // Read Temp Register from the MAX 6662
                    break;
                    
                    case PRODUCT_P3XX3 :
                        wm_osDebugTrace ( 1, "P32X3 or P31X3 Pac module" );
                        
                        /* Use SPI_EN as chip select */
                        wm_osDebugTrace ( 1, "Use SPI_EN as chip select" );
                        SPIBusSettings.ChipSelect = WM_BUS_SPI_ADDRESS_SPI_EN;
                        
                        /* Opcode on 8 bits */
                        SPI_AccessMode.Opcode = 0xC1;    // Read Temp Register from the MAX 6662
                    break;

                    case PRODUCT_P51X6 :
                        wm_osDebugTrace ( 1, "P5186 Pac module" );
                        
                        /* Use GPIO 9 as chip select */
                        wm_osDebugTrace ( 1, "Use GPIO 9 as chip select" );
                        SPIBusSettings.ChipSelect = WM_BUS_SPI_ADDRESS_CS_GPIO;
                        SPIBusSettings.GpioChipSelect = WM_IO_P51X6_GPIO_9;
                        
                        /* Opcode on 32 bits */
                        SPI_AccessMode.Opcode = ( u32 ) ( 0xC1L ) << 24;    // Read Temp Register from the MAX 6662
                        
                        /* Bus type is SPI 3 */
                        BusType = WM_BUS_SPI3;
                    break;
                }
                
                wm_osDebugTrace ( 1, "Opcode for read temperature : %.8X", SPI_AccessMode.Opcode );
                
                /* Open SPI bus */
                SPIBusHandle = wm_busOpen ( BusType, WM_BUS_MODE_STANDARD, ( wm_busSettings_u * ) &SPIBusSettings );
                wm_osDebugTrace ( 1, "SPI bus open, result : %d", SPIBusHandle );
    
                /* Test if bus handle is correctly openned */
                if ( SPIBusHandle >= 0 )
                {
                    /* Set 1s cyclic timer */
                    wm_osStartTimer ( TIMER_READ, TRUE, 10 );
                }
            }
        }
        break;
    
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type" );
        break;
  
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}



/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmTask                                                             */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
const wm_apmTask_t wm_apmTask[] =
{
{ wm_apmCustomStackSize, wm_apmCustomStack, wm_apmAppliInit, wm_apmAppliParser },
{ 0, NULL, NULL, NULL },
{ 0, NULL, NULL, NULL }
};
