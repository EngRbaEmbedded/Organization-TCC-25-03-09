/********************************************************************************************/
/*  adl_memory.h   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/* File    :   adl_memory.h                                                 */
/*                                                                          */
/* Scope   :   Memory management functions                                  */
/*                                                                          */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_memory.c>>}}*/

/*       adl_memGet ()                                                      */
/*       _adl_memRelease ()                                                 */

/*{{SHUT_OUT_HEAD_END<<adl_memory.c>>}}*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-mmi\adk\itf\adl_memory.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  25.08.04 | DPO    | 1.2            | * Automatic prototype update       
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_MEMORY_H__
#define __ADL_MEMORY_H__

// Memory release macro
#define adl_memRelease(_p_) _adl_memRelease( ( void ** ) &_p_ )

/**************/
/* Prototypes */
/**************/

/*{{SHUT_OUT_BODY_BEGIN<<adl_memory.c>>}}*/


/***************************************************************************/
/*  Function   : adl_memGet                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Get memory of the requested size                          */
/*                                                                         */
/*  Return     : pointer to memory allocated, NULL if error                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Size              | x |   |   | Memory size to get                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

void * adl_memGet( u16 Size );



/***************************************************************************/
/*  Function   : _adl_memRelease                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Release requested pointer, and set it to NULL             */
/*                                                                         */
/*  Return     : TRUE if OK, FALSE otherwise                               */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Ptr               | x |   |   |  pointer to release                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

bool _adl_memRelease( void ** Ptr );





/*{{SHUT_OUT_BODY_END<<adl_memory.c>>}}*/



#endif // __ADL_MEMORY_H__

