/********************************************************************************************/
/*  adl_flash.h   -  Copyright Wavecom S.A. (c) 2002                                        */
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
/* File    :   adl_flash.h                                                  */
/*                                                                          */
/* Scope   :   Flash processing fonctions                                   */
/*                                                                          */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_flash.c>>}}*/

/*       adl_flhSubscribe ()                                                */
/*       adl_flhExist ()                                                    */
/*       adl_flhRead ()                                                     */
/*       adl_flhWrite ()                                                    */
/*       adl_flhErase ()                                                    */
/*       adl_flhGetFreeMem ()                                               */
/*       adl_flhGetIDCount ()                                               */
/*       adl_flhGetUsedSize ()                                              */

/*{{SHUT_OUT_HEAD_END<<adl_flash.c>>}}*/
/*
 * $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\adk\itf\adl_flash.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  07.05.04 | DPO    | 1.4            | * New APIs * Return codes update   
 * ----------+--------+----------------+-------------------------------------
 *  09.12.03 | dpo    | 1.3            | * Flash API update                 
 * ----------+--------+----------------+-------------------------------------
 *  22.11.02 | dpo    | 1.2            | * adl_flhGetFreeMem prototype updat
 *           |        |                | e                                  
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_FLASH_H__
#define __ADL_FLASH_H__


/*************/
/* Constants */
/*************/

/* Constant to represent all an handle IDs */
#define ADL_FLH_ALL_IDS 0xFFFF

/* Specific flash service error codes */
#define ADL_FLH_RET_ERR_OBJ_NOT_EXIST   ADL_RET_ERR_SPECIFIC_BASE
#define ADL_FLH_RET_ERR_MEM_FULL        ADL_RET_ERR_SPECIFIC_BASE - 1
#define ADL_FLH_RET_ERR_NO_ENOUGH_IDS   ADL_RET_ERR_SPECIFIC_BASE - 2
#define ADL_FLH_RET_ERR_ID_OUT_OF_RANGE ADL_RET_ERR_SPECIFIC_BASE - 3


/**************/
/* Prototypes */
/**************/


/*{{SHUT_OUT_BODY_BEGIN<<adl_flash.c>>}}*/


/***************************************************************************/
/*  Function   : adl_flhSubscribe                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribes and build space for provided handle            */
/*                                                                         */
/*  Return     : OK on sucess                                              */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_ALREADY_SUBSCRIBED if space is already created*/
/*               ADL_FLH_RET_ERR_NO_ENOUGH_IDS if not enough object IDs    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Handle             | x |   |   | Flash handle to subscribe to           */
/*--------------------+---+---+---+----------------------------------------*/
/* NbObjectsRes       | x |   |   | Number of objects to reserve           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_flhSubscribe ( ascii * Handle, u16 NbObjectsRes );



/***************************************************************************/
/*  Function   : adl_flhExist                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Test flash object existence                               */
/*                                                                         */
/*  Return     : 0 if flash object does not exist                          */
/*               ADL_RET_ERR_UNKNOWN_HDL if handle is not subscribed       */
/*               ADL_FLH_RET_ERR_ID_OUT_OF_RANGE if ID is out of handle    */
/*                                               range                     */
/*               flash object length otherwise                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Handle             | x |   |   | Flash handle                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Flash object ID                        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_flhExist( ascii * Handle, u16 ID );



/***************************************************************************/
/*  Function   : adl_flhRead                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Read flash object                                         */
/*                                                                         */
/*  Return     : OK on successful reading                                  */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_UNKNOWN_HDL if handle is not subscribed       */
/*               ADL_FLH_RET_ERR_ID_OUT_OF_RANGE if ID is out of handle    */
/*                                               range                     */
/*               ADL_FLH_RET_ERR_OBJ_NOT_EXIST if the object does not exist*/
/*               ADL_RET_ERR_FATAL if a fatal error has occured            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Handle             | x |   |   | Flash handle                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Flash object ID                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  Len               | x |   |   | Read data len                          */
/*--------------------+---+---+---+----------------------------------------*/
/*  ReadData          | x |   |   | Read Data Buffer                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_flhRead( ascii * Handle, u16 ID, u16 Len, u8 * ReadData );



/***************************************************************************/
/*  Function   : adl_flhWrite                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Write flash object                                        */
/*                                                                         */
/*  Return     : OK on successful reading                                  */
/*               ADL_RET_ERR_PARAM if one parameter has an incorrect value */
/*               ADL_RET_ERR_UNKNOWN_HDL if handle is not subscribed       */
/*               ADL_FLH_RET_ERR_ID_OUT_OF_RANGE if ID is out of handle    */
/*                                               range                     */
/*               ADL_RET_ERR_FATAL if a fatal error has occured            */
/*               ADL_FLH_RET_ERR_MEM_FULL if there is no more flash memory */
/*               ADL_FLH_RET_ERR_NO_ENOUGH_IDS if the object can not be    */
/*                   created due to the global ID number limitation.       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Handle             | x |   |   | Flash handle                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Flash object ID                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  Len               | x |   |   | Write data len                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  WriteData         | x |   |   | Write Data Buffer                      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_flhWrite( ascii * Handle, u16 ID, u16 Len, u8 * WriteData );



/***************************************************************************/
/*  Function   : adl_flhErase                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Erase flash object                                        */
/*                                                                         */
/*  Return     : OK on successful erasing                                  */
/*               ADL_RET_ERR_UNKNOWN_HDL if handle is not subscribed       */
/*               ADL_FLH_RET_ERR_ID_OUT_OF_RANGE if ID is out of handle    */
/*                                               range                     */
/*               ADL_RET_ERR_FATAL if a fatal error has occured            */
/*               ADL_FLH_RET_ERR_OBJ_NOT_EXIST if the object does not exist*/
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Handle             | x |   |   | Flash handle                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                | x |   |   | Flash object ID                        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 adl_flhErase( ascii * Handle, u16 ID );



/***************************************************************************/
/*  Function   : adl_flhGetFreeMem                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Get remaining flash memory                                */
/*                                                                         */
/*  Return     : Current free flash memory                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

u32 adl_flhGetFreeMem( void );



/***************************************************************************/
/*  Function   : adl_flhGetIDCount                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Get ID cound for an handle (or remaining ID count)        */
/*                                                                         */
/*  Return     : ID count on success                                       */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle is unknown          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Handle             | X |   |   | Handle from which to retrieve ID count */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_flhGetIDCount( ascii * Handle );



/***************************************************************************/
/*  Function   : adl_flhGetUsedSize                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Get used size of an ID range in the Handle                */
/*               0 .. ADL_FLH_ALL_IDS range may be used for all handle IDs */
/*               NULL handle may be used to get the whole used size        */
/*                                                                         */
/*  Return     : Used size on success                                      */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle is unknown          */
/*               ADL_FLH_RET_ERR_ID_OUT_OF_RANGE if one of the IDs is out  */
/*                                               of handle range           */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Handle             | X |   |   | Handle from which to retrieve ID count */
/*--------------------+---+---+---+----------------------------------------*/
/* StartID            | X |   |   | First Range ID                         */
/*--------------------+---+---+---+----------------------------------------*/
/* EndID              | X |   |   | End Range ID                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_flhGetUsedSize( ascii * Handle, u16 StartID, u16 EndID );





/*{{SHUT_OUT_BODY_END<<adl_flash.c>>}}*/


#endif // __ADL_FLASH_H__

