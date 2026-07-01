/********************************************************************************************/
/*  adl_ad.h   -  Copyright Wavecom S.A. (c) 2003                                           */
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
/* File    :   adl_ad.h                                                     */
/*                                                                          */
/* Scope   :   Application & Data storage service definitions               */
/*                                                                          */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_ad.c>>}}*/

/*       adl_adSubscribe ()                                                 */
/*       adl_adUnsubscribe ()                                               */
/*       adl_adWrite ()                                                     */
/*       adl_adInfo ()                                                      */
/*       adl_adGetState ()                                                  */
/*       adl_adFinalise ()                                                  */
/*       adl_adDelete ()                                                    */
/*       adl_adInstall ()                                                   */
/*       adl_adRecompact ()                                                 */
/*       adl_adGetCellList ()                                               */
/*       adl_adFormat ()                                                    */

/*{{SHUT_OUT_HEAD_END<<adl_ad.c>>}}*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_ad.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  21.04.05 | DPO    | 1.4            | *   Resolution for 28375: [A&D stor
 *           |        |                | age] Error -22 returned when using 
 *           |        |                | adl_adRecompact () function        
 * ----------+--------+----------------+-------------------------------------
 *  20.04.05 | DPO    | 1.3            | *   Resolution for 28377: New "form
 *           |        |                | at" API in ADL A&D service         
 * ----------+--------+----------------+-------------------------------------
 *  22.12.04 | DPO    | 1.2            | * New return value for adl_adInfo  
 * ----------+--------+----------------+-------------------------------------
 *  20.12.04 | DPO    | 1.1            | * Automatic prototype extraction   
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.0   Nov 18 2003 13:34:40   dpo
 * Initial revision.
*/

#ifndef __ADL_AD_H__
#define __ADL_AD_H__

/*************/
/* Constants */
/*************/

/* Specific A&D service error codes */
#define ADL_AD_RET_ERR_NOT_AVAILABLE    ADL_RET_ERR_SPECIFIC_BASE
#define ADL_AD_RET_ERR_OVERFLOW         ADL_RET_ERR_SPECIFIC_BASE - 1
#define ADL_AD_RET_ERROR                ADL_RET_ERR_SPECIFIC_BASE - 2

/* Size undefined constant */
#define ADL_AD_SIZE_UNDEF   0xFFFFFFFF

/*********/
/* Types */
/*********/

// Cell informations structure
typedef struct
{
    u32   identifier;   // identifier
    u32   size;         // entry size
    void  *data;        // pointer to stored data
    u32   remaining;    // remaining writable space unless finalised
    bool  finalised;    // TRUE if entry is finalised
} adl_adInfo_t;

// Volume informations structure
typedef struct
{
    u32 freemem;        // Space free memory size
    u32 deletedmem;     // Deleted memory size
    u32 totalmem;       // Total memory
    u16 numobjects;     // Number of allocated objects
    u16 numdeleted;     // Number of deleted objects
    u8  pad;            // Not used
} adl_adState_t;

// Recompaction handler
typedef void ( * adl_adRecompactHandler_f ) ( void );

/**************/
/* Prototypes */
/**************/

/*{{SHUT_OUT_BODY_BEGIN<<adl_ad.c>>}}*/


/***************************************************************************/
/*  Function   : adl_adSubscribe                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to a Application & Data storage cell            */
/*                                                                         */
/*  Return     : Cell handle on success                                    */
/*               ADL_RET_ERR_ALREADY_SUBSCRIBED if the cell is already     */
/*                                              subscribed                 */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_BAD_STATE if an undefined size cell is already*/
/*                                            subscribed and not finalized */
/*               ADL_AD_RET_ERR_NOT_AVAILABLE if A&D space is not available*/
/*               ADL_AD_RET_ERR_OVERFLOW if there is not enough space for  */
/*                                       allocation                        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CellID            | x |   |   | Cell identifier                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  Size              | x |   |   | Cell size for allocation               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adSubscribe( u32 CellID, u32 Size );



/***************************************************************************/
/*  Function   : adl_adUnsubscribe                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from the provided cell                        */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle was not subscribed  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Cell handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adUnsubscribe ( u32 Handle );



/***************************************************************************/
/*  Function   : adl_adWrite                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Writes data to requested cell                             */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle was not subscribed  */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_BAD_STATE if the cell is finalised            */
/*               ADL_RET_ERR_AD_OVERFLOW if the write operation exceed the */
/*               cell size                                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Cell handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  Size              | x |   |   | Data buffer size                       */
/*--------------------+---+---+---+----------------------------------------*/
/*  Data              | x |   |   | Data buffer                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adWrite ( u32 Handle, u32 Size, void * Data );



/***************************************************************************/
/*  Function   : adl_adInfo                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Gets informations from cell                               */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle was not subscribed  */
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*               ADL_RET_ERR_BAD_STATE if the cell is a not finalised      */
/*                                                      undefined size one */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Cell handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/*  Info              |   | x |   | Cell informations                      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adInfo ( u32 Handle, adl_adInfo_t * Info );



/***************************************************************************/
/*  Function   : adl_adGetState                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Gets A&D volume state                                     */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_AD_RET_ERR_NOT_AVAILABLE if A&D space is not available*/
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  State             |   | x |   | Volume informations                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adGetState ( adl_adState_t * State );



/***************************************************************************/
/*  Function   : adl_adFinalise                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Finalise the provided cell                                */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle was not subscribed  */
/*               ADL_RET_ERR_BAD_STATE if the cell is finalised            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Cell handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adFinalise ( u32 Handle );



/***************************************************************************/
/*  Function   : adl_adDelete                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Delete the provided cell                                  */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle was not subscribed  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Cell handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adDelete ( u32 Handle );



/***************************************************************************/
/*  Function   : adl_adInstall                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Install the provided cell content                         */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_UNKNOWN_HDL if the handle was not subscribed  */
/*               ADL_RET_ERR_BAD_STATE if the cell is not finalised        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handle            | x |   |   | Cell handle                            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adInstall ( u32 Handle );



/***************************************************************************/
/*  Function   : adl_adRecompact                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Launch the recompaction process                           */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_RET_ERR_BAD_STATE if there is a not finalized cell    */
/*                            or if a recompact process is already running */
/*               ADL_AD_RET_ERR_NOT_AVAILABLE if A&D space is not available*/
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Handler           | x |   |   | Recompaction handler                   */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adRecompact ( adl_adRecompactHandler_f Handler );



/***************************************************************************/
/*  Function   : adl_adGetCellList                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Gets A&D volume current cell List                         */
/*               (to be released by the application)                       */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_AD_RET_ERR_NOT_AVAILABLE if A&D space is not available*/
/*               ADL_RET_ERR_PARAM on parameter error                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  State             |   | x |   | Volume informations                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adGetCellList ( wm_lst_t * CellList );



/***************************************************************************/
/*  Function   : adl_adFormat                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Reinitialize the whole A&D storage volume                 */
/*               WARNING : erases all the A&D cells                        */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ADL_AD_RET_ERR_NOT_AVAILABLE if A&D space is not available*/
/*               ADL_RET_ERR_BAD_STATE if there is at least one currently  */
/*                                     subscribed cell                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s32 adl_adFormat ( void );





/*{{SHUT_OUT_BODY_END<<adl_ad.c>>}}*/


#endif // __ADL_AD_H__
