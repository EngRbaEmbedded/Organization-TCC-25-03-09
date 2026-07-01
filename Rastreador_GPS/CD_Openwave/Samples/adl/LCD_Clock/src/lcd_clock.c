/********************************************************************************************/
/*  lcd_clock.c   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/*  File       : lcd_clock.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL LCD clock Sample                                      */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\LCD_Clock\src\lcd_clock.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.09.04 | DPO    | 1.9            | *   Resolution for 25970: Exception
 *           |        |                |  in RTE on driver unsubscription fr
 *           |        |                | om LCD_Clock sample                
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.8            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.7            | * Add Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.6            | * Update for Q2400 product         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.5            | * Use Multi-App process * New Flash
 *           |        |                |  API                               
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.4            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  03.10.03 | dpo    | 1.3            | * Update for P5186 product         
 * ----------+--------+----------------+-------------------------------------
 *  02.10.03 | dpo    | 1.2            | * Add Q24XX products support       
 * ----------+--------+----------------+-------------------------------------
 *  14.01.03 | fdn    | 1.1            | * Several minor bugs fixed.        
 * ----------+--------+----------------+-------------------------------------
 *  10.01.03 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "multi_app.h"
#include "lcd_clock.h"

/* Constants */

// Application name
static const ascii * lcdclk_NameBuffer = "Wavecom LCD Clock";

static const ascii * LCDCLK_STR_CMD_START  =   "AT+LCDSTART";
static const ascii * _LCDCLK_STR_CMD_SET    =   "AT+LCDSET";
#define LCDCLK_STR_CMD_SET      ( ascii * ) _LCDCLK_STR_CMD_SET

/* variables */
static lcd_drv_t *lcd_clock_DrvTable;

static ascii Phone [ 20 ];       // SIM card phone number
static ascii Time [ TIME_LAST ] [ 3 ];   // Time strings

static adl_ioProductTypes_e lcd_clock_ProductType;

static bool lcd_type_known = FALSE;
static u8 lcd_type;
static u8 flash_Year;
static u16 lcd_clock_timeout_period = 10;     // in 1/10 of a second
static s8 sms_lcd_clock_Handle_txt;
static u8 lcd_clock_appliState;     // Application Main State
static adl_tmr_t *tmr_lcd_clock;
static u32 GPIO_2 = 0x0, GPIO_3 = 0x0, GPIO_4 = 0x0;
static u8 LCD_TRACE_LEVEL;
static ascii * lcdclk_PinCode;


/* Load Driver function */
void lcdclock_LoadDriver ( void )
{
    // If LCD type is set
    if ( lcd_type_known )
    {
        if ( lcd_type < 3 )
        {
            // lcd_type has been set
            if ( !drv_Subscribe(lcd_clock_DrvTable[lcd_type].drvID, lcd_clock_DrvTable[lcd_type].drvSettings) )
                TRACE (( LCD_TRACE_LEVEL, "Driver LCD %d subscription error", lcd_type ));
            else
            {
                TRACE (( LCD_TRACE_LEVEL, "Driver LCD %d subscription fine", lcd_type ));
                lcd_clock_appliState = APP_ST_IDLE;
                // Print / and : characters
                lcd_write_data ( 2, ":" );
                lcd_write_data ( 5, ":" );
                lcd_write_data ( 3 | LCD_2ND_LINE, "/" );
                // First start the cyclic timer that will trigger the LCD's display
                tmr_lcd_clock = adl_tmrSubscribe(TRUE, lcd_clock_timeout_period, ADL_TMR_TYPE_100MS, Tmr_CLOCK_Handler);
            }
        }
        else
            TRACE (( LCD_TRACE_LEVEL, "Driver wrongly set" ));
    }
    else
        TRACE (( LCD_TRACE_LEVEL, "Driver need to be set" ));   
}


/* Unload Driver function */
void lcdclock_UnloadDriver ( void )
{
    u8 i;
    adl_tmrUnSubscribe(tmr_lcd_clock, Tmr_CLOCK_Handler, ADL_TMR_TYPE_100MS);
    drv_Unsubscribe(lcd_clock_DrvTable[lcd_type].drvID);
    TRACE (( LCD_TRACE_LEVEL, "Driver LCD %d unsubscription fine", lcd_type ));
    // reset Time variable in case we shall restart this sample
    for ( i = 0 ; i < TIME_LAST ; i++ )
	{
		Time[i][0]=0; 
	}
}


/* Sample Start function */
bool lcdclock_Start ( u8 Port )
{
    // Subscribe to SIM service
    adl_simSubscribe ( SIM_CLOCK_handler, lcdclk_PinCode );
    
    // Subscribe to the 'at+lcdset' command
    adl_atCmdSubscribe ( LCDCLK_STR_CMD_SET, Cmd_LCDSET_Handler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x0011 );
    
    // Subscribe to the SMS Service
    sms_lcd_clock_Handle_txt = adl_smsSubscribe(SMS_CLOCK_Handler, SMS_CLOCK_ctrl_Handler, ADL_SMS_MODE_TEXT);
    
    // Check for LCD type
    if ( ( adl_flhExist ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_TYPE ) > 0 )
      && ( adl_flhExist ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_YEAR ) > 0 ) )
    {
        TRACE (( LCD_TRACE_LEVEL, "Good Type flash settings " ));                
        lcd_type_known = TRUE;
        adl_flhRead ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_TYPE, 1, &lcd_type );
        adl_flhRead ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_YEAR, 1, &flash_Year );
    }
    
    // Load driver
    lcdclock_LoadDriver();
    
    return TRUE;
}

/* Sample Stop function */
void lcdclock_Stop ( void )
{
    // Unsubsribe from SIM service
    adl_simUnsubscribe ( SIM_CLOCK_handler );
    
    // Unsubscribe from the 'at+lcdset' command
    adl_atCmdUnSubscribe ( LCDCLK_STR_CMD_SET, Cmd_LCDSET_Handler );
    
    // Insubscribe from the SMS Service
    adl_smsUnsubscribe ( sms_lcd_clock_Handle_txt );
    
    // Unload driver
    lcdclock_UnloadDriver();
}


/***************************************************************************/
/*  Function   : lcdclk_init                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Application entry point                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code to use on SIM service subs.   */
/*--------------------+---+---+---+----------------------------------------*/
/*  ApplicationData   | X | X |   | Application data struct to fill        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void lcdclk_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    LCD_TRACE_LEVEL = ApplicationData->AppTrcID;
    
    TRACE (( LCD_TRACE_LEVEL, "LCD Clock sample init" ));
    TRACE (( LCD_TRACE_LEVEL, __DATE__ ));
    TRACE (( LCD_TRACE_LEVEL, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = lcdclk_NameBuffer;
    ApplicationData->AppCmd = LCDCLK_STR_CMD_START;
    ApplicationData->ObjRange = LCD_CLOCK_OBJECT_FLASH_MAX;
    ApplicationData->AppStart = lcdclock_Start;
    ApplicationData->AppStop =  lcdclock_Stop;
    
    // LCD clock driver initialization 
    lcd_clock_driver_init();
    
    // Save PIN code
    lcdclk_PinCode = PinCode;
}




/***************************************************************************/
/*  Function   : SMS_CLOCK_ctrl_Handler                                    */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock SMS Service Event Handler                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from SMS Service                */
/*--------------------+---+---+---+----------------------------------------*/
/*  Nb                |   |   |   |  SMS location                          */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void SMS_CLOCK_ctrl_Handler(u8 Event, u16 Nb)
{
    // Retry on error 512
    TRACE (( LCD_TRACE_LEVEL, "SMS handler : %d %d", Event, Nb ));
    
    // Check for Error 512
    if ( ( Event == ADL_SMS_EVENT_SENDING_ERROR ) & ( Nb == 512 ) )
    {
        // Retry
        TRACE (( LCD_TRACE_LEVEL, "Retry to send the SMS" ));
        adl_smsSend  ( sms_lcd_clock_Handle_txt, Phone, "SMS sent to retrieve time\x1a", ADL_SMS_MODE_TEXT );
        lcd_clock_appliState = APP_ST_SEND_SMS;
    }
}




/***************************************************************************/
/*  Function   : SMS_TELE_Handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock SMS Service Data Handler                        */
/*                                                                         */
/*  Return     : breturn to or not to forward the SMS                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsTel            |   |   |   |  SMS Data                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsTimeOrLength   |   |   |   |  SMS Data                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsText           |   |   |   |  SMS Data                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool SMS_CLOCK_Handler(ascii *SmsTel, ascii *SmsTimeOrLength, ascii *SmsText)
{
    bool breturn = TRUE;
    
    if (lcd_clock_appliState == APP_ST_SEND_SMS)
    {
        u16 len;
        ascii lBuff[30], StrCmd[35];
        ascii *sBuff;
    
        TRACE (( LCD_TRACE_LEVEL, "CLOCK SMS" ));
        TRACE (( LCD_TRACE_LEVEL, SmsTimeOrLength ));

        len = wm_strlen(SmsTimeOrLength)-3;
        sBuff = (ascii *)adl_memGet((u16)(len+1));
        wm_strncpy( sBuff, SmsTimeOrLength, len);
        sBuff[len] = 0;
        
        wm_strcpy ( lBuff, "\"" );
        wm_strcat ( lBuff, sBuff );
        wm_strcat ( lBuff, "\"" );
        
        // Set New Clock time
        wm_strcpy ( StrCmd, "at+cclk=" );
        wm_strcat ( StrCmd, lBuff );
        
        adl_atCmdCreate(StrCmd, 
                        FALSE,
                        Res_CLOCK_Handler,
                        "*",
                        NULL);

        lcd_clock_appliState = APP_ST_SET_CCLK;

        // Store the year in flash
        sBuff [ 2 ] = 0;
        flash_Year = wm_atoi ( sBuff );
        TRACE (( LCD_TRACE_LEVEL, "Year stored in flash : %d", flash_Year ));
        adl_flhWrite ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_YEAR, 1, &flash_Year );

        adl_memRelease(sBuff);
        
        breturn = FALSE;
    }
    return breturn;
}

/***************************************************************************/
/*  Function   : SIM_CLOCK_handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock SIM Service Events Handler                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from SIM Service                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void SIM_CLOCK_handler(u8 Event)
{
    if ( Event == ADL_SIM_EVENT_FULL_INIT )
    {
        if ( adl_flhExist ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_YEAR ) )
        {
            adl_flhRead ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_YEAR, 1, &flash_Year );

            // Testing flash settings
            if ( flash_Year > 99 )
            {
                TRACE (( LCD_TRACE_LEVEL, "Bad Clock flash settings " ));
                // Get SIM card phone number
                adl_atCmdCreate("at+cnum", FALSE, Res_CLOCK_Handler, "*", NULL);
            }
            else
            {
                TRACE (( LCD_TRACE_LEVEL, "Good Clock flash settings " ));                
                // Get current date/time
                lcd_clock_appliState = APP_ST_GET_FIRST_TIME;
                adl_atCmdCreate("at+cclk?", FALSE, Res_CLOCK_Handler, "*", NULL);
            }     
        }
        else
        {
            TRACE (( LCD_TRACE_LEVEL, "No Clock flash settings " ));
            // Get SIM card phone number
            adl_atCmdCreate("at+cnum", FALSE, Res_CLOCK_Handler, "*", NULL);
        }
    }
}


/***************************************************************************/
/*  Function   : Cmd_LCDSET_Handler                                        */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock Command Handler                                 */
/*               From 'at+lcdset' command, to select the bus to drive      */
/*               the LCD.                                                  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Cmd_LCDSET_Handler(adl_atCmdPreParser_t *paras)
{
    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST:
        {
            ascii Buff[50];
            wm_sprintf ( Buff, "\r\n%s: (0-2)\r\n", LCDCLK_STR_CMD_SET + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Buff );
        }
        break;

        case ADL_CMD_TYPE_READ:
        {
            ascii Buff[50];
            if ( lcd_type_known )
            {
                adl_flhRead ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_TYPE, 1, &lcd_type );
                wm_sprintf(Buff, "\r\n%s: %d\r\n", LCDCLK_STR_CMD_SET + 2, lcd_type );
            }
            else
            {
                wm_sprintf(Buff, "\r\n%s: NOT SET\r\n", LCDCLK_STR_CMD_SET + 2 );
            }
            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Buff );
        }
        break;

        case ADL_CMD_TYPE_PARA:
        {
            ascii * param0 = ADL_GET_PARAM(paras, 0);
            s32 iparam0 = (u8)wm_atoi(param0);
            bool Changed = ( !lcd_type_known ) || ( iparam0 != lcd_type );
            
            switch(iparam0)
            {
                case 0:
                    lcd_type = 0;
                    TRACE (( LCD_TRACE_LEVEL, "Driver LCD SPI selected" ));
                break;

                case 1:
                    lcd_type = 1;
                    TRACE (( LCD_TRACE_LEVEL, "Driver LCD IIC selected" ));
                break;

                case 2:
                    lcd_type = 2;
                    TRACE (( LCD_TRACE_LEVEL, "Driver LCD PARA selected" ));
                break;
            }
            // Save LCD type in flash
            adl_flhWrite ( lcdclk_NameBuffer, LCD_CLOCK_OBJECT_FLASH_TYPE, 1, &lcd_type );
            lcd_type_known = TRUE;
            
            // Check for load / unload
            if ( Changed )
            {
                // Unload driver
                lcdclock_UnloadDriver();
                
                // Get Year !!!
                SIM_CLOCK_handler ( ADL_SIM_EVENT_FULL_INIT );
            }
        }
        break;
    }
    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
}



/***************************************************************************/
/*  Function   : Tmr_CLOCK_Handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock Timer Handler                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  timer_id          |   |   |   |  timer id                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Tmr_CLOCK_Handler(u8 timer_id)
{
    TRACE (( LCD_TRACE_LEVEL, "Cyclic timer expired, getting time ..." ));
    adl_atCmdCreate("at+cclk?",
                    FALSE,
                    Res_CLOCK_Handler,
                    "*",
                    NULL);
}
                                    
/***************************************************************************/
/*  Function   : Res_CLOCK_Handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock Response Handler                                */
/*                                                                         */
/*  Return     : FALSE, don't forward the subscribed responses             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding responses parameter           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool Res_CLOCK_Handler(adl_atResponse_t *paras)
{
    ascii *rsp;
    ascii lBuff[20];
    u8 i, Shift;
    static bool first_CNUM_entry = TRUE;

    rsp = (ascii *)adl_memGet(paras->StrLength);
    wm_strRemoveCRLF(rsp, paras->StrData, paras->StrLength);
    // Get first CNUM entry, should be correctly set ...
    if(!wm_strncmp(rsp, "+CNUM: ", 7) && first_CNUM_entry)
    {
        TRACE (( LCD_TRACE_LEVEL, "get SIM phone number  ..." ));
        wm_strGetParameterString ( Phone, rsp, 2 );        
        lcd_clock_appliState = APP_ST_CNUM;
        first_CNUM_entry = FALSE;
    }
    else if(!wm_strncmp(rsp, "+CCLK: ", 7))
    {
        // Get Time and Date parameter
        wm_strGetParameterString(lBuff, paras->StrData, 1 );
        TRACE (( LCD_TRACE_LEVEL, lBuff ));

        if (lcd_clock_appliState == APP_ST_GET_FIRST_TIME)
        {
            lBuff [ 2 ] = 0;

            // Compare to flash stored year
            if ( wm_atoi ( lBuff ) != flash_Year )
            {
                // Year different from stored one
                adl_atCmdCreate("at+cnum", 
                                FALSE,
                                Res_CLOCK_Handler,
                                "*",
                                NULL);
            }
            else
            {
                TRACE (( LCD_TRACE_LEVEL, "Ready for action ... " ));
                // Load Driver
                lcdclock_LoadDriver();
                lcd_clock_appliState = APP_ST_IDLE;
            }
        }
        else
        {
            // Change Variables if necessary
            for ( i = 0 ; i < TIME_LAST ; i++ )
            {
                if ( wm_strncmp ( Time[ i ], lBuff + ( i * 3 ), 2 ) )
                {
                    // Change on this Time String
                    TRACE (( LCD_TRACE_LEVEL, "Change on time string %d", i ));

                    // To only change what is necessary
                    Shift = Time[ i ][ 0 ] == lBuff[ i * 3 ] ? 1 : 0;
                    
                    // String copy
                    wm_strncpy ( Time[ i ], lBuff + ( i * 3 ), 2 );
                        
                    // Print on LCD
                    if ( i > TIME_DAY )
                    {
                        // First Line : Hour Minute Second
                        lcd_write_data ( ( u8 ) ( ( ( i - TIME_HOUR ) * 3 ) + Shift ), Time[ i ] + Shift );
                    }
                    else if ( i > TIME_YEAR )
                    {                            
                        // Second line : Month Day 
                        lcd_write_data ( ( u8 ) ( ( ( i * 3 ) - 2 + Shift ) | LCD_2ND_LINE ), Time[ i ] + Shift );
                    }
                }
            }
        }
    }
    else if(!wm_strcmp(rsp, "OK"))
    {
        if (lcd_clock_appliState == APP_ST_CNUM)
        {
            TRACE (( LCD_TRACE_LEVEL, "send SMS to SIM phone number  ..." ));
            TRACE (( LCD_TRACE_LEVEL, Phone ));
            // Send SMS to SIM phone number
            adl_smsSend( sms_lcd_clock_Handle_txt, Phone, "SMS sent to retrieve time\x1a", ADL_SMS_MODE_TEXT);
            lcd_clock_appliState = APP_ST_SEND_SMS;
        }
        else if (lcd_clock_appliState == APP_ST_SET_CCLK)
        {
            TRACE (( LCD_TRACE_LEVEL, "Ready for action ... " ));
            // Load Driver
            lcdclock_LoadDriver();
            lcd_clock_appliState = APP_ST_IDLE;
        }
    }
    adl_memRelease(rsp);
    return FALSE;
}


/***************************************************************************/
/*  Function   : lcd_write_data                                            */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock function, that writes the clock data on         */
/*               the LCD through the specified bus.                        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Position          |   |   |   |  position where to write on the LCD    */
/*--------------------+---+---+---+----------------------------------------*/
/*  String            |   |   |   |  data to be written on the LCD         */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void lcd_write_data( u8 Position, ascii *String )
{    
    /* Check if it is something to write */
    if ( String )
    {
        TRACE (( LCD_TRACE_LEVEL, "New String for stack (pos : %d)", Position ));
        TRACE (( LCD_TRACE_LEVEL, String ));
                
        /* switch on driver type */
        switch ( lcd_clock_DrvTable [ lcd_type ].drvID )
        {
            case DRV_LCD_PARA :
            {
				drv_Write_t *WriteBigBuff = ( drv_Write_t * ) adl_memGet ( ( u16 ) ( sizeof ( drv_Write_t ) + wm_strlen ( String ) ) );
    
                // Fill Write Buffer
                WriteBigBuff->Write_LCD_ON_PARA.Address = Position;
                WriteBigBuff->Write_LCD_ON_PARA.DataLen = wm_strlen ( String );
                wm_strncpy ( ( ascii * ) WriteBigBuff->Write_LCD_ON_PARA.Data, String, WriteBigBuff->Write_LCD_ON_PARA.DataLen );
                
                // Now do the writing
                drv_Write ( DRV_LCD_PARA, WriteBigBuff );
                adl_memRelease(WriteBigBuff);
            }
            break;
            
            case DRV_LCD_SPI_KS0719 :
            {
				drv_Write_t *WriteBigBuff = ( drv_Write_t * ) adl_memGet ( ( u16 ) ( sizeof ( drv_Write_t ) + wm_strlen ( String ) ) );
    
                // Fill Write Buffer
                WriteBigBuff->Write_LCD_SPI_KS0719.XPos = ( ( Position & 0x0F ) + 1 ) * FONT_CHR_AND_SP_W;
                WriteBigBuff->Write_LCD_SPI_KS0719.YPos = ( Position & LCD_2ND_LINE ) ? 3 : 1;
                WriteBigBuff->Write_LCD_SPI_KS0719.Options = LCD_SPI_TEXT;
                WriteBigBuff->Write_LCD_SPI_KS0719.DataLen = wm_strlen ( String );
                wm_strncpy ( ( ascii * ) WriteBigBuff->Write_LCD_SPI_KS0719.Data, String, WriteBigBuff->Write_LCD_SPI_KS0719.DataLen );
                
                // Now do the writing
                drv_Write ( DRV_LCD_SPI_KS0719, WriteBigBuff );
                adl_memRelease(WriteBigBuff);
            }
            break;
            
            case DRV_LCD_ON_PCF_8574 :
            {
                drv_Write_t *WriteBigBuff = ( drv_Write_t * ) adl_memGet ( ( u16 ) ( sizeof ( drv_Write_t ) + wm_strlen ( String ) ) );
    
                // Fill Write Buffer
                WriteBigBuff->Write_LCD_ON_PCF_8574.Address = Position;
                WriteBigBuff->Write_LCD_ON_PCF_8574.DataLen = wm_strlen ( String );
                wm_strncpy ( ( ascii * ) WriteBigBuff->Write_LCD_ON_PCF_8574.Data, String, WriteBigBuff->Write_LCD_ON_PCF_8574.DataLen );
                
                // Now do the writing
                drv_Write ( DRV_LCD_ON_PCF_8574, WriteBigBuff );
                adl_memRelease(WriteBigBuff);
            }
            break;
        }
    }
}

/***************************************************************************/
/*  Function   : lcd_clock_driver_init                                     */
/*-------------------------------------------------------------------------*/
/*  Objet      : LCD clock driver initialization                           */
/*                                                                         */
/***************************************************************************/
void lcd_clock_driver_init()
{
    drv_Settings_LCD_ON_PCF_8574_t *LCD_ON_PCF_8574_Settings = (drv_Settings_LCD_ON_PCF_8574_t *)adl_memGet((u16)(sizeof(drv_Settings_LCD_ON_PCF_8574_t)));
    drv_Settings_LCD_SPI_KS0719_t *LCD_SPI_KS0719_Settings = (drv_Settings_LCD_SPI_KS0719_t *)adl_memGet((u16)(sizeof(drv_Settings_LCD_SPI_KS0719_t)));
    drv_Settings_LCD_ON_PARA_t *LCD_PARA_Settings = (drv_Settings_LCD_ON_PARA_t *)adl_memGet((u16)(sizeof(drv_Settings_LCD_ON_PARA_t)));
    lcd_clock_DrvTable = (lcd_drv_t *)adl_memGet((u16)(3*sizeof(lcd_drv_t)));
    
    lcd_clock_ProductType = adl_ioGetProductType();
    
    // Setup Gpios according to product type
    switch ( lcd_clock_ProductType )
    {
        case ADL_IO_PRODUCT_TYPE_Q24X3 :
            GPIO_2 = ADL_IO_Q24X3_GPIO_0;
            GPIO_3 = ADL_IO_Q24X3_GPIO_4;
            GPIO_4 = ADL_IO_Q24X3_GPIO_4;
        break;
        
        case ADL_IO_PRODUCT_TYPE_Q24X0 :
        case ADL_IO_PRODUCT_TYPE_Q24X6 :
            GPIO_2 = ADL_IO_Q24X6_GPIO_0;
            GPIO_3 = ADL_IO_Q24X6_GPIO_4;
            GPIO_4 = ADL_IO_Q24X6_GPIO_4;
        break;

        case ADL_IO_PRODUCT_TYPE_Q25X1 :
            GPIO_2 = ADL_IO_Q25X1_GPIO_1;
            GPIO_3 = ADL_IO_Q25X1_GPIO_3;
            GPIO_4 = ADL_IO_Q25X1_GPIO_4;
        break;

        case ADL_IO_PRODUCT_TYPE_Q31X6 :
            GPIO_2 = ADL_IO_Q31X6_GPIO_3;
            GPIO_3 = ADL_IO_Q31X6_GPIO_4;
            GPIO_4 = ADL_IO_Q31X6_GPIO_4;
        break;
        
        case ADL_IO_PRODUCT_TYPE_P32X3 :
            GPIO_2 = ADL_IO_P32X3_GPIO_2;
            GPIO_3 = ADL_IO_P32X3_GPIO_3;
            GPIO_4 = ADL_IO_P32X3_GPIO_4;
        break;
        
        case ADL_IO_PRODUCT_TYPE_P32X6 :
            GPIO_2 = ADL_IO_P32X6_GPIO_2;
            GPIO_3 = ADL_IO_P32X6_GPIO_3;
            GPIO_4 = ADL_IO_P32X6_GPIO_4;
        break;
        
        case ADL_IO_PRODUCT_TYPE_P5186 :
            GPIO_2 = ADL_IO_P51X6_GPIO_11;
            GPIO_3 = ADL_IO_P51X6_GPIO_10;
            GPIO_4 = ADL_IO_P51X6_GPIO_4;
        break;
    }

    // KS0719 SPI LCD driver Settings
    LCD_SPI_KS0719_Settings->RS_Gpio = GPIO_4;
    LCD_SPI_KS0719_Settings->CS_Used = ADL_BUS_SPI_ADDR_CS_SPI_EN;
    lcd_clock_DrvTable[0].drvID = DRV_LCD_SPI_KS0719;
    lcd_clock_DrvTable[0].drvSettings = (drv_Settings_t *)LCD_SPI_KS0719_Settings;

    // LCD on PCF8574 driver Settings
    LCD_ON_PCF_8574_Settings->XpdrSettings.I2C_SDA = GPIO_2;
    LCD_ON_PCF_8574_Settings->XpdrSettings.I2C_SCL = GPIO_3;
    LCD_ON_PCF_8574_Settings->XpdrSettings.SlvAddr = 0x20;
    LCD_ON_PCF_8574_Settings->LCDSettings = LCD_OPT_2LINES;
    lcd_clock_DrvTable[1].drvID = DRV_LCD_ON_PCF_8574;
    lcd_clock_DrvTable[1].drvSettings = (drv_Settings_t *)LCD_ON_PCF_8574_Settings;

    // Parallel LCD driver Settings
    LCD_PARA_Settings->ParaSettings.CS_Used = ADL_BUS_PARA_LCDEN_AS_CS;
    LCD_PARA_Settings->LCDSettings = LCD_OPT_2LINES|LCD_OPT_CURSOR|LCD_OPT_BLINK;
    lcd_clock_DrvTable[2].drvID = DRV_LCD_PARA;
    lcd_clock_DrvTable[2].drvSettings = (drv_Settings_t *)LCD_PARA_Settings;
}
