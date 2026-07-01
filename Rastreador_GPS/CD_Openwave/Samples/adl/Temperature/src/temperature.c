/********************************************************************************************/
/*  temperature.c   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/*  File       : temperature.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL Temperature Sensor Sample                             */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Temperature\src\temperature.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.5            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.4            | * Use Multi-App process            
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  12.08.03 | dpo    | 1.2            | * Sample improvement               
 * ----------+--------+----------------+-------------------------------------
 *  28.02.03 | dpo    | 1.1            | * Update buffer size               
 * ----------+--------+----------------+-------------------------------------
 *  10.01.03 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "drv_global.h"
#include "multi_app.h"
#include "temperature.h"

/* consts */
// Application name
static const ascii * temp_NameBuffer = "Wavecom Temperature sensor";

static const ascii * TEMP_STR_TEMP_CMD = "at+TEMPSTART";

/* variables */
static drv_Settings_SNSR_SPI_MAX6662_t temp_drvSettings;
static u8 TEMP_TRACE_LEVEL;




/***************************************************************************/
/*  Function   : temp_start                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Temperature Sensor start function                         */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static bool temp_start ( u8 Port )
{
    // Subscribe to at+temp command
    adl_atCmdSubscribe ( "at+temp", Cmd_TEMP_Handler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    
    // Init temperature sensor driver
    temperature_driver_init();
    
    return TRUE;
}

/***************************************************************************/
/*  Function   : temp_stop                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Temperature Sensor stop function                          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void temp_stop ( void )
{
    // UnSubscribe to the 'at+temp' command
    adl_atCmdUnSubscribe ( "at+temp", Cmd_TEMP_Handler );
    
    // Close temperature sensor driver
    drv_Unsubscribe ( DRV_SNSR_SPI_MAX66662 );
}



/***************************************************************************/
/*  Function   : temp_init                                                 */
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
void temp_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    TEMP_TRACE_LEVEL = ApplicationData->AppTrcID;
    
    TRACE (( TEMP_TRACE_LEVEL, "DTMF Keyboard sample init" ));
    TRACE (( TEMP_TRACE_LEVEL, __DATE__ ));
    TRACE (( TEMP_TRACE_LEVEL, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = temp_NameBuffer;
    ApplicationData->AppCmd = TEMP_STR_TEMP_CMD;
    ApplicationData->AppStart = temp_start;
    ApplicationData->AppStop = temp_stop;
}



/***************************************************************************/
/*  Function   : Cmd_TEMP_Handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Temperature Command Handler                               */
/*               From 'at+temp' command, to get the temperature.           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Cmd_TEMP_Handler(adl_atCmdPreParser_t *paras)
{
    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST:
            // nothing to do
        break;

        case ADL_CMD_TYPE_READ:
        {		
            ascii result[100];
            	
            drv_Read_t *ReadBigBuff = (drv_Read_t *)adl_memGet((u16)(sizeof(drv_Read_t)));
            if( drv_Read( DRV_SNSR_SPI_MAX66662, ReadBigBuff ) )
            {
                wm_sprintf(result, "\r\n+TEMP: the temperature measured is %d,%d degrees\r\n", 
                                   ReadBigBuff->Read_SNSR_SPI_MAX6662.Temp,
                                   ReadBigBuff->Read_SNSR_SPI_MAX6662.Digit );
                adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), result);
            }
			adl_memRelease(ReadBigBuff);
        }
        break;
    }
    adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nOK\r\n");
}



/***************************************************************************/
/*  Function   : temperature_driver_init                                   */
/*-------------------------------------------------------------------------*/
/*  Objet      : Temperature driver initialization                         */
/*                                                                         */
/***************************************************************************/
void temperature_driver_init()
{
    // MAX 6662 Temperature Sensor driver Settings
    // According to product type
    if ( adl_ioGetProductType() == ADL_IO_PRODUCT_TYPE_P5186 )
    {
        // P5186 : Gpio 9 as CS
        temp_drvSettings.CS_Used = ADL_BUS_SPI_ADDR_CS_GPIO | ADL_IO_P51X6_GPIO_9;
    }
    else
    {
        // Other products : SPI_EN as CS
        temp_drvSettings.CS_Used = ADL_BUS_SPI_ADDR_CS_SPI_EN;
    }
    
    // Load driver
    if ( !drv_Subscribe ( DRV_SNSR_SPI_MAX66662, (drv_Settings_t *) &temp_drvSettings) )
    {
        TRACE (( TEMP_TRACE_LEVEL, "Driver MAX 6662 Temperature Sensor subscription error" ));
    }
    else
    {
        TRACE (( TEMP_TRACE_LEVEL, "Driver MAX 6662 Temperature Sensor subscription fine" ));
    }
}
