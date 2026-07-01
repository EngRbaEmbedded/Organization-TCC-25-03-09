/********************************************************************************************/
/*  draw.h   -  Copyright Wavecom S.A. (c) 2002                                             */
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
/*  File       : draw.h                                                    */
/*-------------------------------------------------------------------------*/
/*  Object     : LCD utility functions header                              */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Draw\itf\draw.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __DRAW_H__
#define __DRAW_H__                                                        

/* ------------------------------------------------------------------- */
/*                              Constants                              */
/* ------------------------------------------------------------------- */

/* ***************** */
/* Sprites Constants */
/* ***************** */

#define DRW_ID_ERROR    0xFF



/* ************ */
/* Trace Levels */
/* ************ */

extern u8 drw_TraceLevel;



/* ------ */
/* Macros */
/* ------ */

#define INT_ABS(_X_)    ( _X_ >= 0 ? _X_ : -_X_ )



/* ------------------------------------------------------------------- */
/*                             Prototypes                              */
/* ------------------------------------------------------------------- */

/* Create and draw sprite first position */
u8 drw_CreateSprite( ascii * sSprite, u8 iXInit, u8 iYInit );

/* Move sprite with offsets */
bool drw_MoveSprite( u8 iSpriteID, s8 XOffset, s8 YOffset );

/* Move sprite with position */
bool drw_MoveSpriteTo( u8 iSpriteID, u8 iXInit, u8 iYInit );

/* Get sprite current position */
void drw_GetSpritePos( u16 iSpriteID, u8 *iCurrentX, u8 *iCurrentY );

/* Get sprite dimensions */
void drw_GetSpriteDim( u8 iSpriteID, u8 *iWidth, u8 *iHeight );

/* Hide required sprite from screen */
void drw_HideSprite( u8 iSpriteID );

/* Refresh sprite on screen */
void drw_RefreshSprite ( u8 iSpriteID );

/* Delete all sprites */
void drw_DeleteAllSprites ( void );


#endif /* __DRAW_H__ */

