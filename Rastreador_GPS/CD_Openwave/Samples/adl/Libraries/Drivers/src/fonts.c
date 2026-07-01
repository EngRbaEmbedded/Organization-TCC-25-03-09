/********************************************************************************************/
/*  fonts.c   -  Copyright Wavecom S.A. (c) 2002                                            */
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
/*  File       : fonts.c                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Fonts definition                                          */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\src\fonts.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* includes */
/* -------- */

#include "adl_global.h"
#include "fonts.h"


/* ----- */
/* types */
/* ----- */

typedef struct
{
    ascii   character;
    u8      picture [ FONT_CHAR_WIDTH ];
} font_Char_t;


/* --------- */
/* constants */
/* --------- */

const font_Char_t font_CharTable [ FONT_CHAR_LAST ] =
{
{   '0',    { 0x3E, 0x7F, 0x41, 0x41, 0x7F, 0x3E }  },
{   '1',    { 0x04, 0x06, 0x7F, 0x7F, 0x00, 0x00 }  },
{   '2',    { 0x42, 0x63, 0x71, 0x59, 0x4F, 0x46 }  },
{   '3',    { 0x22, 0x63, 0x49, 0x49, 0x7F, 0x36 }  },
{   '4',    { 0x18, 0x14, 0x12, 0x7F, 0x7F, 0x10 }  },
{   '5',    { 0x4F, 0x4F, 0x49, 0x49, 0x79, 0x30 }  },
{   '6',    { 0x3E, 0x7F, 0x49, 0x49, 0x79, 0x30 }  },
{   '7',    { 0x01, 0x01, 0x71, 0x7D, 0x0F, 0x03 }  },
{   '8',    { 0x36, 0x7F, 0x49, 0x49, 0x7F, 0x36 }  },
{   '9',    { 0x0E, 0x5F, 0x51, 0x51, 0x7F, 0x3E }  },
{   ':',    { 0x00, 0x00, 0x36, 0x36, 0x00, 0x00 }  },
{   '/',    { 0x00, 0x60, 0x38, 0x0E, 0x03, 0x00 }  }
};


/* --------- */
/* functions */
/* --------- */


/***************************************************************************/
/*  Function   : font_GetPicture                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Get character picture                                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  character         | x |   |   | Character to convert                   */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
u8 * font_GetPicture( ascii character )
{
    u8 i;
    
    /* Get font picture */
    for ( i = 0 ; i < FONT_CHAR_LAST ; i++ )
    {
        if ( font_CharTable[ i ].character == character )
        {
            return ( u8 * ) ( font_CharTable[ i ].picture );
        }
    }
    
    /* Unknown character */
    return NULL;
}

