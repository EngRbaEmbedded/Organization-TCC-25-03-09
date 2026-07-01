/********************************************************************************************/
/*  phone_disp_I2C.c   -  Copyright Wavecom S.A. (c) 2003                                   */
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
/*  File       : phone_disp_I2C.c                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Phone_Display_I2C\src\phone_disp_I2C.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.6            | * Add Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.5            | * Update for Q2400 product         
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.4            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  23.10.03 | dpo    | 1.3            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  24.07.03 | dpo    | 1.2            | * Product type detection update    
 * ----------+--------+----------------+-------------------------------------
 *  09.04.03 | dpo    | 1.1            | * Update product type detection    
 * ----------+--------+----------------+-------------------------------------
 *  17.02.03 | dpo    | 1.0            | Initial revision.                  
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

/* I2C bus configuration */
wm_busI2CSoftSettings_t I2CBusSettings =
{
    /* Warning : GPIO settings are done after reading the version label */
    
    0,  // Gpio used as SCL signal
    0   // Gpio used as SDA signal
};

/* I2C bus handle */
s32 I2CBusHandle;

/* Phone Number to Display */
ascii Phone [ 25 ];

/* Network Name to Display */
ascii Network [ 30 ];

/* Flag for first RING */
bool bFirstRing = FALSE;

/* LCD definitions */
#define OPT_ONLY_MSB    0x40
#define OPT_WRITE_DATA  0x20
#define SLAVE_ADDRESS   0x20
#define DDRAM_ADDRESS   0x80
#define LCD_1ST_LINE    0x00
#define LCD_2ND_LINE    0x40

#define PCF_FRAME_LEN       5
#define PCF_FRAME_DBL_LEN   ( 2 * PCF_FRAME_LEN )

/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/

void WriteViaPCF( u8 Options, u8 * Data )
{
    /* Write one or several bytes to LCD, via PCF 8574  */
    /* Data is the buffer to Write                      */
    /* Options can take following values :              */
    /*  OPT_ONLY_MSB -> Write only 4 most significant bits of the Data buffer           */
    /*  OPT_WRITE_DATA | Length -> Write Data buffer on "Length" bytes in Data Mode     */
    /*  Length only ( < 0x20 )  -> Write Data buffer on "Length" bytes in command Mode  */

    
    u8  * CommandToWrite;
    u8  Len = 0, MaxLen, Mask;
    wm_busAccess_t busAccess = { SLAVE_ADDRESS, 0, 0, 0 };
    s32 sReturn;
    
    /* Get Length of buffer */
    if ( Options & OPT_ONLY_MSB )
    {
        /* Write only the first byte 4 MSB */
        MaxLen = PCF_FRAME_LEN;
    }
    else
    {
        /* Normal writing */
        MaxLen = ( ( Options & 0x1F ) > 16 ? 16 :( Options & 0x1F ) ) * PCF_FRAME_DBL_LEN;
    }
    
    /* Check if there is something to write */
    if ( !MaxLen )
    {
        return;
    }
    
    /* Fill CommandToWrite buffer */
    CommandToWrite = ( u8 * ) wm_osGetHeapMemory ( MaxLen );
    while ( Len < MaxLen )
    {
        /* For each byte of Data buffer, process first MSB, then LSB */
        if ( !( ( Len / PCF_FRAME_LEN ) % 2 ) )
        {
            /* MSB of the Data byte */
            Mask = Data [ Len / PCF_FRAME_DBL_LEN ] >> 4;
        }
        else
        {
            /* LSB of the Data byte */
            Mask = Data [ Len / PCF_FRAME_DBL_LEN ] & 0x0F;
        }
        
        /* Update mask for Write Data (LCD RS pin state) */
        Mask |= ( Options & OPT_WRITE_DATA );
        
        /* For each group of 4 bits, the LCD must receive the following sequence
           
           E  R/W RS na D7 D6 D5 D4
           0  1   d  0  x  x  x  x      -> 0x40 | Mask
           0  0   d  0  x  x  x  x      -> 0x00 | Mask
           1  0   d  0  x  x  x  x      -> 0x80 | Mask
           0  0   d  0  x  x  x  x      -> 0x00 | Mask
           0  1   d  0  x  x  x  x      -> 0x40 | Mask

           RS is set to 0 in command mode, or 1 in data mode
        */

        /* Fill Buffer */
        CommandToWrite [ Len++ ] = 0x40 | Mask; // R/W : 1 ; E : 0
        CommandToWrite [ Len++ ] = 0x00 | Mask; // R/W : 0 ; E : 0
        CommandToWrite [ Len++ ] = 0x80 | Mask; // R/W : 0 ; E : 1
        CommandToWrite [ Len++ ] = 0x00 | Mask; // R/W : 0 ; E : 0
        CommandToWrite [ Len++ ] = 0x40 | Mask; // R/W : 1 ; E : 0
    }
    
    {
        ascii * DumpBuff = wm_osGetHeapMemory ( ( u16 ) ( MaxLen * 3 + 1 ) );
        u16 i;
        for ( i = 0 ; i < MaxLen ; i++ )
        {
            wm_sprintf ( ( ascii * ) ( DumpBuff + ( i * 3 ) ), "%.2X ", CommandToWrite[i] );
        }
        wm_osDebugTrace ( 1, DumpBuff );
        wm_osReleaseHeapMemory ( DumpBuff );
    }
    
    /* Write on I2C bus, with SLAVE_ADDRESS = 0x20, if A0=A1=A2=0V on PCF */
    sReturn = wm_busWrite ( I2CBusHandle, &busAccess, ( void * ) CommandToWrite, MaxLen );
    wm_osDebugTrace ( 1, "Bus Write : %d", sReturn );
    
    
    /* Release Buffer */
    wm_osReleaseHeapMemory ( CommandToWrite );
}

void ClearLine ( u8 Pos, u8 Length )
{
    /* Clear requested line, on requested length */
    u8 CommandToWrite = DDRAM_ADDRESS | Pos;

    /* Set Address */
    WriteViaPCF ( 1, &CommandToWrite );

    /* Clear Line */
    WriteViaPCF ( ( u8 ) ( Length | OPT_WRITE_DATA ), "                " );

    /* Set Address */
    WriteViaPCF ( 1, &CommandToWrite );
}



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
    wm_osDebugTrace ( 1, "Phone Number Display on I2C LCD" );
    
    /* Subscribe to unsolicited responses in broadcast mode */
    wm_atUnsolicitedSubscription( WM_AT_UNSOLICITED_BROADCAST );
    
    /* Subscribe to commands in broadcast mode */
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_BROADCAST );

    /* Set the +WIND indications */
    wm_atSendCommand ( 13, WM_AT_SEND_RSP_TO_EMBEDDED, "at+wind=255\r" );

    /* Set Timer to get product version */
    wm_osStartTimer ( 1, FALSE, 5 );
    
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
            /*==================*/
            
            switch ( pMessage->Body.OSTimer.Ident )
            {
                case 1 :
                    /* Get product type */
                    wm_atSendCommand ( 9, WM_AT_SEND_RSP_TO_EMBEDDED, "at+cgmr\r" );
                break;

                case 2 :
                    /* Request network in ascii format */
                    wm_atSendCommand ( 20, WM_AT_SEND_RSP_TO_EMBEDDED, "at+cops=3,0;+cops?\r" );
                break;
            
                case 3 :
                {
                    u8 CommandToWrite [ 3 ];

                    /* Open I2C bus */
                    I2CBusHandle = wm_busOpen ( WM_BUS_SOFT_I2C, WM_BUS_MODE_STANDARD, ( wm_busSettings_u * ) &I2CBusSettings );
                    wm_osDebugTrace ( 1, "Open I2C bus : %d", I2CBusHandle );
            
                    /* First Set 8-bits mode */
                    WriteViaPCF ( 1, "\x30" );
            
                    /* Init 4-bits mode : write 4 MSB of 0x20 on LCD, via PCF 8574 */
                    WriteViaPCF ( OPT_ONLY_MSB, "\x20" );
            
                    /* Set LCD Settings */
                    /* Function Set : 4 bits ; 2 Lines ; 5*7 dot matrix */
                    CommandToWrite[ 0 ] = 0x28;
                    /* Cursor and Blink On */
                    CommandToWrite[ 1 ] = 0x0F;
                    /* Clear Display and return home */
                    CommandToWrite[ 2 ] = 0x01;
                    WriteViaPCF ( 3, CommandToWrite );

                    /* Start Timer to get COPS result */
                    wm_osStartTimer ( 2, TRUE, 50 );
                }
                break;
            }

        break;
    
        case WM_AT_CMD_PRE_PARSER :
            /*==================*/
            if ( !wm_strnicmp ( pMessage->Body.ATCmdPreParser.StrData, "ath", 3 ) )
            {
                wm_osDebugTrace ( 1, "End of call" );
                bFirstRing = FALSE;
                
                /* Clear first line and return home */
                ClearLine ( LCD_1ST_LINE, ( u8 ) wm_strlen ( Phone ) );
            }
        break;
        
        case WM_AT_RESPONSE : 
        {
            ascii * Buffer = pMessage->Body.ATResponse.StrData;
            
            /*==================*/
            if ( !wm_strncmp ( pMessage->Body.ATResponse.StrData, "\r\n+CLCC: ", 7 ) )
            {
                wm_osDebugTrace ( 1, "+CLCC response" );
                
                /* Get phone number */
                wm_strGetParameterString ( Phone, pMessage->Body.ATResponse.StrData, 6 );
                
                /* Set Address */
                WriteViaPCF ( 1, "\x80" );
                
                /* If Number not present, display string */
                if ( !wm_strlen ( Phone ) )
                {
                    wm_strcpy ( Phone, "Incoming Call" );
                }
                    
                /* Trace Number */
                wm_osDebugTrace ( 1, Phone );
                    
                /* Display number */
                WriteViaPCF ( ( u8 ) ( OPT_WRITE_DATA | wm_strlen ( Phone ) ), Phone );
            }
            else if ( !wm_strncmp ( pMessage->Body.ATResponse.StrData, "\r\n+COPS: ", 7 ) )
            {
                ascii NewNetwork [ 30 ];
                
                wm_osDebugTrace ( 1, "+COPS response" );

                /* Get network */
                wm_strGetParameterString ( NewNetwork, pMessage->Body.ATResponse.StrData, 3 );

                /* Trace New Network */
                wm_osDebugTrace ( 1, NewNetwork );
                
                /* Compare Network to current one */
                if ( wm_strcmp ( Network, NewNetwork ) )
                {
                    /* Clear second line and return home */
                    ClearLine ( LCD_2ND_LINE, ( u8 ) wm_strlen ( Network ) );
                    
                    /* Display New Network */
                    wm_strcpy ( Network, NewNetwork );

                    /* Trace New Network */
                    wm_osDebugTrace ( 1, Network );
                    
                    /* Print New Network */
                    WriteViaPCF ( ( u8 ) ( OPT_WRITE_DATA | wm_strlen ( Network ) ), Network );
                }
            }
            else if ( ( wm_strncmp ( Buffer + 2, "OK", 2 ) )
                   && ( wm_strncmp ( Buffer + 2, "ERROR", 5 ) )
                   && ( wm_strncmp ( Buffer + 2, "+CME ERROR", 10 ) ) )
            {
                /* Not OK response : product version */
                /* XXX_09gx.yyyy -> yyyy is the product type */
                wm_osDebugTrace ( 1, "Product Type :" );
                wm_osDebugTrace ( 1, pMessage->Body.ATResponse.StrData );
                
                /* Switch on product type */
                switch ( get_product ( Buffer ) )
                {
                    case PRODUCT_Q24X0 :
                    case PRODUCT_Q24X6 :
                    {
                        wm_osDebugTrace ( 1, "Q24X6 Quik module" );
                        /* Use GPIO 0 and 4 */
                        wm_osDebugTrace ( 1, "Use GPIO 0 and 4" );
                        I2CBusSettings.Scl_Gpio = WM_IO_Q24X6_GPIO_0;
                        I2CBusSettings.Sda_Gpio = WM_IO_Q24X6_GPIO_4;
                    }
                    break;
                    
                    case PRODUCT_Q25X1 :
                        wm_osDebugTrace ( 1, "Q25X1 Quik module" );
                        /* Use GPIO 0 and 4 */
                        wm_osDebugTrace ( 1, "Use GPIO 0 and 4" );
                        I2CBusSettings.Scl_Gpio = WM_IO_Q25X1_GPIO_0;
                        I2CBusSettings.Sda_Gpio = WM_IO_Q25X1_GPIO_4;
                    break;
                    
                    case PRODUCT_Q2XX3 :
                    {
                        wm_osDebugTrace ( 1, "Q24X3 or Q23X3 Quik module" );
                        /* Use GPIO 0 and 4 */
                        wm_osDebugTrace ( 1, "Use GPIO 0 and 4" );
                        I2CBusSettings.Scl_Gpio = WM_IO_Q24X3_GPIO_0;
                        I2CBusSettings.Sda_Gpio = WM_IO_Q24X3_GPIO_4;
                    }
                    break;
                
                    case PRODUCT_P32X6 :
                    {
                        wm_osDebugTrace ( 1, "P32X6 Pac module" );
                        /* Use GPIO 3 and 2 */
                        wm_osDebugTrace ( 1, "Use GPIO 3 and 2" );
                        I2CBusSettings.Scl_Gpio = WM_IO_P32X6_GPIO_3;
                        I2CBusSettings.Sda_Gpio = WM_IO_P32X6_GPIO_2;
                    }
                    break;
                    
                    case PRODUCT_P3XX3 :
                    {
                        wm_osDebugTrace ( 1, "P32X3 or P31X3 Pac module" );
                        /* Use GPIO 3 and 2 */
                        wm_osDebugTrace ( 1, "Use GPIO 3 and 2" );
                        I2CBusSettings.Scl_Gpio = WM_IO_P32X3_GPIO_3;
                        I2CBusSettings.Sda_Gpio = WM_IO_P32X3_GPIO_2;
                    }
                    break;
                    
                    case PRODUCT_P51X6 :
                    {
                        wm_osDebugTrace ( 1, "P51X6 Pac module" );
                        /* Use GPIO 10 and 11 */
                        wm_osDebugTrace ( 1, "Use GPIO 10 and 11" );
                        I2CBusSettings.Scl_Gpio = WM_IO_P51X6_GPIO_10;
                        I2CBusSettings.Sda_Gpio = WM_IO_P51X6_GPIO_11;
                    }
                    break;
                }
                
                /* Start Timer to open I2C bus */
                wm_osStartTimer ( 3, FALSE, 50 );
            }
        }
        break;
     
        case WM_AT_UNSOLICITED :
            /*=====================*/
            if ( ( !wm_strcmp ( pMessage->Body.ATUnsolicited.StrData, "\r\nRING\r\n" ) )
              && !bFirstRing )
            {
                wm_osDebugTrace ( 1, "Incoming call" );
                bFirstRing = TRUE;
                
                /* Send at+clcc to get the phone number */
                wm_atSendCommand ( 9, WM_AT_SEND_RSP_TO_EMBEDDED, "at+clcc\r" );
            }
            else if ( !wm_strncmp ( pMessage->Body.ATUnsolicited.StrData, "\r\n+WIND: 6,", 11 ) )
            {
                wm_osDebugTrace ( 1, "End of call" );
                bFirstRing = FALSE;
                
                /* Clear first line and return home */
                ClearLine ( LCD_1ST_LINE, ( u8 ) wm_strlen ( Phone ) );
            }
            else if ( !wm_strcmp ( pMessage->Body.ATUnsolicited.StrData, "\r\n+WIND: 0\r\n" ) )
            {
                wm_osDebugTrace ( 1, "No SIM" );
                
                /* Clear Second line and return home */
                ClearLine ( LCD_2ND_LINE, ( u8 ) wm_strlen ( Network ) );

                Network [ 0 ] = 0;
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
