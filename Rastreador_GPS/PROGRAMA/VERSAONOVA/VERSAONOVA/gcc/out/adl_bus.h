/********************************************************************************************/
/*  adl_bus.h   -  Copyright Wavecom S.A. (c) 2002                                          */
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

/****************************************************************************/
/* File    :   adl_bus.h                                                    */
/*                                                                          */
/* Scope   :   Bus common constants and fonctions                           */
/*                                                                          */
/*
 * $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\adk\itf\adl_bus.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  06.04.05 | DPO    | 1.10           | *   Resolution for 28170: New mode 
 *           |        |                | without any CS pin for SPI Bus ADL 
 *           |        |                | Service                            
 * ----------+--------+----------------+-------------------------------------
 *  12.07.04 | DPO    | 1.9            | * Write Byte Handling constant valu
 *           |        |                | es modified                        
 * ----------+--------+----------------+-------------------------------------
 *  23.06.04 | DPO    | 1.8            | * Bus type constant values modified
 * ----------+--------+----------------+-------------------------------------
 *  25.04.03 | dpo    | 1.6            | * More informations on SPI speeds, 
 *           |        |                | according to products              
 * ----------+--------+----------------+-------------------------------------
 *  06.01.03 | dpo    | 1.5            | * Polarity constants change for par
 *           |        |                | allel bus                          
 * ----------+--------+----------------+-------------------------------------
 *  03.12.02 | dpo    | 1.4            | * Syntax mistake correction        
 * ----------+--------+----------------+-------------------------------------
 *  02.12.02 | dpo    | 1.3            | * Bus acces mode update            
 * ----------+--------+----------------+-------------------------------------
 *  13.11.02 | fdn    | 1.2            | * Parallel and SPI bus implementati
 *           |        |                | on                                 
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_BUS_H__
#define __ADL_BUS_H__


/*************/
/* Constants */
/*************/

/* Bus Types */
#define ADL_BUS_TYPE_SPI                0x10000000
#define ADL_BUS_TYPE_I2C_SOFT           0x20000000
#define ADL_BUS_TYPE_PARALLEL           0x40000000

/* Defined values for SPI Clock speed */            /* Allowed for following products :    */
#define ADL_BUS_SPI_SCL_SPEED_13Mhz     0x00000000  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_6_5Mhz    0x00000001  /* Q31X6 Q24X6       P32X6       P5186 */
#define ADL_BUS_SPI_SCL_SPEED_4_33Mhz   0x00000002  /* Q31X6 Q24X6       P32X6       P5186 */
#define ADL_BUS_SPI_SCL_SPEED_3_25Mhz   0x00000003  /* Q31X6 Q24X6 Q2XX3 P32X6 P3XX3 P5186 */
#define ADL_BUS_SPI_SCL_SPEED_2_6Mhz    0x00000004  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_2_167Mhz  0x00000005  /* Q31X6 Q24X6       P32X6       P5186 */
#define ADL_BUS_SPI_SCL_SPEED_1_857Mhz  0x00000006  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_1_625Mhz  0x00000007  /* Q31X6 Q24X6 Q2XX3 P32X6 P3XX3       */
#define ADL_BUS_SPI_SCL_SPEED_1_44Mhz   0x00000008  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_1_3Mhz    0x00000009  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_1_181Mhz  0x0000000A  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_1_083Mhz  0x0000000B  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_1Mhz      0x0000000C  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_926Khz    0x0000000D  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_867Khz    0x0000000E  /* Q31X6 Q24X6       P32X6             */
#define ADL_BUS_SPI_SCL_SPEED_812Khz    0x0000000F  /* Q31X6 Q24X6 Q2XX3 P32X6 P3XX3       */
#define ADL_BUS_SPI_SCL_SPEED_101Khz    0x00000010  /*             Q2XX3       P3XX3       */

/* SPI bus clock modes */
#define ADL_BUS_SPI_CLK_MODE_0          0x00000000
#define ADL_BUS_SPI_CLK_MODE_1          0x00001000
#define ADL_BUS_SPI_CLK_MODE_2          0x00002000
#define ADL_BUS_SPI_CLK_MODE_3          0x00003000

/* SPI bus chipSelect */
#define ADL_BUS_SPI_ADDR_CS_GPIO        0x00000000
#define ADL_BUS_SPI_ADDR_CS_SPI_EN      0x02000000
#define ADL_BUS_SPI_ADDR_CS_SPI_AUX     0x03000000
#define ADL_BUS_SPI_ADDR_CS_NONE        0x04000000

/* SPI bus chipSelectPolarity */
#define ADL_BUS_SPI_CS_POL_LOW          0x00000000
#define ADL_BUS_SPI_CS_POL_HIGH         0x00100000

/* SPI bus Msb/LsbFirst */
#define ADL_BUS_SPI_MSB_FIRST           0x00000000
#define ADL_BUS_SPI_LSB_FIRST           0x00000100

/* SPI bus WriteByteHandling */
#define ADL_BUS_SPI_BYTE_HANDLING       0x00010000
#define ADL_BUS_SPI_FRAME_HANDLING      0x00000000

/* PARA bus chipSelect */
#define ADL_BUS_PARA_CSUSR_AS_CS        0x01000000
#define ADL_BUS_PARA_LCDEN_AS_CS        0x03000000
    
/* PARA bus lcd_PolarityControl */
#define ADL_BUS_PARA_LCDEN_POL_LOW      0x00100000
#define ADL_BUS_PARA_LCDEN_POL_HIGH     0x00000000

/* PARA bus Csusr_NbWaitState */
#define ADL_BUS_PARA_CSUSR_0_WAIT_STATE 0x00000000
#define ADL_BUS_PARA_CSUSR_1_WAIT_STATE 0x00001000
#define ADL_BUS_PARA_CSUSR_2_WAIT_STATE 0x00002000
#define ADL_BUS_PARA_CSUSR_3_WAIT_STATE 0x00003000

/* PARA bus ReverseOrDirectOrder */
#define ADL_BUS_PARA_DATA_DIRECT_ORDER  0x00000000
#define ADL_BUS_PARA_DATA_REVERSE_ORDER 0x00010000

/* Defined values for A2 pin state */
#define ADL_BUS_PARA_ADDRESS_A2_SET     0x04
#define ADL_BUS_PARA_ADDRESS_A2_RESET   0x00


/* Bus Access Structure */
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
} adl_busAccess_t;


/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : adl_busSubscribe                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to bus Service                                  */
/*                                                                         */
/*  Return     : Bus handle on success                                     */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_ALREADY_SUBSCRIBED if requested bus & address */
/*                                             is already subscribed       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  BusAddress        | x |   |   | Type and address of bus                */
/*--------------------+---+---+---+----------------------------------------*/
/*  Param             | x |   |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_busSubscribe( u32 BusAddress, u32 Param );


/***************************************************************************/
/*  Function   : adl_busUnsubscribe                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from bus service                              */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle is unknown          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Bus handle                             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_busUnsubscribe( u8 Handle );


/***************************************************************************/
/*  Function   : adl_busRead                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Read on a subscribed bus                                  */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle is unknown          */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Bus Handle                             */
/*--------------------+---+---+---+----------------------------------------*/
/*  pAccessMode       | x |   |   | Bus Access Mode                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  Length            | x |   |   | Length of data to read                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  pDataToRead       | x |   |   | Data buffer to read                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_busRead( u8 Handle, adl_busAccess_t * pAccessMode, u32 Length, void * pDataToRead );


/***************************************************************************/
/*  Function   : adl_busWrite                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Write on a subscribed bus                                 */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle is unknown          */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Bus Handle                             */
/*--------------------+---+---+---+----------------------------------------*/
/*  pAccessMode       | x |   |   | Bus Access Mode                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  Length            | x |   |   | Length of data to write                */
/*--------------------+---+---+---+----------------------------------------*/
/*  pDataToWrite      | x |   |   | Data buffer to write                   */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_busWrite( u8 Handle, adl_busAccess_t * pAccessMode, u32 Length, void * pDataToWrite );



#endif // __ADL_BUS_H__

