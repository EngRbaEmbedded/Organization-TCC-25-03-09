/********************************************************************************************/
/*  get_product.h   -  Copyright Wavecom S.A. (c) 2003                                      */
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
/*  File       : get_product.h                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : get_product function header                               */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Common\itf\get_product.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.2            | * Add Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.1            | * Add Q2400 product                
 * ----------+--------+----------------+-------------------------------------
 *  24.07.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


#ifndef __GET_PRODUCT_H__
#define __GET_PRODUCT_H__ 


/* ------------------------------------------------------------------- */
/*                              Types                                  */
/* ------------------------------------------------------------------- */

typedef enum
{
    PRODUCT_NONE,
    PRODUCT_Q2XX3,
    PRODUCT_P3XX3,
    PRODUCT_Q24X6,
    PRODUCT_P32X6,
    PRODUCT_Q31X6,
    PRODUCT_P51X6,
    PRODUCT_Q24X0,
    PRODUCT_Q25X1
} ProductType_t;


/* ------------------------------------------------------------------- */
/*                            Prototypes                               */
/* ------------------------------------------------------------------- */

/***************************************************************************/
/*  Function   : get_product                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Get product type from at+cgmr command response            */
/*                                                                         */
/*  Return     : ProductType_t                                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CgmrRsp           |   |   |   | String containing at+cgmr response     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
ProductType_t get_product ( ascii * CgmrRsp );


#endif /* __GET_PRODUCT_H__ */
