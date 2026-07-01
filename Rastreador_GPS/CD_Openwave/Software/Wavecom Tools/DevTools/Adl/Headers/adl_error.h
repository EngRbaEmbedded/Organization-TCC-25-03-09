/********************************************************************************************/
/*  adl_error.h   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/* File    :   adl_error.h                                                  */
/*                                                                          */
/* Scope   :   Errors fonction and definition                               */
/*                                                                          */
/*
 * $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\adk\itf\adl_error.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.4            | * Added : No More Handles error cod
 *           |        |                | e                                  
 * ----------+--------+----------------+-------------------------------------
 *  14.01.03 | slr    | 1.3            | Add ADL_RET_ERR_PIN_KO error code  
 * ----------+--------+----------------+-------------------------------------
 *  02.12.02 | dpo    | 1.2            | * Errors update                    
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_ERROR_H__
#define __ADL_ERROR_H__


/**********************/
/* Error return codes */
/**********************/

#define ADL_RET_ERR_PARAM                   -2
#define ADL_RET_ERR_UNKNOWN_HDL             -3
#define ADL_RET_ERR_ALREADY_SUBSCRIBED      -4
#define ADL_RET_ERR_NOT_SUBSCRIBED          -5
#define ADL_RET_ERR_FATAL                   -6
#define ADL_RET_ERR_BAD_HDL                 -7
#define ADL_RET_ERR_BAD_STATE               -8
#define ADL_RET_ERR_PIN_KO                  -9
#define ADL_RET_ERR_NO_MORE_HANDLES         -10

#define ADL_RET_ERR_SPECIFIC_BASE           -20


/*********************************/
/* Error Handler Type Definition */
/*********************************/

typedef bool ( * adl_errHdlr_f ) ( u16, ascii * );


/****************/
/* Error Levels */
/****************/

#define     ADL_ERR_LEVEL_MEM   0x0010
#define     ADL_ERR_LEVEL_FLH   0x0020
#define     ADL_ERR_LEVEL_IO    0x0030

#define     ADL_ERR_LEVEL_APP   0x0100


/* Memory errors */
enum
{
    ADL_ERR_MEM_GET = ADL_ERR_LEVEL_MEM,
    ADL_ERR_MEM_RELEASE
};

/* Flash errors */
enum
{
    ADL_ERR_FLH_READ = ADL_ERR_LEVEL_FLH,
    ADL_ERR_FLH_WRITE,
    ADL_ERR_FLH_DELETE,
    ADL_ERR_FLH_DELETE_ALL
};

/* Gpio errors */
enum
{
    ADL_ERR_IO_ALLOCATE = ADL_ERR_LEVEL_IO,
    ADL_ERR_IO_RELEASE,
    ADL_ERR_IO_READ,
    ADL_ERR_IO_WRITE
};



/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : adl_errSubscribe                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to error service, providing a handler           */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM if the provided handler is invalid      */
/*               ADL_RET_ERR_ALREADY_SUBSCRIBED if the service is already  */
/*                                              subscribed                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ErrorHandler      | x |   |   | Application Error handler callback     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_errSubscribe( adl_errHdlr_f ErrorHandler );


/***************************************************************************/
/*  Function   : adl_errUnsubscribe                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from error service                            */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM if the provided handler is invalid      */
/*               ADL_RET_ERR_UNKNOWN_HDL  if the provided handler is not   */
/*                                        the current one                  */
/*               ADL_RET_ERR_NOT_SUBSCRIBED if the service is not          */
/*                                           subscribed                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ErrorHandler      | x |   |   | Application Error handler callback     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_errUnsubscribe( adl_errHdlr_f ErrorHandler );


/***************************************************************************/
/*  Function   : adl_errHalt                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Run error, call error handler and may reset the product   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ErrorID           | x |   |   |  Error ID to run                       */
/*--------------------+---+---+---+----------------------------------------*/
/*  ErrorStr          | x |   |   |  Error String to display               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void adl_errHalt( u16 ErrorID, ascii * ErrorStr );


#endif // __ADL_ERROR_H__

