/********************************************************************************************/
/*  adl_gpio.h   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/* File    :   adl_gpio.h                                                   */
/*                                                                          */
/* Scope   :   Gpio management functions                                    */
/*                                                                          */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_gpio.c>>}}*/

/*       adl_ioSubscribe ()                                                 */
/*       adl_ioUnsubscribe ()                                               */
/*       adl_ioRead ()                                                      */
/*       adl_ioWrite ()                                                     */
/*       adl_ioGetProductType ()                                            */

/*{{SHUT_OUT_HEAD_END<<adl_gpio.c>>}}*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_gpio.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  25.08.04 | DPO    | 1.10           | * Automatic prototype update       
 * ----------+--------+----------------+-------------------------------------
 *  23.04.04 | DPO    | 1.9            | * P51 product gpio constants update
 *           |        |                | d                                  
 * ----------+--------+----------------+-------------------------------------
 *  23.04.04 | DPO    | 1.8            | * New Q2400 product Gpio constants 
 * ----------+--------+----------------+-------------------------------------
 *  07.04.04 | DPO    | 1.7            | * Q2501 product GPIO 2 added       
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.6            | * New Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  26.01.04 | DPO    | 1.5            | * New Q2400 product                
 * ----------+--------+----------------+-------------------------------------
 *  03.10.03 | dpo    | 1.4            | * New ADL_IO_ID_U32_TO_U16 macro fo
 *           |        |                | r I2C bus API                      
 * ----------+--------+----------------+-------------------------------------
 *  25.04.03 | dpo    | 1.3            | * Update product types and gpio lab
 *           |        |                | els for Q1 and P51 products        
 * ----------+--------+----------------+-------------------------------------
 *  26.11.02 | dpo    | 1.2            | * Product Types and Gpio Labels upd
 *           |        |                | ate                                
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_GPIO_H__
#define __ADL_GPIO_H__


/*************/
/* Constants */
/*************/

/* Max Nb of Gpios */
#define ADL_IO_MAX_NB   11

/* Wismo Quik Q24X0 Product Gpio labels */
#define ADL_IO_Q24X0_GPI    0x00000001
#define ADL_IO_Q24X0_GPO_0  0x00000002
#define ADL_IO_Q24X0_GPO_1  0x00000004
#define ADL_IO_Q24X0_GPO_2  0x00000008
#define ADL_IO_Q24X0_GPO_3  0x00000010
#define ADL_IO_Q24X0_GPIO_0 0x00000020
#define ADL_IO_Q24X0_GPIO_4 0x00000200
#define ADL_IO_Q24X0_GPIO_5 0x00000400

/* Wismo Quik Q24X3 and Q23X3 Product Gpio labels */
#define ADL_IO_Q24X3_GPI    0x00000001
#define ADL_IO_Q24X3_GPO_1  0x00000004
#define ADL_IO_Q24X3_GPO_2  0x00000008
#define ADL_IO_Q24X3_GPIO_0 0x00000010
#define ADL_IO_Q24X3_GPIO_4 0x00000100
#define ADL_IO_Q24X3_GPIO_5 0x00000200

/* Wismo Quik Q24X6 Product Gpio labels */
#define ADL_IO_Q24X6_GPI    0x00000001
#define ADL_IO_Q24X6_GPO_0  0x00000002
#define ADL_IO_Q24X6_GPO_1  0x00000004
#define ADL_IO_Q24X6_GPO_2  0x00000008
#define ADL_IO_Q24X6_GPO_3  0x00000010
#define ADL_IO_Q24X6_GPIO_0 0x00000020
#define ADL_IO_Q24X6_GPIO_4 0x00000200
#define ADL_IO_Q24X6_GPIO_5 0x00000400

/* Wismo Pac P32X3 and P31X3 Product Gpio labels */
#define ADL_IO_P32X3_GPI    0x00000001
#define ADL_IO_P32X3_GPIO_0 0x00000008
#define ADL_IO_P32X3_GPIO_2 0x00000020
#define ADL_IO_P32X3_GPIO_3 0x00000040
#define ADL_IO_P32X3_GPIO_4 0x00000080
#define ADL_IO_P32X3_GPIO_5 0x00000100

/* Wismo Pac P32X6 Product Gpio labels */
#define ADL_IO_P32X6_GPI    0x00000001
#define ADL_IO_P32X6_GPO_0  0x00000002
#define ADL_IO_P32X6_GPIO_0 0x00000008
#define ADL_IO_P32X6_GPIO_2 0x00000020
#define ADL_IO_P32X6_GPIO_3 0x00000040
#define ADL_IO_P32X6_GPIO_4 0x00000080
#define ADL_IO_P32X6_GPIO_5 0x00000100
#define ADL_IO_P32X6_GPIO_8 0x00000800

/* Wismo Quik Q31X6 Product Gpio labels */
#define ADL_IO_Q31X6_GPI    0x00000001
#define ADL_IO_Q31X6_GPO_1  0x00000004
#define ADL_IO_Q31X6_GPO_2  0x00000008
#define ADL_IO_Q31X6_GPIO_3 0x00000080
#define ADL_IO_Q31X6_GPIO_4 0x00000100
#define ADL_IO_Q31X6_GPIO_5 0x00000200
#define ADL_IO_Q31X6_GPIO_6 0x00000400
#define ADL_IO_Q31X6_GPIO_7 0x00000800

/* Wismo Pac P5186 Product Gpio labels */
#define ADL_IO_P51X6_GPO_0   0x00000001
#define ADL_IO_P51X6_GPO_1   0x00000002
#define ADL_IO_P51X6_GPIO_0  0x00000080
#define ADL_IO_P51X6_GPIO_4  0x00000800
#define ADL_IO_P51X6_GPIO_5  0x00001000
#define ADL_IO_P51X6_GPIO_8  0x00008000
#define ADL_IO_P51X6_GPIO_9  0x00010000
#define ADL_IO_P51X6_GPIO_10 0x00020000
#define ADL_IO_P51X6_GPIO_11 0x00040000
#define ADL_IO_P51X6_GPIO_12 0x00080000

/* Wismo Quik Q25X1 Product Gpio labels */
#define ADL_IO_Q25X1_GPI    0x00000001
#define ADL_IO_Q25X1_GPO_0  0x00000002
#define ADL_IO_Q25X1_GPO_1  0x00000004
#define ADL_IO_Q25X1_GPO_2  0x00000008
#define ADL_IO_Q25X1_GPO_3  0x00000010
#define ADL_IO_Q25X1_GPIO_0 0x00000020
#define ADL_IO_Q25X1_GPIO_1 0x00000040
#define ADL_IO_Q25X1_GPIO_2 0x00000080
#define ADL_IO_Q25X1_GPIO_3 0x00000100
#define ADL_IO_Q25X1_GPIO_4 0x00000200
#define ADL_IO_Q25X1_GPIO_5 0x00000400


// u16 <-> u32 Gpio ID conversion
#define ADL_IO_ID_U32_TO_U16(_X_)   ( ( _X_ < 0x00010000 ) ? ( u16 ) ( _X_ ) :\
                                                             ( u16 ) ( ~( _X_ >> 16 ) ) )


/*****************************/
/* Gpio Polling Handler Type */
/*****************************/
typedef void ( * adl_ioHdlr_f ) ( u8, u32 );


/****************/
/* Product Type */
/****************/
typedef enum
{
    ADL_IO_PRODUCT_TYPE_Q24X3,
    ADL_IO_PRODUCT_TYPE_Q24X6,
    ADL_IO_PRODUCT_TYPE_P32X3,
    ADL_IO_PRODUCT_TYPE_P32X6,
    ADL_IO_PRODUCT_TYPE_Q31X6,
    ADL_IO_PRODUCT_TYPE_P5186,
    ADL_IO_PRODUCT_TYPE_Q24X0,
    ADL_IO_PRODUCT_TYPE_Q25X1,
    
    /* Not a product type */
    ADL_IO_PRODUCT_TYPE_NB
} adl_ioProductTypes_e;


/**************/
/* Prototypes */
/**************/

/*{{SHUT_OUT_BODY_BEGIN<<adl_gpio.c>>}}*/


/***************************************************************************/
/*  Function   : adl_ioSubscribe                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribes to GPIO service and return a gpio handle       */
/*                                                                         */
/*  Return     : Gpio handle value on success                              */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_ALREADY_SUBSCRIBED if one requested Gpio is   */
/*                                              already subscribed         */
/*               ADL_RET_ERR_FATAL if a fatal error has occured            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  GpioMask          | x |   |   | Mask of Gpios to allocate              */
/*--------------------+---+---+---+----------------------------------------*/
/*  GpioDir           | x |   |   | Mask of Gpios direction                */
/*--------------------+---+---+---+----------------------------------------*/
/*  GpioDefValues     | x |   |   | Mask of Gpios default values           */
/*--------------------+---+---+---+----------------------------------------*/
/*  PollingTime       | x |   |   | Polling time interval                  */
/*--------------------+---+---+---+----------------------------------------*/
/*  GpioHandler       | x |   |   | Gpio polling handler                   */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_ioSubscribe( u32 GpioMask, u32 GpioDir, u32 GpioDefValues, u32 PollingTime, adl_ioHdlr_f GpioHandler );



/***************************************************************************/
/*  Function   : adl_ioUnsubscribe                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribes from a GPIO handle                           */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle in unknown          */
/*               ADL_RET_ERR_FATAL if a fatal error has occured            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Gpio Handle to release                 */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_ioUnsubscribe( u8 Handle );



/***************************************************************************/
/*  Function   : adl_ioRead                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Reads Gpio subscribed as input on the given handle        */
/*                                                                         */
/*  Return     : Gpio read values mask                                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Gpio Handle to read                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

u32 adl_ioRead( u8 Handle );



/***************************************************************************/
/*  Function   : adl_ioWrite                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Writes one or several Gpio values                         */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle in unknown          */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_FATAL if a fatal error has occured            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Gpio Handle to write                   */
/*--------------------+---+---+---+----------------------------------------*/
/*  GpioMask          | x |   |   | Mask of Gpios to write                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  GpioValues        | x |   |   | Mask of Gpio values to write           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_ioWrite( u8 Handle, u32 GpioMask, u32 GpioValues );



/***************************************************************************/
/*  Function   : adl_ioGetProductType                                      */
/*-------------------------------------------------------------------------*/
/*  Object     : Get the current product type                              */
/*                                                                         */
/*  Return     : Current product type                                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

adl_ioProductTypes_e adl_ioGetProductType( void );





/*{{SHUT_OUT_BODY_END<<adl_gpio.c>>}}*/



#endif // __ADL_GPIO_H__

