/********************************************************************************************/
/*  drv_93cx6.c   -  Copyright Wavecom S.A. (c) 2004                                        */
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
/*  File       : drv_93cx6.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : SPI ST M93CX6 Flash Memory driver                         */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Drivers\src\drv_m93cx6.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.08.04 | DPO    | 1.0            | Initial revision.                  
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

// Driver flags
static bool                     drv_FLASH_SPI_M93CX6_bWord; // Word/Byte mode
static drv_FLASH_SPI_M93CX6_e   drv_FLASH_SPI_M93CX6_Type;  // Flash type

// Constants : address width, according to flash type
static const u8 drv_FLASH_SPI_M93CX6_Address_Width [ FLASH_SPI_M93CX6_LAST ] =
{
    7,  // 46 or 06
    9,  // 56 or 66
    11  // 76 or 86
};


/*********************************/
/* ST M93CX6 Flash Memory Driver */
/*********************************/
#define THIS_DRV        DRV_FLASH_SPI_M93CX6
#define THIS_DRV_STNGS  Settings_FLASH_SPI_M93CX6

void drv_FLASH_SPI_M93CX6_Init( void )
{
    /* Idle : first call */
    TRACE (( drv_TraceLevel, "M93CX6 Driver subscription (CS %.8X)", Settings.CS_Used ));
        
    /* Open SPI bus */
    DRV_HANDLE = adl_busSubscribe ( ADL_BUS_TYPE_SPI | Settings.CS_Used,
                                    ADL_BUS_SPI_SCL_SPEED_812Khz | ADL_BUS_SPI_CLK_MODE_0 |
                                    ADL_BUS_SPI_CS_POL_HIGH | ADL_BUS_SPI_MSB_FIRST );
        
    /* Check Handles */
    if ( DRV_HANDLE < 0 )
    {
        /* Error on bus open */
        DRV_STATE_EXT = DRV_ST_NOT_LOADED;
        DRV_HANDLE = ERROR;
    }
    
    // Save flags for flash type & flash mode
    drv_FLASH_SPI_M93CX6_Type = Settings.Type;
    drv_FLASH_SPI_M93CX6_bWord = Settings.bWord;
}

void drv_FLASH_SPI_M93CX6_Close( void )
{
    TRACE (( drv_TraceLevel, "M93CX6 Driver unsubscription" ));
        
    /* Close SPI bus */
    adl_busUnsubscribe ( DRV_HANDLE );

    DRV_HANDLE = ERROR;
}



adl_busAccess_t * drv_FLASH_SPI_M93CX6_ComputeBusAccess ( u8 Opcode, u32 Address )
{
    // Compute Bus Access structure from provided opcode & address
    static adl_busAccess_t SpiBus_Access = { 0, 0, 0, 0 };
    adl_ioProductTypes_e ProductType = adl_ioGetProductType();
    u8 OpcodeMax, AddressMax;
    
    /* Set Opcode & Address max length according to product type */
    if ( ( ProductType == ADL_IO_PRODUCT_TYPE_Q24X3 )
      || ( ProductType == ADL_IO_PRODUCT_TYPE_P32X3 ) )
    {
        OpcodeMax = 8;
        AddressMax = 16;
    }
    else
    {
        OpcodeMax = 32;
        AddressMax = 32;
    }
    
    // Set opcode & address
    SpiBus_Access.Opcode  = Opcode  << ( OpcodeMax - 3 );
    SpiBus_Access.Address = Address << ( AddressMax - drv_FLASH_SPI_M93CX6_Address_Width [ drv_FLASH_SPI_M93CX6_Type ] );
    
    // Set field lengths
    SpiBus_Access.OpcodeLength = 0x03;
    SpiBus_Access.AddressLength = drv_FLASH_SPI_M93CX6_Address_Width [ drv_FLASH_SPI_M93CX6_Type ];
    
    // Specific process for reading : increase Address length by 1
    if ( Opcode == 0x6 )
    {
        SpiBus_Access.AddressLength++;
    }
    
    TRACE (( drv_TraceLevel, "[M93CX6 Driver] compute access (opcode : %x (length %d); address : %x (length %d))", SpiBus_Access.Opcode, SpiBus_Access.OpcodeLength, SpiBus_Access.Address, SpiBus_Access.AddressLength ));
    
    // Return structure
    return &SpiBus_Access;
}



void drv_FLASH_SPI_M93CX6_Read ( drv_Read_t * pRead )
{
    drv_Read_FLASH_SPI_M93CX6_t *ReadBuffer = &( pRead->Read_FLASH_SPI_M93CX6 );
    adl_busAccess_t * SpiBus_Access = drv_FLASH_SPI_M93CX6_ComputeBusAccess ( 0x6, ReadBuffer->Address );
    
    TRACE (( drv_TraceLevel, "M93CX6 Driver read" ));
        
    /* SPI bus read */
    adl_busRead ( DRV_HANDLE,
                  SpiBus_Access,
                  drv_FLASH_SPI_M93CX6_bWord ? 2 : 1,
                  ( void * ) ( drv_FLASH_SPI_M93CX6_bWord ? ( void * ) &(ReadBuffer->Data.Word) : ( void * ) &(ReadBuffer->Data.Byte) ) );
}



void drv_FLASH_SPI_M93CX6_Write ( drv_Write_t * pWrite )
{
    drv_Write_FLASH_SPI_M93CX6_t *WriteBuffer = &( pWrite->Write_FLASH_SPI_M93CX6 );
    adl_busAccess_t * SpiBus_Access;
    u8 Dummy = 0;
    
    TRACE (( drv_TraceLevel, "M93CX6 Driver write" ));
    
    // Enable flash write
    SpiBus_Access = drv_FLASH_SPI_M93CX6_ComputeBusAccess ( 0x4, 0xFFFF );
    adl_busWrite ( DRV_HANDLE, SpiBus_Access, 1, &Dummy );
    
    /* SPI bus write */
    SpiBus_Access = drv_FLASH_SPI_M93CX6_ComputeBusAccess ( 0x5, WriteBuffer->Address );
    adl_busWrite ( DRV_HANDLE,
                   SpiBus_Access,
                   drv_FLASH_SPI_M93CX6_bWord ? 2 : 1,
                   ( void * ) ( drv_FLASH_SPI_M93CX6_bWord ? ( void * ) &(WriteBuffer->Data.Word) : ( void * ) &(WriteBuffer->Data.Byte) ) );
    
    // Disable flash write
    SpiBus_Access = drv_FLASH_SPI_M93CX6_ComputeBusAccess ( 0x4, 0x0000 );
    adl_busWrite ( DRV_HANDLE, SpiBus_Access, 1, &Dummy );
}

#undef THIS_DRV_STNGS
#undef THIS_DRV

