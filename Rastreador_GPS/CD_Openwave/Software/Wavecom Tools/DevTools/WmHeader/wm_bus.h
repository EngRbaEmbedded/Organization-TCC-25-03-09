/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_bus.h                                                      */
/*--------------------------------------------------------------------------*/
/*  Scope   : bus interface API                                             */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 17.01.02 | DPO        |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
  $LogWavecom: G:\projet\mmi\pvcsarch\archives\OPEN-MMI\APP-ITF\wm_bus.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  06.04.05 | DPO    | 1.12.1.0       | *   Resolution for 28169: New mode 
 *           |        |                | without any CS pin for SPI Bus Basi
 *           |        |                | c API                              
 * ----------+--------+----------------+-------------------------------------
 *  02.06.04 | DPO    | 1.12           | * Add Pad field for internal proces
 *           |        |                | s                                  
 * ----------+--------+----------------+-------------------------------------
 *  25.04.03 | dpo    | 1.10           | * Add constants for P51 and Q31 pro
 *           |        |                | ducts                              
 * ----------+--------+----------------+-------------------------------------
 *  29.01.03 | dpo    | 1.9            | * Constants modification           
 * ----------+--------+----------------+-------------------------------------
 *  27.01.03 | dpo    | 1.8            | * Internal flag added              
 * ----------+--------+----------------+-------------------------------------
 *  07.01.03 | dpo    | 1.7            | * Syntax error                     
 * ----------+--------+----------------+-------------------------------------
 *  06.01.03 | dpo    | 1.6            | * Polarity constants change on para
 *           |        |                | llel bus                           
 * ----------+--------+----------------+-------------------------------------
 *  02.12.02 | dpo    | 1.5            | * Bus access mode update           
 * ----------+--------+----------------+-------------------------------------
 *  18.11.02 | dpo    | 1.4            | * SPI bus data structure update    
 * ----------+--------+----------------+-------------------------------------
 *  13.11.02 | fdn    | 1.3            | * SPI bus modifications            
 * ----------+--------+----------------+-------------------------------------
 *  06.11.02 | dpo    | 1.2            | * New parallel bus interface * SPI 
 *           |        |                | bus interface modifications        
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.1   Feb 21 2002 15:48:58   dpo
 * * More error code definitions
 * 
 *    Rev 1.0   Feb 19 2002 15:51:34   dpo
 * Initial revision.
*/
/****************************************************************************/

#ifndef __BUS_API__
#define __BUS_API__

#include "wm_bases.h"

/****************************************************************************/
/*  Structures assosiated to bus API                                        */
/****************************************************************************/

/* Bus types */
#define WM_BUS_SPI1                     1
#define WM_BUS_SPI3                     3   /* Only for P5186 product */
#define WM_BUS_SOFT_I2C                 5
#define WM_BUS_PARALLEL                 6

/* Bus Open Mode */
#define WM_BUS_MODE_STANDARD            1

/* Bus Max size for read/write operations */
#define WM_BUS_MAX_SIZE                 512

/* Return values */
#define WM_BUS_PROC_DONE                0
        
#define WM_BUS_MODE_UNKNOWN_TYPE        -1
#define WM_BUS_UNKNOWN_TYPE             -11
#define WM_BUS_BAD_PARAMETER            -12
#define WM_BUS_SPI1_ALREADY_USED        -13
#define WM_BUS_I2C_SOFT_ALREADY_USED    -15
#define WM_BUS_PARALLEL_ALREADY_USED    -16
        
#define WM_BUS_UNKNOWN_HANDLE           -21
#define WM_BUS_HANDLE_NOT_OPENED        -22
#define WM_BUS_NO_MORE_HANDLE_FREE      -23
        
#define WM_BUS_NOT_CONNECTED_ON_I2C     -31
#define WM_BUS_NOT_ALLOWED_ADDRESS      -32
#define WM_BUS_I2C_SOFT_GPIO_NOT_GPIO   -33

#define WM_BUS_SPI_LCDEN_NOT_FREE       -34
#define WM_BUS_SPI_AUX_NOT_FREE         -35
#define WM_BUS_SPI_GPIO_CS_NOT_GPIO     -36
#define WM_BUS_SPI_GPIO_CS_NOT_FREE     -37

#define WM_BUS_PARALLEL_LCDEN_GPIO8_PB	 -38
#define WM_BUS_PARALLEL_CSUSER_GPIO_USED -39
#define WM_BUS_SPI_SPIEN_GPIO8_PB        -40
#define WM_BUS_PARALLEL_LCDEN_PB         -41
#define WM_BUS_SPI_CS_HARD_NOT_COHERENT	 -42


/* SPI1 bus settings structure */
typedef struct
{
    u32 Clk_Speed;
    u32 Clk_Mode;
    u32 ChipSelect;
    u32 ChipSelectPolarity;
    u32 LsbFirst;
	u32 GpioChipSelect; 
	u32 WriteByteHandling;     
} wm_busSPI1Settings_t;

#ifndef __WAVECOM_DEC__
/* Defined values for SPI Clock speed */        /* Allowed for following products :    */
#define WM_BUS_SPI_SCL_SPEED_13Mhz      0x00    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_6_5Mhz     0x01    /* Q31X6 Q24X6       P32X6       P5186 */
#define WM_BUS_SPI_SCL_SPEED_4_33Mhz    0x02    /* Q31X6 Q24X6       P32X6       P5186 */
#define WM_BUS_SPI_SCL_SPEED_3_25Mhz    0x03    /* Q31X6 Q24X6 Q2XX3 P32X6 P3XX3 P5186 */
#define WM_BUS_SPI_SCL_SPEED_2_6Mhz     0x04    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_2_167Mhz   0x05    /* Q31X6 Q24X6       P32X6       P5186 */
#define WM_BUS_SPI_SCL_SPEED_1_857Mhz   0x06    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_1_625Mhz   0x07    /* Q31X6 Q24X6 Q2XX3 P32X6 P3XX3       */
#define WM_BUS_SPI_SCL_SPEED_1_44Mhz    0x08    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_1_3Mhz     0x09    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_1_181Mhz   0x0A    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_1_083Mhz   0x0B    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_1Mhz       0x0C    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_926Khz     0x0D    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_867Khz     0x0E    /* Q31X6 Q24X6       P32X6             */
#define WM_BUS_SPI_SCL_SPEED_812Khz     0x0F    /* Q31X6 Q24X6 Q2XX3 P32X6 P3XX3       */
#define WM_BUS_SPI_SCL_SPEED_101Khz     0x10    /*             Q2XX3       P3XX3       */

/* Defined values for SPI Clock mode */
#define WM_BUS_SPI_SCK_MODE_0           0x00
#define WM_BUS_SPI_SCK_MODE_1           0x01
#define WM_BUS_SPI_SCK_MODE_2           0x02
#define WM_BUS_SPI_SCK_MODE_3           0x03

/* Defined values for SPI ChipSelect */
#define WM_BUS_SPI_ADDRESS_CS_GPIO      0x00
#define WM_BUS_SPI_ADDRESS_SPI_EN_Q31   0x01    // Only usable on Q31X6 product
#define WM_BUS_SPI_ADDRESS_SPI_EN       0x02    // Only usable on Q24X3 and P32X3 products
#define WM_BUS_SPI_ADDRESS_SPI_AUX      0x03    // Only usable on Q24X3 and P32X3 products
#define WM_BUS_SPI_ADDRESS_CS_NONE      0x04

/* Defined values for ChipSelectPolarity */
#define WM_BUS_SPI_CS_POL_LOW           0x00
#define WM_BUS_SPI_CS_POL_HIGH          0x01

/* Defined values for LsbFirst */
#define WM_BUS_SPI_MSB_FIRST            0x00
#define WM_BUS_SPI_LSB_FIRST            0x01

/* Defined values for WriteByteHandling */
#define WM_BUS_SPI_BYTE_HANDLING        0x00 
#define WM_BUS_SPI_FRAME_HANDLING       0x01 


/* I2C Soft bus settings structure */
typedef struct
{
    u32 Scl_Gpio;
    u32 Sda_Gpio;
} wm_busI2CSoftSettings_t;


/* Para bus settings structure */
typedef struct
{
    u32 ChipSelect;
    u32 Lcd_AddressSetUpTime;
    u32 Lcd_LcdenSignalPulseDuration;
    u32 Lcd_PolarityControl;
    u32 Csusr_NbWaitState;
    u32 ReverseOrDirectOrder;
    u32 Pad [ 3 ];  // Reserved
} wm_busParallelSettings_t;

/* Defined values for ChipSelect */
#define WM_BUS_PARA_CSUSR_AS_CS        0x01
#define WM_BUS_PARA_LCDEN_AS_CS        0x03

/* Defined values for Lcd_PolarityControl */
#define WM_BUS_PARA_LCDEN_POL_LOW      0x01
#define WM_BUS_PARA_LCDEN_POL_HIGH     0x00

/* Defined values for Csusr_NbWaitState */
#define WM_BUS_PARA_CSUSR_0_WAIT_STATE 0x00
#define WM_BUS_PARA_CSUSR_1_WAIT_STATE 0x01
#define WM_BUS_PARA_CSUSR_2_WAIT_STATE 0x02
#define WM_BUS_PARA_CSUSR_3_WAIT_STATE 0x03

/* Defined values for ReverseOrDirectOrder */
#define WM_BUS_PARA_DATA_DIRECT_ORDER  0x00
#define WM_BUS_PARA_DATA_REVERSE_ORDER 0x01

/* Defined values for A2 pin state */
#define WM_BUS_PARA_ADDRESS_A2_SET     0x04
#define WM_BUS_PARA_ADDRESS_A2_RESET   0x00


/* Bus settings union */
typedef union
{
    wm_busSPI1Settings_t    SPI1;
    wm_busI2CSoftSettings_t I2C_Soft;
    wm_busParallelSettings_t Parallel;
} wm_busSettings_u;


/* Bus access mode strucure */
typedef struct
{
    u32 Address;        /* For all bus types                                        */
                        /*  -> SPI : 16 bits only on Q24X3 and P32X3 products       */
                        /*           32 bits on Q24X6 and P32X6 products            */
                        /*  -> I2C : 7 bits peripheral address                      */
                        /*  -> Parallel : 1 bit to set A2 pin state                 */
                        
    u32 Opcode;         /* SPI Only, 8  bits only on Q24X3 and P32X3 products       */
    u8 OpcodeLength;    /* SPI Only, instruction length on Q24X3 and P32X3 products */
    u8 AddressLength;   /* SPI Only, not relevant on Q24X3 and P32X3 products       */
} wm_busAccess_t;




/****************************************************************************/
/*  Bus functions                                                           */
/****************************************************************************/

s32 wm_busOpen ( u32 BusType, u32 Mode, wm_busSettings_u * Settings );
/* Opens the device indicated by BusType                                    */
/* PARAMETERS                                                               */
/* BusType is the device to open                                            */
/* Mode is the mode to use                                                  */
/* Settings is the configuration structure                                  */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_busClose ( s32 Handle );
/* Closes the device indicated by Handle                                    */
/* PARAMETERS                                                               */
/* Handle is the one returned by the open function                          */
/* RETURNS                                                                  */
/* 0 on successful completion                                               */
/* negative error value                                                     */


s32 wm_busWrite ( s32 Handle, wm_busAccess_t * pAccessMode, void * pDataToWrite, u32 NbBytes );
/* Writes datas on the device indicated by Handle                           */
/* PARAMETERS                                                               */
/* Handle is the one returned by the open function                          */
/* pAccessMode is the structure to use to access the device                 */
/* pDataToWrite is the data buffer to write on device                       */
/* NbBytes is the data buffer size                                          */
/* RETURNS                                                                  */
/* Nb of written bytes on success                                           */
/* negative error value                                                     */


s32 wm_busRead ( s32 Handle, wm_busAccess_t * pAccessMode, void * pDataToRead, u32 NbBytes );
/* Reads datas on the device indicated by Handle                            */
/* PARAMETERS                                                               */
/* Handle is the one returned by the open function                          */
/* pAccessMode is the structure to use to access the device                 */
/* pDataToRead is the data buffer to read from device                       */
/* NbBytes is the data buffer size                                          */
/* RETURNS                                                                  */
/* Nb of read bytes on success                                              */
/* negative error value                                                     */

#endif /* __WAVECOM_DEC__ */


#endif  /* __BUS_API__ */
