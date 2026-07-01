/********************************************************************************************/
/*  fonts.h   -  Copyright Wavecom S.A. (c) 2002                                            */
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
/* File    :   fonts.h                                                      */
/*                                                                          */
/* Scope   :   Fonts definitions and functions                              */
/*                                                                          */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\itf\fonts.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __FONTS_H__
#define __FONTS_H__


/*************/
/* Constants */
/*************/

/* Font characters constants */
enum
{
    FONT_CHAR_0,
    FONT_CHAR_1,
    FONT_CHAR_2,
    FONT_CHAR_3,
    FONT_CHAR_4,
    FONT_CHAR_5,
    FONT_CHAR_6,
    FONT_CHAR_7,
    FONT_CHAR_8,
    FONT_CHAR_9,
    FONT_CHAR_POINTS,
    FONT_CHAR_SLASH,
    
    FONT_CHAR_LAST
};

/* Font widths */
#define FONT_CHAR_WIDTH     6
#define FONT_SPACE_WIDTH    2
#define FONT_CHR_AND_SP_W   ( FONT_SPACE_WIDTH + FONT_CHAR_WIDTH )


/**************/
/* Prototypes */
/**************/

/* Get character picture */
u8 * font_GetPicture ( ascii character );



#endif // __FONTS_H__

