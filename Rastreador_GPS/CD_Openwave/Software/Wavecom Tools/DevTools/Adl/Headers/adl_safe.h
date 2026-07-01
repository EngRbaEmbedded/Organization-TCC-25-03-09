/********************************************************************************************/
/*  adl_safe.h   -  Copyright Wavecom S.A. (c) 2003                                         */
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
/* File    :   adl_safe.h                                                   */
/*                                                                          */
/* Scope   :   Application safe mode service definitions                    */
/*                                                                          */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_safe.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  28.07.04 | DPO    | 1.1            | * New constant for suspend mode    
 * ----------+--------+----------------+-------------------------------------
 *  18.07.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_SAFE_H__
#define __ADL_SAFE_H__

/*********/
/* Types */
/*********/

/* Command type enum */
typedef enum
{
    ADL_SAFE_CMD_WDWL,              // AT+WDWL
    ADL_SAFE_CMD_WDWL_READ,         // AT+WDWL?
    ADL_SAFE_CMD_WDWL_OTHER,        // WDWL other syntax
    
    ADL_SAFE_CMD_WOPEN_STOP,        // AT+WOPEN=0
    ADL_SAFE_CMD_WOPEN_START,       // AT+WOPEN=1
    ADL_SAFE_CMD_WOPEN_GET_VERSION, // AT+WOPEN=2
    ADL_SAFE_CMD_WOPEN_ERASE_OBJ,   // AT+WOPEN=3
    ADL_SAFE_CMD_WOPEN_ERASE_APP,   // AT+WOPEN=4
    ADL_SAFE_CMD_WOPEN_SUSPEND_APP, // AT+WOPEN=5
    ADL_SAFE_CMD_WOPEN_READ,        // AT+WOPEN?
    ADL_SAFE_CMD_WOPEN_TEST,        // AT+WOPEN=?
    ADL_SAFE_CMD_WOPEN_OTHER        // WOPEN other syntax
} adl_safeCmdType_e;


/*************************************/
/* Safe mode Handler Type Definition */
/*************************************/

typedef bool ( * adl_safeHdlr_f ) ( adl_safeCmdType_e CmdType, adl_atCmdPreParser_t * paras );


/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : adl_safeSubscribe                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to Application safe mode service,               */
/*               providing a handler                                       */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM if the provided handler is invalid      */
/*               ADL_RET_ERR_ALREADY_SUBSCRIBED if the service is already  */
/*                                              subscribed                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  WDWLopt           | x |   |   | additionnal options for WDWL command   */
/*--------------------+---+---+---+----------------------------------------*/
/*  WOPENopt          | x |   |   | additionnal options for WOPEN command  */
/*--------------------+---+---+---+----------------------------------------*/
/*  SafeHandler       | x |   |   | handler callback                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_safeSubscribe ( u16 WDWLopt, u16 WOPENopt, adl_safeHdlr_f SafeHandler );


/***************************************************************************/
/*  Function   : adl_safeUnsubscribe                                       */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from Application safe mode service            */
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
/*  SafeHandler       | x |   |   | handler callback                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_safeUnsubscribe( adl_safeHdlr_f SafeHandler );


/***************************************************************************/
/*  Function   : adl_safeRunCommand                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Run WDWL or WOPEN command, with provided parameters       */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_PARAM if the provided handler is invalid      */
/*               ADL_RET_ERR_NOT_SUBSCRIBED if the service is not          */
/*                                          subscribed                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CmdType           | x |   |   | Command type to run                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  rsphdl            | x |   |   | Subscribed responses handler           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 adl_safeRunCommand ( adl_safeCmdType_e CmdType, adl_atRspHandler_t rsphdl );


#endif // __ADL_SAFE_H__
