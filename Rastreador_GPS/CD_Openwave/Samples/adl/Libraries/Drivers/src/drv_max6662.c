/********************************************************************************************/
/*  drv_max6662.c   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/*  File       : drv_max6662.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : SPI Maxim MAX 6662 Temperature Sensor driver              */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Drivers\src\drv_max6662.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  12.08.03 | dpo    | 1.2            | * Driver update for P5186 product  
 * ----------+--------+----------------+-------------------------------------
 *  09.04.03 | dpo    | 1.1            | * Set opcode according to product t
 *           |        |                | ype                                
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


/**************************************/
/* MAX 6662 Temperature Sensor Driver */
/**************************************/
#define THIS_DRV        DRV_SNSR_SPI_MAX66662
#define THIS_DRV_STNGS  Settings_SNSR_SPI_MAX6662

void drv_SNSR_SPI_MAX6662_Init( void )
{
    /* Idle : first call */
    TRACE (( drv_TraceLevel, "MAX6662 Driver subscription (CS %.8X)", Settings.CS_Used ));
        
    /* Open SPI bus */
    DRV_HANDLE = adl_busSubscribe ( ADL_BUS_TYPE_SPI | Settings.CS_Used,
                                    ADL_BUS_SPI_SCL_SPEED_3_25Mhz | ADL_BUS_SPI_CLK_MODE_0 |
                                    ADL_BUS_SPI_CS_POL_LOW | ADL_BUS_SPI_MSB_FIRST );
        
    /* Check Handles */
    if ( DRV_HANDLE < 0 )
    {
        /* Error on bus open */
        DRV_STATE_EXT = DRV_ST_NOT_LOADED;
        DRV_HANDLE = ERROR;
    }
}

void drv_SNSR_SPI_MAX6662_Close( void )
{
    TRACE (( drv_TraceLevel, "MAX6662 Driver unsubscription" ));
        
    /* Close SPI bus */
    adl_busUnsubscribe ( DRV_HANDLE );

    DRV_HANDLE = ERROR;
}

void drv_SNSR_SPI_MAX6662_Read ( drv_Read_t * pRead )
{
    u8  sBuff[ 2 ];
    ascii *TempBuff;
    u16 sTempBuff;
    adl_ioProductTypes_e ProductType = adl_ioGetProductType();
    drv_Read_SNSR_SPI_MAX6662_t *ReadBuffer = &( pRead->Read_SNSR_SPI_MAX6662 );
    adl_busAccess_t *SpiBus_Access = (adl_busAccess_t *)adl_memGet((u16)(sizeof(adl_busAccess_t)));
    
    TRACE (( drv_TraceLevel, "MAX6662 Driver read" ));
        
    /* Fill buffer for reading */
    SpiBus_Access->Address = 0;
    SpiBus_Access->AddressLength  = 0;
    
    /* Set Opcode according to product type */
    if ( ( ProductType == ADL_IO_PRODUCT_TYPE_Q24X3 )
      || ( ProductType == ADL_IO_PRODUCT_TYPE_P32X3 ) )
    {
        SpiBus_Access->Opcode = 0xC1;   // Read Temperature register OpCode
    }
    else
    {
        SpiBus_Access->Opcode = 0xC1000000; // Read Temperature register OpCode
    }
    
    SpiBus_Access->OpcodeLength = 0x08;    // Length
    TempBuff = adl_memGet ( 2 );

    /* SPI bus read */
    adl_busRead ( DRV_HANDLE, SpiBus_Access, 2, TempBuff );

    wm_memcpy ( ( ascii * ) sBuff, ( ascii * )(TempBuff), 2 );
    sTempBuff = ( u16 ) ( sBuff[ 0 ] ) << 8;
    sTempBuff += ( u16 ) ( sBuff[ 1 ] );
    
    // Set Flags
    ReadBuffer->bTOverFlag = sTempBuff & 0x0004 ? TRUE : FALSE;
    ReadBuffer->bTHighFlag = sTempBuff & 0x0002 ? TRUE : FALSE;
    ReadBuffer->bTMaxFlag  = sTempBuff & 0x0001 ? TRUE : FALSE;
    ReadBuffer->Temp       = sTempBuff & 0x1000 ? -1 : 1;

    // Get temperature
    sTempBuff >>= 3;
    ReadBuffer->Temp *= sTempBuff >> 4;
    
    // Get Temperature digit
    ReadBuffer->Digit = ( ( ( u32 ) ( sTempBuff & 0x000F ) ) * 625 ) / 100;
    
    adl_memRelease(TempBuff);
    adl_memRelease(SpiBus_Access);
}

#undef THIS_DRV_STNGS
#undef THIS_DRV

