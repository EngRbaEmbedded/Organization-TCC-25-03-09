/********************************************************************************************/
/*  drv_para.c   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/*  File       : drv_para.c                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : PARALLEL LCD related drivers definition                   */
/*                                                                         */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\src\drv_para.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.2            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  14.01.03 | dpo    | 1.1            | * Waits some time between LCD opera
 *           |        |                | tions                              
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

/***************/
/* PARA Driver */
/***************/
#define THIS_DRV        DRV_LCD_PARA
#define THIS_DRV_STNGS  Settings_LCD_PARA
#define DDRAM_ADDRESS   0x80

void drv_LCD_PARA_Init( void )
{
    u8 CommandToWrite[3];
    u16 j;
    
    /* Idle : first call */
    TRACE (( drv_TraceLevel, "PARA Driver subscription (CS %.8X)", Settings.ParaSettings.CS_Used ));
        
    /* Open PARA bus */
    DRV_HANDLE = adl_busSubscribe ( ADL_BUS_TYPE_PARALLEL | Settings.ParaSettings.CS_Used,
                                    ADL_BUS_PARA_DATA_DIRECT_ORDER | 0x00D | 0x1C0 );

    /* Check Handles */
    if ( DRV_HANDLE < 0 )
    {
        /* Error on bus open */
        DRV_STATE_EXT = DRV_ST_NOT_LOADED;
        DRV_HANDLE = ERROR;
    }
    
    // First Init 8-bits mode
    CommandToWrite[0] = 0x30;
    adl_busWrite ( DRV_HANDLE, 0x00, 1, CommandToWrite );
    // Set LCD Settings
    // 1 or 2 lines
    CommandToWrite[0] = 0x30 | ( Settings.LCDSettings & LCD_OPT_2LINES );
    adl_busWrite ( DRV_HANDLE, 0x00, 1, CommandToWrite );
    // Cursor and Blink On / Off
    CommandToWrite[0] = 0x0C | ( Settings.LCDSettings & ( LCD_OPT_CURSOR | LCD_OPT_BLINK ) );
    adl_busWrite ( DRV_HANDLE, 0x00, 1, CommandToWrite );
    // Clear Display and return home
    CommandToWrite[0] = 0x01;
    adl_busWrite ( DRV_HANDLE, 0x00, 1, CommandToWrite );
    
    // Wait a little time
    for ( j = 0 ; j < 1000 ; j++ );
}


void drv_LCD_PARA_Write( drv_Write_t *pWrite )
{
    drv_Write_LCD_ON_PARA_t *WriteBuffer = &( pWrite->Write_LCD_ON_PARA );
    u8 Address = WriteBuffer->Address | DDRAM_ADDRESS;
    u16 DataLength = WriteBuffer->DataLen;
    u16 j;
    adl_busAccess_t BusAccess = { 0, 0, 0, 0 };
    
    TRACE (( drv_TraceLevel, "Write on PARA" ));

    // Write Address on PARALLEL bus
    adl_busWrite ( DRV_HANDLE, &BusAccess, 1, &Address );
    
    // Wait a little time
    for ( j = 0 ; j < 1000 ; j++ );
    
    // Write Data on Parallel bus
    BusAccess.Address = ADL_BUS_PARA_ADDRESS_A2_SET;
    while ( DataLength-- )
    {
        // Write Data bytes one by one, to let time for LCD processing
        adl_busWrite ( DRV_HANDLE, &BusAccess, 1, (void *) ( WriteBuffer->Data + WriteBuffer->DataLen - DataLength - 1 ) );
    }
}

void drv_LCD_PARA_Close( void )
{
    TRACE (( drv_TraceLevel, "PARA Driver unsubscription" ));
        
    /* Close PARA bus */
    adl_busUnsubscribe ( DRV_HANDLE );

    DRV_HANDLE = ERROR;
}

#undef DDRAM_ADDRESS
#undef THIS_DRV_STNGS
#undef THIS_DRV
