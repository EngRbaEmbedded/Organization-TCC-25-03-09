/********************************************************************************************/
/*  telemetry.c   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/*  File       : telemetry.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL Telemetry Sample                                      */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Telemetry\src\telemetry.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  21.04.05 | DPO    | 1.9            | *   Resolution for 26550: [OAT] Tel
 *           |        |                | emetry sample: setting the 0 value 
 *           |        |                | for GPI is not allowed             
 * ----------+--------+----------------+-------------------------------------
 *  07.04.04 | DPO    | 1.8            | * Add Q2501 product GPIO 2         
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.7            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.6            | * Add Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.5            | * Update for Q2400 product         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.4            | * Use Multi-App process * New Flash
 *           |        |                |  API                               
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  13.08.03 | dpo    | 1.2            | * Sample behavior update * Update f
 *           |        |                | or P5186 product                   
 * ----------+--------+----------------+-------------------------------------
 *  11.04.03 | dpo    | 1.1            | * Update IO allocation and report p
 *           |        |                | rocessing                          
 * ----------+--------+----------------+-------------------------------------
 *  19.12.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "multi_app.h"
#include "telemetry.h"

/* Types */
typedef struct
{
    u32 IoLabel;
    u8  IoNum;
} telemetry_IoName_t;

/* consts */
static const ascii * tele_NameBuffer = "Wavecom Telemetry";

static const ascii * _TELE_STR_TL_CMD = "at+TEL";
static const ascii * _TELE_STR_IOSET_CMD = "at+IOSET";
static const ascii * TELE_STR_TELESTART_CMD = "at+TELESTART";
#define TELE_STR_TL_CMD         ( ascii * ) _TELE_STR_TL_CMD
#define TELE_STR_IOSET_CMD      ( ascii * ) _TELE_STR_IOSET_CMD

// Maximum GPIO mask
#define MAX_GPIO_MASK   ( ( 1 << ADL_IO_MAX_NB ) - 1 )

/* variables */
static const telemetry_IoName_t telemetry_gpio_AT2API[ ADL_IO_PRODUCT_TYPE_NB ][ ADL_IO_MAX_NB ] =
{
    {
        // Wismo Quik Q24X3 Product
        { ADL_IO_Q24X3_GPI,    0 },
        { ADL_IO_Q24X3_GPO_1,  1 },
        { ADL_IO_Q24X3_GPO_2,  2 },
        { ADL_IO_Q24X3_GPIO_0, 0 },
        { ADL_IO_Q24X3_GPIO_4, 4 },
        { ADL_IO_Q24X3_GPIO_5, 5 },
        { 0,                   0 },
        { 0,                   0 },
        { 0,                   0 },
        { 0,                   0 }
    },
    {
        // Wismo Quik Q24X6 Product
        { ADL_IO_Q24X6_GPI,    0 },
        { ADL_IO_Q24X6_GPO_0,  0 },
        { ADL_IO_Q24X6_GPO_1,  1 },
        { ADL_IO_Q24X6_GPO_2,  2 },
        { ADL_IO_Q24X6_GPO_3,  3 },
        { ADL_IO_Q24X6_GPIO_0, 0 },
        { ADL_IO_Q24X6_GPIO_4, 4 },
        { ADL_IO_Q24X6_GPIO_5, 5 },
        { 0,                   0 },
        { 0,                   0 }
    },
    {
        // Wismo Pac P32X3 Product
        { ADL_IO_P32X3_GPI,    0 },
        { ADL_IO_P32X3_GPIO_0, 0 },
        { ADL_IO_P32X3_GPIO_2, 2 },
        { ADL_IO_P32X3_GPIO_3, 3 },
        { ADL_IO_P32X3_GPIO_4, 4 },
        { ADL_IO_P32X3_GPIO_5, 5 },
        { 0,                   0 },
        { 0,                   0 },
        { 0,                   0 },
        { 0,                   0 }
    },
    {
        // Wismo Pac P32X6 Product
        { ADL_IO_P32X6_GPI,    0 },
        { ADL_IO_P32X6_GPO_0,  0 },
        { ADL_IO_P32X6_GPIO_0, 0 },
        { ADL_IO_P32X6_GPIO_2, 2 },
        { ADL_IO_P32X6_GPIO_3, 3 },
        { ADL_IO_P32X6_GPIO_4, 4 },
        { ADL_IO_P32X6_GPIO_5, 5 },
        { ADL_IO_P32X6_GPIO_8, 8 },
        { 0,                   0 },
        { 0,                   0 }
    },
    {
        // Wismo Quik Q31X6 Product
        { ADL_IO_Q31X6_GPI,    0 },
        { ADL_IO_Q31X6_GPO_1,  1 },
        { ADL_IO_Q31X6_GPO_2,  2 },
        { ADL_IO_Q31X6_GPIO_3, 3 },
        { ADL_IO_Q31X6_GPIO_4, 4 },
        { ADL_IO_Q31X6_GPIO_5, 5 },
        { ADL_IO_Q31X6_GPIO_6, 6 },
        { ADL_IO_Q31X6_GPIO_7, 7 },
        { 0,                   0 },
        { 0,                   0 }
    },
    {
        // Wismo Pac P51X3 Product
        { ADL_IO_P51X6_GPO_0,   0  },
        { ADL_IO_P51X6_GPO_1,   1  },
        { ADL_IO_P51X6_GPIO_0,  0  },
        { ADL_IO_P51X6_GPIO_4,  4  },
        { ADL_IO_P51X6_GPIO_5,  5  },
        { ADL_IO_P51X6_GPIO_8,  8  },
        { ADL_IO_P51X6_GPIO_9,  9  },
        { ADL_IO_P51X6_GPIO_10, 10 },
        { ADL_IO_P51X6_GPIO_11, 11 },
        { ADL_IO_P51X6_GPIO_12, 12 }
    },
    {
        // Wismo Quik Q24X0 Product
        { ADL_IO_Q24X6_GPI,    0 },
        { ADL_IO_Q24X6_GPO_0,  0 },
        { ADL_IO_Q24X6_GPO_1,  1 },
        { ADL_IO_Q24X6_GPO_2,  2 },
        { ADL_IO_Q24X6_GPO_3,  3 },
        { ADL_IO_Q24X6_GPIO_0, 0 },
        { ADL_IO_Q24X6_GPIO_4, 4 },
        { ADL_IO_Q24X6_GPIO_5, 5 },
        { 0,                   0 },
        { 0,                   0 }
    },
    {
        // Wismo Quik Q25X1 Product
        { ADL_IO_Q25X1_GPI,    0 },
        { ADL_IO_Q25X1_GPO_0,  0 },
        { ADL_IO_Q25X1_GPO_1,  1 },
        { ADL_IO_Q25X1_GPO_2,  2 },
        { ADL_IO_Q25X1_GPO_3,  3 },
        { ADL_IO_Q25X1_GPIO_0, 0 },
        { ADL_IO_Q25X1_GPIO_1, 1 },
        { ADL_IO_Q25X1_GPIO_2, 2 },
        { ADL_IO_Q25X1_GPIO_3, 3 },
        { ADL_IO_Q25X1_GPIO_4, 4 },
        { ADL_IO_Q25X1_GPIO_5, 5 }
    }
};

static adl_ioProductTypes_e telemetry_ProductType;

static u8 CurrGpioState[ ADL_IO_MAX_NB ];
static u16 GpioSettings;
static u32 GpioPollingTime = 30; // in 1/10 of a second
static u32 MaskForAPI;
static ascii reportnumber [ 20 ];
static s8 sms_telemetry_Handle_txt;
static s8 telemetry_internal_handle = ERROR;
static bool telemetry_appliState = FALSE;     // Application Main State 
static bool extSendSMS = FALSE;
static u8 TELE_TRACE_LEVEL;
static ascii * tele_PinCode;



/* Read Tel num settings */
void tele_ReadSettings ( void )
{
    /* Update report number */
    if ( !reportnumber [ 0 ] )
    {
        u16 RepNbLen;
        if ( ( RepNbLen = adl_flhExist ( tele_NameBuffer, TELE_OBJECT_FLASH_TEL ) ) != 0 )
        {
            // Read settings from flash
            adl_flhRead ( tele_NameBuffer, TELE_OBJECT_FLASH_TEL, RepNbLen, reportnumber );
        }
        else
        {
            // Corrupted or no tel num
            TRACE (( TELE_TRACE_LEVEL, "No report number..." ));
        }
    }
}



/* Start the application */
bool tele_start ( u8 Port )
{
    // Allocate the IOs
    io_Reset();
    
    // Subscribe to the SMS Service
    sms_telemetry_Handle_txt = adl_smsSubscribe ( SMS_TELE_Handler,
                                                  SMS_TELE_ctrl_Handler,
                                                  ADL_SMS_MODE_TEXT );

    // Subscribe to the SIM Service
    adl_simSubscribe ( SIM_TELE_handler, tele_PinCode );
    
    // Subscribe to the 'at+tel' command
    adl_atCmdSubscribe ( TELE_STR_TL_CMD,
                         Cmd_TEL_Handler,
                         ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x0011 );

    // Subscribe to the 'at+ioset' command
    adl_atCmdSubscribe ( TELE_STR_IOSET_CMD,
                         Cmd_IOSET_Handler,
                         ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x0011 );
    
    return TRUE;
}



/* Stop the application */
void tele_stop ( void )
{
    // Unsubscribe gpios
    adl_ioUnsubscribe( telemetry_internal_handle );
    
    // Unsubscribe from the SIM Service
    adl_simUnsubscribe ( SIM_TELE_handler );
    
    // Unsubscribe from the SMS Service
    adl_smsUnsubscribe ( sms_telemetry_Handle_txt );

    // Unsubscribe from the 'at+tel' command
    adl_atCmdUnSubscribe ( TELE_STR_TL_CMD, Cmd_TEL_Handler );

    // Subscribe to the 'at+ioset' command
    adl_atCmdUnSubscribe ( TELE_STR_IOSET_CMD, Cmd_IOSET_Handler );
}



/* "Retry" timer handler */
void tele_tmrRetryHandler ( u8 Id )
{
    // Resend the report
    extSendSMS = TRUE;
    io_Report();
}



/***************************************************************************/
/*  Function   : tele_init                                                 */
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
void tele_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    TELE_TRACE_LEVEL = ApplicationData->AppTrcID;
    
    TRACE (( TELE_TRACE_LEVEL, "Telemetry sample init" ));
    TRACE (( TELE_TRACE_LEVEL, __DATE__ ));
    TRACE (( TELE_TRACE_LEVEL, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = tele_NameBuffer;
    ApplicationData->AppCmd = TELE_STR_TELESTART_CMD;
    ApplicationData->ObjRange = TELE_OBJECT_FLASH_IOSET;
    ApplicationData->AppStart = tele_start;
    ApplicationData->AppStop = tele_stop;
    
    // Init product type
    telemetry_ProductType = adl_ioGetProductType();
    
    // Save PIN code
    tele_PinCode = PinCode;
}

/***************************************************************************/
/*  Function   : SMS_TELE_ctrl_Handler                                     */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry SMS Service Event Handler                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from SMS Service                */
/*--------------------+---+---+---+----------------------------------------*/
/*  Nb                |   |   |   |  SMS location                          */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void SMS_TELE_ctrl_Handler ( u8 Event, u16 Nb )
{
    // Switch on event
    switch ( Event )
    {
        case ADL_SMS_EVENT_SENDING_OK :
            TRACE (( TELE_TRACE_LEVEL, "Report OK" ));
        break;
        
        case ADL_SMS_EVENT_SENDING_ERROR :
            TRACE (( TELE_TRACE_LEVEL, "Report sending error %d", Nb ));
            adl_atSendResponse ( ADL_AT_UNS, "\r\nFailed...\r\n" );
            
            // Check for 512
            if ( Nb == 512 )
            {
                // Please Wait error... retry in 2 seconds
                TRACE (( TELE_TRACE_LEVEL, "Retry later..." ));
                adl_tmrSubscribe ( FALSE, 20, ADL_TMR_TYPE_100MS, tele_tmrRetryHandler );
            }
        break;
    }
}




/***************************************************************************/
/*  Function   : SMS_TELE_Handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry SMS Service Data Handler                        */
/*                                                                         */
/*  Return     : TRUE for the sms to be forwarded                          */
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
bool SMS_TELE_Handler(ascii *SmsTel, ascii *SmsTimeOrLength, ascii *SmsText)
{
    return TRUE;
}

/***************************************************************************/
/*  Function   : SIM_TELE_handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry SIM Service Events Handler                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from SIM Service                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void SIM_TELE_handler(u8 Event)
{
    if ( Event == ADL_SIM_EVENT_FULL_INIT )
    {
        // Ready to send the SMS
        telemetry_appliState = TRUE;
        
        if ( extSendSMS )
        {
            // An SMS is ready to be sent
            // We can Send SMS on Idle
            io_Report();
        }
    }
    else if ( Event == ADL_SIM_EVENT_REMOVED )
    {
        // Not ready !
        telemetry_appliState = FALSE;
    }
}

/***************************************************************************/
/*  Function   : Cmd_TEL_Handler                                           */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry Command Handler                                 */
/*               From 'at+tel' command, to set the phone number where      */
/*               any report will be sent.                                  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Cmd_TEL_Handler(adl_atCmdPreParser_t *paras)
{
	ascii Buff[50];
	
    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST:
            wm_sprintf ( Buff, "\r\n%s: (20)\r\n", TELE_STR_TL_CMD + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Buff );
        break;

        case ADL_CMD_TYPE_READ:
            /* Update report number */
            tele_ReadSettings();
            
            wm_sprintf ( Buff, "\r\n%s: %s\r\n", TELE_STR_TL_CMD + 2, reportnumber );
            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Buff); 
        break;

        case ADL_CMD_TYPE_PARA:
            wm_strcpy(reportnumber, ADL_GET_PARAM(paras, 0));
            // Parameter Check
            if ( ( !wm_strlen(reportnumber) ) || ( wm_strlen(reportnumber) > 20 )
              || ( ( reportnumber[0] != '+' ) && !wm_isnumstring(reportnumber) )
              || ( ( reportnumber[0] == '+' ) && !wm_isnumstring(&reportnumber[1]) ) )
            {
                // Param error
                adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nWRONG PARAMETER\r\n");
                return;
            }
            else
            {
                // new report number
                TRACE (( TELE_TRACE_LEVEL, "New Report Number" ));
                TRACE (( TELE_TRACE_LEVEL, reportnumber ));
                // store new report number in flash
                adl_flhWrite ( tele_NameBuffer, TELE_OBJECT_FLASH_TEL, 20, reportnumber );
                
                // If Idle, Send SMS
                if ( telemetry_appliState )
                {
                    // Send OK before SMS
                    adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nOK\r\n");
                    io_Report();
                    return;
                }
                else
                {
                    extSendSMS = TRUE;
                }
            }
        break;
    }
    adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nOK\r\n");
}

/***************************************************************************/
/*  Function   : Cmd_IOSET_Handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry Command Handler                                 */
/*               From 'at+ioset' command, to build the new set of gpio     */
/*               to look after.                                            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Cmd_IOSET_Handler(adl_atCmdPreParser_t *paras)
{
    ascii RspStr [ 50 ];
    ascii * param0;
    
    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST:
            wm_sprintf ( RspStr, "\r\n%s: (1-%d)\r\n", TELE_STR_IOSET_CMD + 2, MAX_GPIO_MASK );
            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
        break;

        case ADL_CMD_TYPE_READ:
            wm_sprintf ( RspStr, "\r\n%s: %d\r\n", TELE_STR_IOSET_CMD + 2, GpioSettings );
            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
        break;
        
        case ADL_CMD_TYPE_PARA:
            param0 = ADL_GET_PARAM(paras, 0);
            GpioSettings = wm_atoi ( param0 );
            // Parameter Check
            if ( !wm_isnumstring ( param0 )
              || ( GpioSettings > MAX_GPIO_MASK )
              || ( GpioSettings < 1 ) )
            {
                // Param error
                adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nWRONG PARAMETER\r\n");
                return;
            }
            else
            {
                TRACE (( TELE_TRACE_LEVEL,
                         "New telemetry settings : %.4X",
                         GpioSettings ));
                            
                // Do not use GPO for telemetry
                if ( telemetry_ProductType == ADL_IO_PRODUCT_TYPE_Q24X3 )
                {
                    GpioSettings &= 0x039;
                }
                else if ( ( telemetry_ProductType == ADL_IO_PRODUCT_TYPE_Q24X6 )
                       || ( telemetry_ProductType == ADL_IO_PRODUCT_TYPE_Q24X0 ) )
                {
                    GpioSettings &= 0x0E1;
                }
                else if ( telemetry_ProductType == ADL_IO_PRODUCT_TYPE_Q25X1 )
                {
                    GpioSettings &= 0x7E1;
                }
                else if ( telemetry_ProductType == ADL_IO_PRODUCT_TYPE_P32X3 )
                {
                    GpioSettings &= 0x03F;
                }
                else if ( telemetry_ProductType == ADL_IO_PRODUCT_TYPE_P32X6 )
                {
                    GpioSettings &= 0x0FD;
                }
                else if ( telemetry_ProductType == ADL_IO_PRODUCT_TYPE_P5186 )
                {
                    GpioSettings &= 0x3FC;
                }
                // store GPIO settings in flash
                adl_flhWrite ( tele_NameBuffer, TELE_OBJECT_FLASH_IOSET, 2, &GpioSettings );
                io_Reset();
            }
        break;
    }
    adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nOK\r\n");
}



/***************************************************************************/
/*  Function   : io_Reset                                                  */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry function, sets the new set of gpio to           */
/*               look after.                                               */
/*                                                                         */
/***************************************************************************/
void io_Reset( void )
{
    u8  i;
    
    // Unsubscribe gpios
    adl_ioUnsubscribe( telemetry_internal_handle );
    
    /* Update gpio settings */
    if ( !GpioSettings )
    {
        if ( adl_flhExist ( tele_NameBuffer, TELE_OBJECT_FLASH_IOSET ) == 2 )
        {
            // Read settings from flash
            adl_flhRead ( tele_NameBuffer, TELE_OBJECT_FLASH_IOSET, 2, &GpioSettings );
        }
        else
        {
            // Corrupted or no settings
            TRACE (( TELE_TRACE_LEVEL, "No gpio settings..." ));
            telemetry_internal_handle = ERROR;
            return;
        }
    }
    
    for ( i = 0 ; i < ADL_IO_MAX_NB ; i++ )
    {
        // Reset Value
        CurrGpioState[ i ] = 2;
    }
    
    // Reset IO Mask for API
    MaskForAPI = 0;
    
    for ( i = 0 ; i < ADL_IO_MAX_NB ; i++ )
    {
        if ( ( GpioSettings >> i ) & 1 )
        {
            // Gpio requested for telemetry
            MaskForAPI |= io_Table ( i );
        }
    }
    
    // Subscribe gpios with new mask
    telemetry_internal_handle = adl_ioSubscribe ( MaskForAPI, 0xFFFFFFFF, 0, GpioPollingTime, GPIO_TELE_handler );
}

/***************************************************************************/
/*  Function   : GPIO_TELE_handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry GPIO Handler                                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  gpio_handle       |   |   |   |  in case several subscription          */
/*--------------------+---+---+---+----------------------------------------*/
/*  gpio_result       |   |   |   |  gpio state                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void GPIO_TELE_handler( u8 gpio_handle, u32 gpio_result )
{
    u32     GpioID;
    u8      i = 0, NbGpio = 0;
    bool    intSendSMS = FALSE;
    
    TRACE (( TELE_TRACE_LEVEL, "Gpio Read Value : %.8X", gpio_result ));
            
    // Update Gpio Result Table 
    while ( MaskForAPI >> i )
    {
        GpioID = ( ( u32 ) 1 ) << i;
        
        if ( GpioID & MaskForAPI )
        {
            // Update Table
            if ( CurrGpioState[ NbGpio ] != ( u8 ) ( ( ( gpio_result & GpioID ) >> i ) & 1 ) )
            {
                // State Changed : send SMS
                CurrGpioState[ NbGpio ] = ( u8 ) ( ( ( gpio_result & GpioID ) >> i ) & 1 );
                intSendSMS = TRUE;
            }
            
            // Next State Index
            NbGpio++;
        }
        
        i++;
    }
    
    // Send SMS
    if ( intSendSMS || extSendSMS )
    {
        if ( telemetry_appliState )
        {
            // We can Send SMS on Idle
            extSendSMS = FALSE;
            io_Report();
        }
        else
        {
            // Send SMS later : not in Idle State
            extSendSMS = TRUE;
        }
    }
}

/***************************************************************************/
/*  Function   : io_Report                                                 */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry function, that sends a report on the gpio trace */
/*                                                                         */
/***************************************************************************/
void io_Report( void )
{
    ascii   Buffer[ 200 ];
    ascii   DispBuffer[ 200 ];
    ascii   TmpBuffer[ 10 ];
    u8      i, IoToRead = 0;
    s8      sSmsRes;
    
    /* Update report number */
    tele_ReadSettings();
    if ( !reportnumber [ 0 ] )
    {
        return;
    }
    
    // Build text displayed as an intermediate
    wm_strcpy ( DispBuffer, "\r\nSend report SMS -> IO states :" );
    
    // Build SMS text
    wm_strcpy ( Buffer, "Gpio Report" );

    switch ( telemetry_ProductType )
    {
        case ADL_IO_PRODUCT_TYPE_Q25X1 :
            wm_strcat ( Buffer, "\r\nWismo Q25X1" );
        break;
        
        case ADL_IO_PRODUCT_TYPE_Q24X3 :
            wm_strcat ( Buffer, "\r\nWismo Q24X3" );
        break;
        
        case ADL_IO_PRODUCT_TYPE_Q24X6 :
            wm_strcat ( Buffer, "\r\nWismo Q24X6" );
        break;
        
        case ADL_IO_PRODUCT_TYPE_Q24X0 :
            wm_strcat ( Buffer, "\r\nWismo Q24X0" );
        break;
        
        case ADL_IO_PRODUCT_TYPE_P32X3 :
            wm_strcat ( Buffer, "\r\nWismo P32X3" );
        break;
        
        case ADL_IO_PRODUCT_TYPE_P32X6 :
            wm_strcat ( Buffer, "\r\nWismo P32X6" );
        break;
        
        case ADL_IO_PRODUCT_TYPE_P5186 :
            wm_strcat ( Buffer, "\r\nWismo P5186" );
        break;
    }
    
    // Report for each Gpio
    for ( i = 0 ; i < ADL_IO_MAX_NB ; i++ )
    {
        if ( GpioSettings & ( u16 ) ( 1 << i ) )
        {
            if ( i )
            {
                wm_sprintf ( TmpBuffer,
                             "\r\nIO %d : %d",
                             telemetry_gpio_AT2API [ telemetry_ProductType ][ i ].IoNum,
                             CurrGpioState[ IoToRead ] );
            }
            else
            {
                wm_sprintf ( TmpBuffer,
                             "\r\nI : %d",
                             CurrGpioState[ IoToRead ] );
            }
            IoToRead++;
            
            wm_strcat ( Buffer, TmpBuffer );
            wm_strcat ( DispBuffer, TmpBuffer );
        }
    }
    
    // Send SMS
    sSmsRes = adl_smsSend( sms_telemetry_Handle_txt, reportnumber, Buffer, ADL_SMS_MODE_TEXT);
    TRACE (( TELE_TRACE_LEVEL, "Send SMS : %d", sSmsRes ));
            
    // Display Report for external application
    wm_sprintf ( DispBuffer + wm_strlen ( DispBuffer ), "\r\n" );
    adl_atSendResponse(ADL_AT_UNS, DispBuffer);
}

/***************************************************************************/
/*  Function   : io_Table                                                  */
/*-------------------------------------------------------------------------*/
/*  Objet      : Telemetry function, that sends a report on the gpio state */
/*                                                                         */
/*  Return     : gpio definition                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  AT_Index          |   |   |   |  gpio index (from 0 to ADL_IO_MAX_NB)  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
u32 io_Table( u8 AT_Index )
{
    if ( AT_Index < ADL_IO_MAX_NB )
        return telemetry_gpio_AT2API [ telemetry_ProductType ][ AT_Index ].IoLabel;
    return 0;
}
