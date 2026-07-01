/********************************************************************************************/
/*  ext_storage.c   -  Copyright Wavecom S.A. (c) 2004                                      */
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
/*  File       : ext_storage.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL External Storage Sample                               */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\External_Storage\src\ext_storage.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.08.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "drv_global.h"
#include "multi_app.h"
#include "ext_storage.h"

/* consts */
// Application name
static const ascii * es_NameBuffer = "Wavecom External Storage";

// Commands string
static const ascii * ES_STR_EXT_CMD   = "at+EXTSTART";
static const ascii * ES_STR_READ_CMD  = "at+READ";
static const ascii * ES_STR_WRITE_CMD = "at+WRITE";

// MAX address
#define ES_MAX_ADDRESS  128

/* variables */
static drv_Settings_FLASH_SPI_M93CX6_t es_FlashSettings =
{
    0,                  // CS to be set dynamically
    FALSE,              // Byte mode
    FLASH_SPI_M93C46_06 // M93C46 flash type
};
static u8 ES_TRACE_LEVEL;



/***************************************************************************/
/*  Function   : es_READ_CmdHandler                                        */
/*-------------------------------------------------------------------------*/
/*  Objet      : External Storage read command                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void es_READ_CmdHandler ( adl_atCmdPreParser_t *paras )
{
    // Switch on CmdType
    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST :
        {
            // Possible values
            ascii result[100];
            wm_sprintf ( result, "\r\n%s: (0-%d)\r\n", ES_STR_READ_CMD + 2, ES_MAX_ADDRESS );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), result );
        }
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            ascii result[100];
            
            // Fill read buffer
            drv_Read_FLASH_SPI_M93CX6_t ReadBuff;
            ReadBuff.Address = wm_atoi ( ADL_GET_PARAM ( paras, 0 ) ) % ES_MAX_ADDRESS;
            
            // Read from driver
            if ( drv_Read ( DRV_FLASH_SPI_M93CX6, &ReadBuff ) )
            {
                wm_sprintf ( result, "\r\n%s: %d,%d\r\n", ES_STR_READ_CMD + 2, ReadBuff.Address, ReadBuff.Data.Byte );
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), result );
            }
        }
        break;
    }
    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
}



/***************************************************************************/
/*  Function   : es_WRITE_CmdHandler                                       */
/*-------------------------------------------------------------------------*/
/*  Objet      : External Storage write command                            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void es_WRITE_CmdHandler ( adl_atCmdPreParser_t *paras )
{
    // Switch on CmdType
    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST :
        {
            // Possible values
            ascii result[100];
            wm_sprintf ( result, "\r\n%s: (0-%d),(0-255)\r\n", ES_STR_WRITE_CMD + 2, ES_MAX_ADDRESS );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), result );
        }
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            ascii result[100];
            
            // Fill read buffer
            drv_Write_FLASH_SPI_M93CX6_t WriteBuff;
            WriteBuff.Address   = wm_atoi ( ADL_GET_PARAM ( paras, 0 ) ) % ES_MAX_ADDRESS;
            WriteBuff.Data.Byte = ( u8 ) wm_atoi ( ADL_GET_PARAM ( paras, 1 ) );
            
            // Read from driver
            if ( drv_Write ( DRV_FLASH_SPI_M93CX6, &WriteBuff ) )
            {
                // All is OK, nothing to do
            }
        }
        break;
    }
    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
}



/***************************************************************************/
/*  Function   : es_start                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : External Storage start function                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static bool es_start ( u8 Port )
{
    bool bReturn;
    
    // Init driver settings
    if ( adl_ioGetProductType() == ADL_IO_PRODUCT_TYPE_P5186 )
    {
        // P5186 : Gpio 9 as CS
        es_FlashSettings.CS_Used = ADL_BUS_SPI_ADDR_CS_GPIO | ADL_IO_P51X6_GPIO_9;
    }
    else
    {
        // Other products : SPI_EN as CS
        es_FlashSettings.CS_Used = ADL_BUS_SPI_ADDR_CS_SPI_EN;
    }
    
    TRACE (( ES_TRACE_LEVEL, "Start ES sample" ));
    
    // Init external memory driver
    if ( ( bReturn = drv_Subscribe ( DRV_FLASH_SPI_M93CX6, &es_FlashSettings ) ) == TRUE )
    {
        TRACE (( ES_TRACE_LEVEL, "External Memory driver subscribed" ));
        
        // Subscribe to READ/WRITE commands
        adl_atCmdSubscribe ( ES_STR_READ_CMD,  es_READ_CmdHandler,  ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_PARA | 0x11 );
        adl_atCmdSubscribe ( ES_STR_WRITE_CMD, es_WRITE_CmdHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_PARA | 0x22 );
    }
    
    return bReturn;
}

/***************************************************************************/
/*  Function   : es_stop                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : External Storage stop function                            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void es_stop ( void )
{
    TRACE (( ES_TRACE_LEVEL, "Stop ES sample" ));
    
    // Unsubscribe from READ/WRITE commands
    adl_atCmdUnSubscribe ( ES_STR_READ_CMD,  es_READ_CmdHandler  );
    adl_atCmdUnSubscribe ( ES_STR_WRITE_CMD, es_WRITE_CmdHandler );
    
    // Close external storage driver
    drv_Unsubscribe ( DRV_FLASH_SPI_M93CX6 );
}



/***************************************************************************/
/*  Function   : es_init                                                   */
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
void es_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    ES_TRACE_LEVEL = ApplicationData->AppTrcID;
    
    TRACE (( ES_TRACE_LEVEL, "External Storage sample init" ));
    TRACE (( ES_TRACE_LEVEL, __DATE__ ));
    TRACE (( ES_TRACE_LEVEL, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = es_NameBuffer;
    ApplicationData->AppCmd = ES_STR_EXT_CMD;
    ApplicationData->AppStart = es_start;
    ApplicationData->AppStop = es_stop;
}
