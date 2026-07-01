/********************************************************************************************/
/*  draw.c   -  Copyright Wavecom S.A. (c) 2002                                             */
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
/*  File       : draw.c                                                    */
/*-------------------------------------------------------------------------*/
/*  Object     : Sprites handling library main file                        */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Draw\src\draw.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.2            | * New API to delete all sprites    
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.1            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* includes */
/* -------- */

#include "adl_global.h"
#include "drv_global.h"
#include "draw.h"

/* ----- */
/* Types */
/* ----- */
typedef struct
{
    ascii   * s_FirstPart;
    ascii   * s_SecondPart;
    u8      i_X;
    u8      i_Y;
    u8      i_LastX;
    u8      i_LastY;
    u8      i_Width;
    u8      i_Height;
} drw_SpriteElement_t;

/* ---------- */
/* Prototypes */
/* ---------- */
void drw_DeleteListElement ( void * Item );

/* --------- */
/* Variables */
/* --------- */

/* Sprite List */
wm_lst_t    drw_SpriteList = NULL;

/* Sprite List Function table */
wm_lstTable_t drw_SpriteListTable =
{
    ( void * ) NULL,
    drw_DeleteListElement
};




/* Delete Item Callback */
void drw_DeleteListElement ( void * Item )
{
    drw_SpriteElement_t * drwItem = ( drw_SpriteElement_t * ) Item;
    if ( drwItem->s_FirstPart )
    {
        /* Release First Sprite part */
        adl_memRelease ( drwItem->s_FirstPart );
    }
    if ( drwItem->s_SecondPart )
    {
        /* Release Second Sprite part */
        adl_memRelease ( drwItem->s_SecondPart );
    }
    /* Release Sprite element */
    adl_memRelease ( drwItem );
}



/****************************************************************************/
/*  Function   : drw_ModifySprite                                           */
/*--------------------------------------------------------------------------*/
/*  Object     : Modify the two parts of one sprite                         */
/*                                                                          */
/*  Return     : FALSE on error                                             */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  CurrentSprite     | X |   |   | Sprite                                  */
/*--------------------+---+---+---+-----------------------------------------*/
/*  YOffset           | X |   |   | Offset                                  */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
bool drw_ModifySprite( drw_SpriteElement_t * CurrentSprite, s8 YOffset )
{
    u8      iSptLen = CurrentSprite->i_Width * 2,
            iHexaCharFirst,
            iHexaCharSecond,
            iHexaCharTmp,
            j;
    u16     i;
    ascii   sHexaCharFirst[ 3 ],
            sHexaCharSecond[ 3 ],
            * sTmpSprite,
            cTmp;
    bool    bBitsInFirstPart  = FALSE,
            bBitsInSecondPart = FALSE,
            bBitsInTmpPart    = FALSE;
            
    if ( INT_ABS ( YOffset ) > CurrentSprite->i_Height )
    {
        /* Error, can not move sprite with these parameters */
        return FALSE;
    }
    
    if ( !YOffset )
    {
        /* Nothing to modify */
        return TRUE;
    }
    
    /* Modify sprites */

    sHexaCharFirst  [ 2 ] = 0;
    sHexaCharSecond [ 2 ] = 0;
    sTmpSprite = ( ascii * ) adl_memGet ( ( u16 ) ( iSptLen + 1 ) );
    
    if ( !CurrentSprite->s_SecondPart )
    {
        /* Sprite was drawn only with CurrentSprite->s_FirstPart,
           allow memory for CurrentSprite->s_SecondPart */
        if ( YOffset > 0 )
        {
            CurrentSprite->s_SecondPart = ( ascii * ) adl_memGet ( ( u16 ) ( iSptLen + 1 ) );
            for ( i = 0 ; i < iSptLen ; CurrentSprite->s_SecondPart [ i++ ] = '0' );
            CurrentSprite->s_SecondPart [ i ] = 0;
        }
        else
        {
            CurrentSprite->s_SecondPart = CurrentSprite->s_FirstPart;
            CurrentSprite->s_FirstPart = ( ascii * ) adl_memGet ( ( u16 ) ( iSptLen + 1 ) );
            for ( i = 0 ; i < iSptLen ; CurrentSprite->s_FirstPart [ i++ ] = '0' );
            CurrentSprite->s_FirstPart [ i ] = 0;
        }
    }
        
    /* Reformat sprites with this offset */
    for ( i = 0 ; i < iSptLen ; i += 2 )
    {
        iHexaCharFirst  = wm_hexatoi ( wm_memcpy ( sHexaCharFirst,  CurrentSprite->s_FirstPart  + i, 2 ), 2 );
        iHexaCharSecond = wm_hexatoi ( wm_memcpy ( sHexaCharSecond, CurrentSprite->s_SecondPart + i, 2 ), 2 );
        iHexaCharTmp    = 0;
        
        if ( YOffset > 0 )
        {
            for ( j = 1 ; j <= YOffset ; j++ )
            {
                iHexaCharTmp    = ( u8 ) ( ( iHexaCharTmp    << 1 ) | ( iHexaCharSecond & 0x80 ? 0x01 : 0 ) );
                iHexaCharSecond = ( u8 ) ( ( iHexaCharSecond << 1 ) | ( iHexaCharFirst  & 0x80 ? 0x01 : 0 ) );
                iHexaCharFirst  = ( u8 )   ( iHexaCharFirst  << 1 );
            }
        }
        else
        {
            for ( j = 1 ; j <= -YOffset ; j++ )
            {
                iHexaCharTmp    = ( u8 ) ( ( iHexaCharTmp    >> 1 ) | ( iHexaCharFirst  & 0x01 ? 0x80 : 0 ) );
                iHexaCharFirst  = ( u8 ) ( ( iHexaCharFirst  >> 1 ) | ( iHexaCharSecond & 0x01 ? 0x80 : 0 ) );
                iHexaCharSecond = ( u8 )   ( iHexaCharSecond >> 1 );
            }
        }
        
        bBitsInFirstPart  |= iHexaCharFirst;
        bBitsInSecondPart |= iHexaCharSecond;
        bBitsInTmpPart    |= iHexaCharTmp;
        
        cTmp = CurrentSprite->s_FirstPart [ i + 2 ];
        wm_itohexa ( CurrentSprite->s_FirstPart  + i, iHexaCharFirst , 2 );
        CurrentSprite->s_FirstPart[ i + 2 ] = cTmp;
        cTmp = CurrentSprite->s_SecondPart[ i + 2 ];
        wm_itohexa ( CurrentSprite->s_SecondPart + i, iHexaCharSecond, 2 );
        CurrentSprite->s_SecondPart[ i + 2 ] = cTmp;
        wm_itohexa ( sTmpSprite + i       , iHexaCharTmp   , 2 );
    }
    
    CurrentSprite->s_FirstPart  [ iSptLen ] = 0;
    CurrentSprite->s_SecondPart [ iSptLen ] = 0;
    sTmpSprite        [ iSptLen ] = 0;
    
    if ( !bBitsInTmpPart )
    {
        /* No bits in temporary buffer */
        adl_memRelease ( sTmpSprite );
    
        if ( !bBitsInSecondPart )
        {
            /* First part filled with sprite */
            adl_memRelease ( CurrentSprite->s_SecondPart );
        }
        else if ( !bBitsInFirstPart )
        {
            /* Second part filled with sprite */
            adl_memRelease ( CurrentSprite->s_FirstPart );
            CurrentSprite->s_FirstPart = CurrentSprite->s_SecondPart;
            CurrentSprite->s_SecondPart = NULL;
        }
    }
    else
    {
        if ( YOffset > 0 )
        {
            /* Set pointers on right buffers */
            adl_memRelease ( CurrentSprite->s_FirstPart );
            CurrentSprite->s_FirstPart  = CurrentSprite->s_SecondPart;
            CurrentSprite->s_SecondPart = sTmpSprite;
        }
        else
        {
            /* Set pointers on right buffers */
            adl_memRelease ( CurrentSprite->s_SecondPart );
            CurrentSprite->s_SecondPart = CurrentSprite->s_FirstPart;
            CurrentSprite->s_FirstPart  = sTmpSprite;
        }
    }

    return TRUE;
}



/****************************************************************************/
/*  Function   : drw_PrintSprite                                            */
/*--------------------------------------------------------------------------*/
/*  Object     : Print a sprite on SPI LCD                                  */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  CurrentSprite     | X |   |   | Sprite To Print                         */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
bool drw_PrintSprite( drw_SpriteElement_t * CurrentSprite )
{
    u16     iNbCols;
    u8      i;
    ascii   * sDatas = CurrentSprite->s_FirstPart;
    
    drv_Write_LCD_SPI_KS0719_t * pWriteBuffer;
    
    u16     CurRow = CurrentSprite->i_Y / CurrentSprite->i_Height;
    u16     CurCol = CurrentSprite->i_X > 0 ? CurrentSprite->i_X : 0;
    
    for ( i = 0 ; ++i <= 2 ; sDatas = CurrentSprite->s_SecondPart )
    {
        if ( !sDatas )
        {
            /* Second part NULL */
            return TRUE;
        }
        
        iNbCols = CurrentSprite->i_Width;
        TRACE (( drw_TraceLevel, "LCD Print (Nb columns : %d)", iNbCols ));
        TRACE (( drw_TraceLevel, "col : %d ; row : %d", CurCol, CurRow ));
        
        if ( ( CurRow > ( KS0719_NB_ROWS / 8 ) )
          || ( iNbCols > KS0719_NB_COLS )
          || ( CurCol >= KS0719_NB_COLS ) )
        {
            /* Bad LCD location */
            TRACE (( drw_TraceLevel, "Bad LCD Parameters to print : %d %d %d", CurRow, CurCol, iNbCols ));
            TRACE (( drw_TraceLevel, "Max LCD Rows and Cols : %d %d", ( KS0719_NB_ROWS / 8 ), KS0719_NB_COLS ));
            return FALSE;
        }
        
        /* Build Write Buffer */
        pWriteBuffer = adl_memGet ( ( u16 ) ( sizeof ( drv_Write_LCD_SPI_KS0719_t ) + iNbCols ) );
        pWriteBuffer->XPos = ( u8 ) CurCol;
        pWriteBuffer->YPos = ( u8 ) CurRow;
        pWriteBuffer->Options = 0;
        pWriteBuffer->DataLen = iNbCols;
        wm_hexatoibuf ( pWriteBuffer->Data, sDatas );
        
        /* Write on LCD */
        drv_Write ( DRV_LCD_SPI_KS0719, ( drv_Write_t * ) pWriteBuffer );
        adl_memRelease ( pWriteBuffer );
        
        /* Next Row */
        CurRow++;
    }
    
    return TRUE;
}



/* Pixel zone erasing function */
void drw_EraseScreen ( u8 XPos, u8 YPos, u8 Width, u8 NbLines )
{
    /* Build WriteBuffer */
    drv_Write_LCD_SPI_KS0719_t * WriteBuffer = adl_memGet ( ( u16 ) ( sizeof ( drv_Write_LCD_SPI_KS0719_t ) + Width * NbLines ) );
    
    WriteBuffer->XPos = XPos;
    WriteBuffer->YPos = YPos;
    WriteBuffer->Options = LCD_SPI_GR_WIDTH | Width;
    WriteBuffer->DataLen = Width * NbLines;
    wm_memset ( ( ascii * ) WriteBuffer->Data, 0, WriteBuffer->DataLen );
    
    /* Erase Screen */
    drv_Write ( DRV_LCD_SPI_KS0719, ( drv_Write_t * ) WriteBuffer );
    adl_memRelease ( WriteBuffer );
}



/****************************************************************************/
/*  Function   : drw_CleanSprite                                            */
/*--------------------------------------------------------------------------*/
/*  Object     : Erasing sprite remaining pixels                            */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  CurrentSprite     | X |   |   | Sprite to clean-up                      */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
bool drw_CleanSprite( drw_SpriteElement_t * CurrentSprite )
{
    s8      XOffset = CurrentSprite->i_X - CurrentSprite->i_LastX,
            YOffset = CurrentSprite->i_Y - CurrentSprite->i_LastY;
    u8      CurrentRow  = CurrentSprite->i_Y / CurrentSprite->i_Height,
            PreviousRow = CurrentSprite->i_LastY / CurrentSprite->i_Height;
    bool    CurrentInTwoLines  = CurrentSprite->i_Y % CurrentSprite->i_Height,
            PreviousInTwoLines = CurrentSprite->i_LastY % CurrentSprite->i_Height;
    
    /* Check remaining pixels existence */
    if ( !XOffset
      && ( !YOffset
        || ( ( YOffset < 0 ) && ( CurrentRow == PreviousRow - 1 ) && CurrentInTwoLines && !PreviousInTwoLines )
        || ( ( YOffset < 0 ) && ( CurrentRow == PreviousRow     ) && CurrentInTwoLines && PreviousInTwoLines  )
        || ( ( YOffset > 0 ) && ( CurrentRow == PreviousRow     ) && CurrentInTwoLines /*&& !PreviousInTwoLines*/ ) ) )
    {
        return FALSE;
    }
    
    if ( !XOffset )
    {
        /* Nothing to Erase on left or right */
        if ( YOffset < 0 )
        {
            /* Erase line just under current sprite, on sprite width */
            drw_EraseScreen ( CurrentSprite->i_X,
                              ( u8 ) ( CurrentRow + 1 + ( CurrentInTwoLines ? 1 : 0 ) ),
                              CurrentSprite->i_Width,
                              1 );
        }
        else
        {
            /* Erase line just over current sprite, on sprite width */
            drw_EraseScreen ( CurrentSprite->i_X,
                              ( u8 ) ( CurrentRow - 1 ),
                              CurrentSprite->i_Width,
                              1 );
        }
        return TRUE;
    }
    
    else if ( !YOffset )
    {
        /* Nothing to Erase up or down */
        u8  iTmplLen = XOffset < 0 ? -XOffset : XOffset,
            CurCol;
        
        if ( XOffset < 0 )
        {
            /* Erase just on right of sprite */
            CurCol = CurrentSprite->i_X + CurrentSprite->i_Width;
        }
        else
        {
            /* Erase just on left of sprite */
            CurCol = CurrentSprite->i_X - XOffset;
        }
        
        /* Erase on current sprite line(s) */
        drw_EraseScreen ( CurCol,
                          CurrentRow,
                          iTmplLen,
                          ( u8 ) ( !CurrentSprite->s_SecondPart ? 1 : 2 ) );
        
        return TRUE;
    }
    
    else
    {
        u8  iTmplLen = XOffset < 0 ? -XOffset : XOffset;
        u8  CurRow = 0xFF, CurCol;
        
        /* The cursor moved on X and Y axis */
        
        /* Erase sprite on left or right */
        
        if ( CurrentInTwoLines || PreviousInTwoLines )
        {
            /* Something to erase on left or right of current cursor */
            
            if ( YOffset < 0 )
            {
                /* Erase on previous sprite row = current one, or just under */
                CurRow = CurrentRow + ( PreviousRow != CurrentRow ? 1 : 0 );
            }
            else
            {
                /* Erase on previous sprite row */
                CurRow = PreviousRow + ( PreviousInTwoLines ? 1 : 0 );
            }
            
            if ( XOffset < 0 )
            {
                /* Erase on current sprite right */
                CurCol = CurrentSprite->i_X + CurrentSprite->i_Width;
            }
            else
            {
                /* Erase on current sprite left */
                CurCol = CurrentSprite->i_X - XOffset;
            }
            
            /* Erase */
            drw_EraseScreen ( CurCol, CurRow, iTmplLen, 1 );
        }
        
        if ( YOffset < 0 )
        {
            /* Up */
            
            if ( ( ( CurrentRow == PreviousRow - 1 ) && CurrentInTwoLines && !PreviousInTwoLines )
              || ( ( CurrentRow == PreviousRow     ) && CurrentInTwoLines && PreviousInTwoLines  ) )
            {
                /* Nothing to erase down */
                if ( PreviousInTwoLines )
                {
                    /* Erase the line under the previously erased one */
                    drw_EraseScreen ( CurCol, ( u8 ) ( CurRow + 1 ), iTmplLen, 1 );
                }
                return TRUE;
            }
            else
            {
                /* Something to erase down */
                
                /* Test if somathing was already erased */
                if ( CurRow != 0xFF )
                {
                    /* Something was already erased : just increment CurRow */
                    CurRow++;
                }
                else
                {
                    /* Nothing erased yet, just erase previous row */
                    CurRow = PreviousRow;
                }
                
                /* Erase the previous line on sprite width */
                drw_EraseScreen ( ( u8 ) ( CurrentSprite->i_X - XOffset ),
                                  CurRow,
                                  CurrentSprite->i_Width,
                                  1 );
                return TRUE;
            }
        }
        else
        {
            /* Down */
            
            if ( ( CurrentRow == PreviousRow ) && CurrentInTwoLines )
            {
                /* Nothing to erase up */
                if ( PreviousInTwoLines )
                {
                    /* Erase the line over the previously erased one */
                    drw_EraseScreen ( CurCol, ( u8 ) ( CurRow - 1 ), iTmplLen, 1 );
                }
                return TRUE;
            }
            else
            {
                /* Something to erase down */
                
                /* Erase the previous line on sprite width */
                drw_EraseScreen ( ( u8 ) ( CurrentSprite->i_X - XOffset ),
                                  PreviousRow,
                                  CurrentSprite->i_Width,
                                  1 );
                
                return TRUE;
            }
        }
    }
    
    return FALSE;
}



/****************************************************************************/
/*  Function   : drw_MoveSprite                                             */
/*--------------------------------------------------------------------------*/
/*  Object     : Move sprite with offsets                                   */
/*                                                                          */
/*  Return     : FALSE on error                                             */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iSpriteID         | X |   |   | Sprite ID                               */
/*--------------------+---+---+---+-----------------------------------------*/
/*  XOffset           | X |   |   | X Offset to move                        */
/*--------------------+---+---+---+-----------------------------------------*/
/*  YOffset           | X |   |   | Y Offset to move                        */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
bool drw_MoveSprite( u8 iSpriteID, s8 XOffset, s8 YOffset )
{
    drw_SpriteElement_t * CurrentSprite;
    
    if ( ( ( CurrentSprite = wm_lstGetItem ( drw_SpriteList, iSpriteID ) ) == NULL )
      || ( INT_ABS ( XOffset ) > CurrentSprite->i_Width )
      || ( INT_ABS ( YOffset ) > CurrentSprite->i_Height ) )
    {
        /* Error, can not move sprite with these parameters */
        return FALSE;
    }
    
    CurrentSprite->i_LastX = CurrentSprite->i_X;
    CurrentSprite->i_LastY = CurrentSprite->i_Y;
    
    TRACE (( drw_TraceLevel, "Sprite old position : %d ; %d", CurrentSprite->i_LastX, CurrentSprite->i_LastY ));
    
    if ( YOffset > 0 )
    {
        /* Move Sprite Down */
        if ( YOffset <= ( KS0719_NB_ROWS - CurrentSprite->i_Y - CurrentSprite->i_Height ) )
        {
            CurrentSprite->i_Y += YOffset;
        }
        else
        {
            YOffset = ( KS0719_NB_ROWS - CurrentSprite->i_Y - CurrentSprite->i_Height );
            CurrentSprite->i_Y = KS0719_NB_ROWS - CurrentSprite->i_Height;
        }
    }
    else if ( YOffset < 0 )
    {
        /* Move Sprite Up */
        if ( INT_ABS ( -YOffset ) <= CurrentSprite->i_Y )
        {
            CurrentSprite->i_Y += YOffset;
        }
        else
        {
            YOffset = - CurrentSprite->i_Y;
            CurrentSprite->i_Y = 0;
        }
    }
    
    if ( XOffset < 0 ) 
    {
        /* Move Sprite Left */
        if ( INT_ABS ( -XOffset ) <= CurrentSprite->i_X )
        {
            CurrentSprite->i_X += XOffset;
        }
        else
        {
            CurrentSprite->i_X = 0;
            XOffset = - CurrentSprite->i_X;
        }
    }
    else if ( XOffset > 0 ) 
    {
        /* Move Sprite Right */
        if ( XOffset <= ( KS0719_NB_COLS - CurrentSprite->i_X - CurrentSprite->i_Width ) )
        {
            CurrentSprite->i_X += XOffset;
        }
        else
        {
            CurrentSprite->i_X = KS0719_NB_COLS - CurrentSprite->i_Width;
            XOffset = KS0719_NB_COLS - CurrentSprite->i_X - CurrentSprite->i_Width;
        }
    }
    
    TRACE (( drw_TraceLevel, "Sprite new position : %d ; %d", CurrentSprite->i_X, CurrentSprite->i_Y ));
    
    if ( YOffset && ( CurrentSprite->i_LastY != CurrentSprite->i_Y ) )
    {
        /* Modify sprites */
        drw_ModifySprite ( CurrentSprite, YOffset );
    }
    
    /* Print sprite */
    drw_PrintSprite ( CurrentSprite );

    /* Clean sprite */
    drw_CleanSprite ( CurrentSprite );
    
    return TRUE;
}



/****************************************************************************/
/*  Function   : drw_CreateSprite                                           */
/*--------------------------------------------------------------------------*/
/*  Object     : Create Sprite and add it to Sprites table                  */
/*                                                                          */
/*  Return     : New sprite ID                                              */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  sSprite           | X |   |   | Sprite template : first part            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iXInit            | X |   |   | Sprite first X position                 */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iYInit            | X |   |   | Sprite first Y position                 */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
u8 drw_CreateSprite( ascii * sSprite, u8 iXInit, u8 iYInit )
{
    u8  iNewID,
        iLen;
        
    drw_SpriteElement_t * ElemToAdd;
    
    /* Check parameters */
    if ( !sSprite                                               // No sprite template
      || ( sSprite  && !( iLen = wm_strlen ( sSprite  ) / 2 ) ) // Bad 1st Len
      || ( iXInit > KS0719_NB_COLS - iLen )                     // Bad XPos
      || ( iYInit > KS0719_NB_ROWS - 8 ) )                      // Bad YPos
    {
        return DRW_ID_ERROR;
    }
    
    /* Create List if needed */
    if ( !drw_SpriteList )
    {
        drw_SpriteList = wm_lstCreate ( WM_LIST_NONE, &drw_SpriteListTable );
    }
    
    /* Init Sprite Datas */
    
    ElemToAdd = ( drw_SpriteElement_t * ) adl_memGet ( sizeof ( drw_SpriteElement_t ) );
    
    ElemToAdd->s_FirstPart = ( ascii * ) adl_memGet ( ( u16 ) ( iLen * 2 + 1 ) );
    wm_strcpy ( ElemToAdd->s_FirstPart, sSprite );
    
    ElemToAdd->s_SecondPart = NULL;
    
    ElemToAdd->i_X = iXInit;
    ElemToAdd->i_Y = iYInit;
    
    ElemToAdd->i_LastX = ElemToAdd->i_X;
    ElemToAdd->i_LastY = ElemToAdd->i_Y;
    
    ElemToAdd->i_Width  = iLen;
    ElemToAdd->i_Height = 8;
    
    /* Add Sprite to list */
    iNewID = ( u8 ) wm_lstAddItem ( drw_SpriteList, ElemToAdd );
    
    /* Draw Sprite on first location */
    drw_MoveSprite ( iNewID, 0, 0 );
    
    return iNewID;
}



/****************************************************************************/
/*  Function   : drw_GetSpritePos                                           */
/*--------------------------------------------------------------------------*/
/*  Object     : Get sprite current position                                */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iSpriteID         | X |   |   | Sprite ID                               */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iCurrentX         |   | X |   | Sprite current X position               */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iCurrentY         |   | X |   | Sprite current Y position               */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
void drw_GetSpritePos( u16 iSpriteID, u8 *iCurrentX, u8 *iCurrentY )
{
    drw_SpriteElement_t * CurrentSprite = wm_lstGetItem ( drw_SpriteList, iSpriteID );
    if ( !CurrentSprite )
    {
        *iCurrentX = 0xFF;
        *iCurrentY = 0xFF;
    }
    else
    {
        *iCurrentX = CurrentSprite->i_X;
        *iCurrentY = CurrentSprite->i_Y;
    }
}



/****************************************************************************/
/*  Function   : drw_GetSpriteDim                                           */
/*--------------------------------------------------------------------------*/
/*  Object     : Get sprite dimensions                                      */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iSpriteID         | X |   |   | Sprite ID                               */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iWidth            |   | X |   | Sprite width                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iHeight           |   | X |   | Sprite height                           */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
void drw_GetSpriteDim( u8 iSpriteID, u8 *iWidth, u8 *iHeight )
{
    drw_SpriteElement_t * CurrentSprite = wm_lstGetItem ( drw_SpriteList, iSpriteID );
    if ( !CurrentSprite )
    {
        *iWidth  = 0xFF;
        *iHeight = 0xFF;
    }
    else
    {
        *iWidth  = CurrentSprite->i_Width;
        *iHeight = CurrentSprite->i_Height;
    }
}



/* Hide required sprite from screen */
void drw_HideSprite( u8 iSpriteID )
{
    drw_SpriteElement_t * CurrentSprite = wm_lstGetItem ( drw_SpriteList, iSpriteID );
    if ( CurrentSprite )
    {
        drw_EraseScreen ( CurrentSprite->i_X,
                          ( u8 ) ( CurrentSprite->i_Y / 8 ),
                          CurrentSprite->i_Width,
                          ( u8 ) ( CurrentSprite->s_SecondPart ? 2 : 1 ) );
    }
}



/* Refresh sprite on screen */
void drw_RefreshSprite ( u8 iSpriteID )
{
    drw_SpriteElement_t * CurrentSprite = wm_lstGetItem ( drw_SpriteList, iSpriteID );
    if ( CurrentSprite )
    {
        /* Just Print Sprite */
        drw_PrintSprite ( CurrentSprite );
    }
}



/****************************************************************************/
/*  Function   : drw_MoveSpriteTo                                           */
/*--------------------------------------------------------------------------*/
/*  Object     : Move sprite with positions                                 */
/*                                                                          */
/*  Return     : FALSE on error                                             */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iSpriteID         | X |   |   | Sprite ID                               */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iXInit            | X |   |   | New X position                          */
/*--------------------+---+---+---+-----------------------------------------*/
/*  iYInit            | X |   |   | New Y position                          */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
bool drw_MoveSpriteTo( u8 iSpriteID, u8 iXInit, u8 iYInit )
{
    drw_SpriteElement_t * CurrentSprite = wm_lstGetItem ( drw_SpriteList, iSpriteID );
    
    if ( !CurrentSprite
      || ( iXInit > KS0719_NB_COLS - CurrentSprite->i_Width  )    // Bad XPos
      || ( iYInit > KS0719_NB_ROWS - CurrentSprite->i_Height ) )  // Bad YPos
    {
        /* Error, can not move sprite with these parameters */
        return FALSE;
    }
    
    /* Erase Sprite from its current position */
    drw_HideSprite ( iSpriteID );
    
    /* Modify Sprite */
    drw_ModifySprite ( CurrentSprite,
                       ( s8 ) ( ( iYInit % CurrentSprite->i_Height )
                              - ( CurrentSprite->i_Y % CurrentSprite->i_Height ) ) );
                                 
    /* Update positions */
    CurrentSprite->i_X = CurrentSprite->i_LastX = iXInit;
    CurrentSprite->i_Y = CurrentSprite->i_LastY = iYInit;
    
    /* Redraw Sprite */
    drw_PrintSprite ( CurrentSprite );
    
    return TRUE;
}



/****************************************************************************/
/*  Function   : drw_DeleteAllSprites                                       */
/*--------------------------------------------------------------------------*/
/*  Object     : Delete all sprites                                         */
/*                                                                          */
/*  Return     : VOID                                                       */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
void drw_DeleteAllSprites ( void )
{
    // Destroy sprite list
    wm_lstDestroy ( drw_SpriteList );
    drw_SpriteList = NULL;
}
