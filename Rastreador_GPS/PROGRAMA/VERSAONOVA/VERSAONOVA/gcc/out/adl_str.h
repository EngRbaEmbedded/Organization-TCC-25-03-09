/********************************************************************************************/
/*  adl_str.h   -  Copyright Wavecom S.A. (c) 2003                                          */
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
/*  File       : adl_str.h                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL string service                                        */
/*                                                                         */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_str.c>>}}*/

/*       adl_strGetIDExt ()                                                 */
/*       adl_strGetID ()                                                    */
/*       adl_strIsTerminalResponse ()                                       */
/*       adl_strGetResponseExt ()                                           */
/*       adl_strGetResponse ()                                              */

/*{{SHUT_OUT_HEAD_END<<adl_str.c>>}}*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_str.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.11.04 | DPO    | 1.3            | * New +CREG & +CGREG response strin
 *           |        |                | gs                                 
 * ----------+--------+----------------+-------------------------------------
 *  23.11.04 | DPO    | 1.2            | * Internal update : automatic heade
 *           |        |                | r file extraction                  
 * ----------+--------+----------------+-------------------------------------
 *  23.01.04 | DPO    | 1.1            | * New +CMEE response string        
 * ----------+--------+----------------+-------------------------------------
 *  25.08.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_STR_H__
#define __ADL_STR_H__

/*********/
/* Types */
/*********/

// Strings ID enum
typedef enum
{
    ADL_STR_NO_STRING,  // Unknown string
    
    ADL_STR_OK,         // "OK"
    ADL_STR_BUSY,       // "BUSY"
    ADL_STR_NO_ANSWER,  // "NO ANSWER"
    ADL_STR_NO_CARRIER, // "NO CARRIER"
    ADL_STR_CONNECT,    // "CONNECT"
    ADL_STR_ERROR,      // "ERROR"
    ADL_STR_CME_ERROR,  // "+CME ERROR:"
    ADL_STR_CMS_ERROR,  // "+CMS ERROR:"
    ADL_STR_CPIN,       // "+CPIN:"

    ADL_STR_LAST_TERMINAL,      // All terminal responses are before this line

    ADL_STR_RING = ADL_STR_LAST_TERMINAL,   // "RING"
    ADL_STR_WIND,       // "+WIND:"
    ADL_STR_CRING,      // "+CRING:"
    ADL_STR_CPINC,      // "+CPINC:"
    ADL_STR_WSTR,       // "+WSTR:"
    ADL_STR_CMEE,       // "+CMEE:"
    ADL_STR_CREG,       // "+CREG:"
    ADL_STR_CGREG,      // "+CGREG:"
    
    // Last string ID
    ADL_STR_LAST
} adl_strID_e;

// Argument type constants
#define ADL_STR_ARG_TYPE_ASCII  0
#define ADL_STR_ARG_TYPE_U32    1



/*************/
/* Functions */
/*************/

/*{{SHUT_OUT_BODY_BEGIN<<adl_str.c>>}}*/


/***************************************************************************/
/*  Function   : adl_strGetIDExt                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Get ID of the provided AT string, and parse the argument  */
/*                                                                         */
/*  Return     : Detected string ID                                        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  str               | x |   |   | AT string to be parsed                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  arg               |   | x |   | parsed argment                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  argtype           |   | x |   | parsed argment type                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

adl_strID_e adl_strGetIDExt ( ascii * str, void * arg, u8 * argtype );



/***************************************************************************/
/*  Function   : adl_strGetID                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Get ID of the provided AT string                          */
/*                                                                         */
/*  Return     : Detected string ID                                        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  str               | x |   |   | AT string to be parsed                 */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

adl_strID_e adl_strGetID ( ascii * str );



/***************************************************************************/
/*  Function   : adl_strIsTerminalResponse                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Check if the provided response is a terminal one.         */
/*                                                                         */
/*  Return     : TRUE if the response is a terminal one.                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  RspID             | x |   |   | the response                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

bool adl_strIsTerminalResponse ( adl_strID_e RspID );



/***************************************************************************/
/*  Function   : adl_strGetResponseExt                                     */
/*-------------------------------------------------------------------------*/
/*  Object     : Get response string of the provided ID (with argument)    */
/*                                                                         */
/*  Return     : AT response string                                        */
/*               WARNING : mem buffer to be released by the caller !!!     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  RspID             | x |   |   | AT string Response ID                  */
/*--------------------+---+---+---+----------------------------------------*/
/*  arg               | x |   |   | Response argument                      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

ascii * adl_strGetResponseExt ( adl_strID_e RspID, u32 arg );



/***************************************************************************/
/*  Function   : adl_strGetResponse                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Get response string of the provided ID                    */
/*                                                                         */
/*  Return     : AT response string                                        */
/*               WARNING : mem buffer to be released by the caller !!!     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  RspID             | x |   |   | AT string Response ID                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

ascii * adl_strGetResponse ( adl_strID_e RspID );





/*{{SHUT_OUT_BODY_END<<adl_str.c>>}}*/


#endif
