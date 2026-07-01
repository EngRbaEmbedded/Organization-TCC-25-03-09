/********************************************************************************************/
/*  LCD_Game.c   -  Copyright Wavecom S.A. (c) 2001                                         */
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
/*  File       : LCD_Game.c                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\LCD_Game\src\lcd_game.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.5            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.4            | * New Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  27.01.04 | DPO    | 1.3            | * Update for Q2400 product         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.2            | * Use Multi-App process * New Flash
 *           |        |                |  API                               
 * ----------+--------+----------------+-------------------------------------
 *  10.04.03 | dpo    | 1.1            | * Set RS gpio according to product 
 *           |        |                | type                               
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* includes */
/* -------- */

#include "adl_global.h"
#include "drv_global.h"
#include "keyboard.h"
#include "draw.h"
#include "multi_app.h"



/* --------- */
/* Constants */
/* --------- */

#define X_STEP  4   /* Default X step for cursor move */
#define Y_STEP  4   /* Default Y step for cursor move */

#define BALL_SPRITE     "3C7EFFFFFFFF7E3C"
#define BAR_SPRITE      "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"
#define BRICK_SPRITE    "E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0E0"

#define BALL_X_INIT ( u8 ) ( ( KS0719_NB_COLS - ( wm_strlen ( BALL_SPRITE ) / 2 ) ) / 2 )
#define BALL_Y_INIT ( u8 ) ( 11 * 8 )

#define BAR_X_INIT  ( u8 ) ( ( KS0719_NB_COLS - ( wm_strlen ( BAR_SPRITE  ) / 2 ) ) / 2 )
#define BAR_Y_INIT  ( u8 ) ( 12 * 8 )

#define MAX_X_BRICKS        4
#define MAX_Y_BRICKS        6
#define BRICK_SPACE_WIDTH   8
#define BRICK_WIDTH         24
#define BRICK_TOTAL_WIDTH   ( ( ( BRICK_SPACE_WIDTH + BRICK_WIDTH ) * MAX_X_BRICKS ) - BRICK_SPACE_WIDTH )
#define X_BRICKS_START      ( ( KS0719_NB_COLS - BRICK_TOTAL_WIDTH ) / 2 )
#define Y_BRICKS_START      1

/* Game States */
enum
{
    GAME_ST_IDLE,
    GAME_ST_ANIMATION,
    GAME_ST_END
};

/* Keys definitions */
#define GAME_KEY_LEFT   0
#define GAME_KEY_DOWN   1
#define GAME_KEY_SELECT 2
#define GAME_KEY_UP     3
#define GAME_KEY_RIGHT  4

/* Bounce directions on bricks */
#define BRICK_BOUNCE_Y  1
#define BRICK_BOUNCE_X  2



/* ------ */
/* Macros */
/* ------ */

#define INC_VECTOR(_Vector_)    _Vector_ += ( _Vector_ > 0 ) ? \
                                            ( ( _Vector_ == iWidth )  ? 0 :  1 ) : \
                                            ( ( _Vector_ == -iWidth ) ? 0 : -1 )
                                            
#define DEC_VECTOR(_Vector_)    _Vector_ -= ( _Vector_ > 0 ) ? \
                                            ( ( _Vector_ == 1  ) ? 0 :  1 ) : \
                                            ( ( _Vector_ == -1 ) ? 0 : -1 )

#define BRICK_X_LEFT(_i_)       ( X_BRICKS_START + ( _i_ * ( BRICK_SPACE_WIDTH + BRICK_WIDTH ) ) )
#define BRICK_X_RIGHT(_i_)      ( BRICK_X_LEFT(_i_) + BRICK_WIDTH )

#define BRICK_Y_TOP(_j_)        ( ( Y_BRICKS_START + _j_     ) * 8 )
#define BRICK_Y_BOTTOM(_j_)     ( ( Y_BRICKS_START + _j_ + 1 ) * 8 )



/* --------- */
/* Variables */
/* --------- */

/* LCD settings table */
static drv_Settings_LCD_SPI_KS0719_t LCD_Settings =
{
    0,                          // RS_Gpio  -> To be set according to produt type
    ADL_BUS_SPI_ADDR_CS_SPI_EN  //CS_Used
};

static u8  iXStep;     // X step for cursor move
static u8  iYStep;     // Y step for cursor move
static s8  iBarStep;   // Bar step
static u8  iCursorAnimationTimer;  // Timer between each animation step

static s8  iXCursorVector; // X ball move vector
static s8  iYCursorVector; // Y ball move vector

static u8  iBallID;    // Ball Sprite ID
static u8  iBarID;     // Bar Sprite ID
static u8  bricks_Table[ MAX_X_BRICKS ][ MAX_Y_BRICKS ];   // Brick Sprites ID table

static u8  iScore;     // Game Score

static u8  gam_State;  // Current Game State

static bool bBarMove;  // Flag for bar move

static u8  gam_TraceLevel; // Trace Level defined on entry point

static adl_tmr_t * gam_Timer;   // Game Timer

static const ascii * LCDGAM_STR_CMD_START = "AT+GAMESTART";

static const ascii * gam_NameBuffer = "Wavecom LCD Game";




/***************************************************************************/
/*  Function   : gam_BricksBounce                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Check for bounce on bricks                                */
/*                                                                         */
/*  Return     : TRUE if bounce !                                          */
/*                                                                         */
/***************************************************************************/
u8 gam_BricksBounce( void )
{
    u8      iCurrentX, iCurrentY,
            iWidth, iHeight,
            i, j;
            
    /* Get ball position */
    drw_GetSpritePos ( iBallID, &iCurrentX, &iCurrentY  );
    drw_GetSpriteDim ( iBallID, &iWidth,    &iHeight    );
    
    /* Update with vectors */
    iCurrentX += iXCursorVector;
    iCurrentY += iYCursorVector;
    
    /* Check if ball is in bricks zone */
    if ( ( iCurrentX < X_BRICKS_START - iWidth )
      || ( iCurrentX > X_BRICKS_START + BRICK_TOTAL_WIDTH )
      || ( iCurrentY > ( Y_BRICKS_START + MAX_Y_BRICKS ) * 8 ) )
    {
        return 0;
    }
    
    /* Check bricks table */
    for ( j = MAX_Y_BRICKS - 1 ; j != 255 ; j-- )
    {
        for ( i = 0 ; i < MAX_X_BRICKS ; i++ )
        {
            if ( bricks_Table[ i ][ j ] )
            {
                /* Brick on position i,j is present */
                
                /* Check brick X position */
                if ( ( iCurrentX >= BRICK_X_LEFT( i )  - ( iWidth / 2 ) )
                  && ( iCurrentX <= BRICK_X_RIGHT( i ) - ( iWidth / 2 ) ) )
                {
                    /* Ball within brick width */
                    
                    /* Check Ball Y position */
                    if ( /* Ball just under this brick */
                         ( ( iYCursorVector < 0 )
                        && ( iCurrentY > BRICK_Y_BOTTOM( j ) - ( iHeight / 2 ) )
                        && ( iCurrentY < BRICK_Y_BOTTOM( j ) + ( iHeight / 2 ) ) )
                         /* Ball just on the top of this brick */
                      || ( ( iYCursorVector > 0 )
                        && ( iCurrentY >  BRICK_Y_TOP( j ) -   iHeight )
                        && ( iCurrentY <= BRICK_Y_TOP( j ) + ( iHeight / 2 ) ) ) )
                    {
                        /* Bounce ! */
                        drw_HideSprite ( bricks_Table[ i ][ j ] );
                        bricks_Table[ i ][ j ] = 0;
                        iScore++;
                        return BRICK_BOUNCE_Y;
                    }
                }
                else if ( ( i < MAX_X_BRICKS - 1 )
                       && ( iCurrentX > BRICK_X_RIGHT( i )    - ( iWidth / 2 ) )
                       && ( iCurrentX < BRICK_X_LEFT( i + 1 ) - ( iWidth / 2 ) )
                        )
                {
                    /* Ball just between two bricks */
                    
                    /* Check Ball Y position */
                    if ( /* Ball just under these bricks */
                         ( ( iYCursorVector < 0 )
                        && ( iCurrentY > BRICK_Y_BOTTOM( j ) - ( iHeight / 2 ) )
                        && ( iCurrentY < BRICK_Y_BOTTOM( j ) + ( iHeight / 2 ) ) )
                         /* Ball just on the top of these bricks */
                      || ( ( iYCursorVector > 0 )
                        && ( iCurrentY >  BRICK_Y_TOP( j ) -   iHeight )
                        && ( iCurrentY <= BRICK_Y_TOP( j ) + ( iHeight / 2 ) ) ) )
                    {
                        /* Bounce ! */
                        drw_HideSprite ( bricks_Table[ i ][ j ] );
                        bricks_Table[ i ][ j ] = 0;
                        drw_HideSprite ( bricks_Table[ i + 1 ][ j ] );
                        bricks_Table[ i + 1 ][ j ] = 0;
                        iScore += 2;
                        return BRICK_BOUNCE_Y;
                    }
                }
                else if ( /* Ball just on the left of this brick */
                        ( ( iXCursorVector > 0 )
                       && ( iCurrentX >= BRICK_X_LEFT( i ) - iWidth )
                       && ( iCurrentX <= BRICK_X_LEFT( i ) ) )
                          /* Ball just on the right of this brick */
                     || ( ( iXCursorVector < 0 )
                       && ( iCurrentX >= BRICK_X_RIGHT( i ) )
                       && ( iCurrentX <= BRICK_X_LEFT( i ) + iWidth ) ) )
                {
                    /* Check Ball Y position */
                    if ( ( iCurrentY <= BRICK_Y_BOTTOM( j ) )           /* Ball just under this brick */
                      && ( iCurrentY >= BRICK_Y_TOP( j ) - ( iHeight / 2 ) ) )  /* Ball just on the top of this brick */
                    {
                        /* Bounce ! */
                        drw_HideSprite ( bricks_Table[ i ][ j ] );
                        bricks_Table[ i ][ j ] = 0;
                        iScore++;
                        return BRICK_BOUNCE_X;
                    }
                }
            }
        }
        
        if ( iCurrentY > BRICK_Y_BOTTOM( j ) )
        {
            /* No need to continue */
            break;
        }
    }
    
    return 0;
}



/***************************************************************************/
/*  Function   : gam_BallAnimation                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Manage ball animation                                     */
/*                                                                         */
/***************************************************************************/
void gam_BallAnimation( u8 ID )
{
    u8      iCurrentX, iCurrentY,
            iBarX, iBarXL, iBarXR, iBarY,
            iWidth, iHeight,
            iBarWidth, iBarHeight,
            iBrickBounce;
    bool    bBounce = FALSE;
            
    
    /* Get ball position before move */
    drw_GetSpritePos ( iBallID, &iCurrentX, &iCurrentY  );
    drw_GetSpriteDim ( iBallID, &iWidth,    &iHeight    );
    
    /* Get bar position */
    drw_GetSpritePos ( iBarID,  &iBarX,     &iBarY      );
    drw_GetSpriteDim ( iBarID,  &iBarWidth, &iBarHeight );
    iBarXL = iBarX;
    iBarXR = iBarX + iBarWidth;
    
    /* Check if bar is moving */
    if ( bBarMove )
    {
        /* Update Bar boundaries */
        if ( iBarStep > 0 )
        {
            iBarXR += iBarStep;
        }
        else
        {
            iBarXL += iBarStep;
        }
    }
    
    /* Check for bounce on bar */
    if (
         ( ( s16 ) ( iCurrentX + iXCursorVector ) >= ( s16 ) ( iBarXL - iWidth ) )   /* Ball in X bar range */
      && ( ( s16 ) ( iCurrentX + iXCursorVector ) <= ( s16 ) ( iBarXR          ) )
      && ( iYCursorVector > 0 )                                     /* Ball go down        */
      && ( iCurrentY + iYCursorVector >= iBarY - iHeight )          /* Ball touch bar      */
       )
    {
        /* Bounce ! */
        bBounce = TRUE;
        iYCursorVector = iBarY - iCurrentY - iHeight;
    }
    
    /* Check for bounce on bricks */
    iBrickBounce = gam_BricksBounce();
    
    /* Move Sprite */
    drw_MoveSprite ( iBallID, iXCursorVector, iYCursorVector );
    
    /* Get ball position after move */
    drw_GetSpritePos ( iBallID, &iCurrentX, &iCurrentY );
    
    /* Switch Offset when border reached */
    if ( ( ( !iCurrentX )
        && ( iXCursorVector < 0 ) )   /* Left border reached */
      || ( (  iCurrentX > ( KS0719_NB_COLS - iWidth - iXCursorVector ) )
        && ( iXCursorVector > 0 ) ) ) /* Right border reached */
    {
        iXCursorVector = -iXCursorVector;
    }

    if ( !bBounce && !iBrickBounce )
    {
        if ( ( !iCurrentY )
          && ( iYCursorVector < 0 ) )   /* Top border reached */
        {
            /* Bounce on top */
            iYCursorVector = -iYCursorVector;
        }
        else if ( (  iCurrentY > ( KS0719_NB_ROWS - iHeight - iYCursorVector ) )
               && ( iYCursorVector > 0 ) )   /* Bottom border reached */
        {
            ascii   RspStr[ 100 ];
            
            /* You loose ! */
            gam_State = GAME_ST_END;
            iYCursorVector = -iYCursorVector;
            
            /* Send Unsolicited result */
            wm_sprintf ( RspStr, "\r\nYou loose... Score : %d\r\n", iScore );
            adl_atSendResponse ( ADL_AT_UNS, RspStr );
            return;
        }
    }
    else if ( bBounce )
    {
        /* Update Y vector after bounce on bar */
        iYCursorVector = -iYStep;
        
        /* Update X vector if bar moved */
        if ( bBarMove )
        {
            if ( ( ( s32 ) ( iXCursorVector * iBarStep ) ) > 0 )
            {
                /* Same signs : increase vector */
                INC_VECTOR ( iXCursorVector );
            }
            else
            {
                /* Signs different : decrease vector */
                DEC_VECTOR ( iXCursorVector );
            }
        }
    }
    else
    {
        /* Update vectors after bounce on brick */
        if ( iBrickBounce & BRICK_BOUNCE_Y )
        {
            iYCursorVector = -iYCursorVector;
        }
        if ( iBrickBounce & BRICK_BOUNCE_X )
        {
            iXCursorVector = -iXCursorVector;
        }
        
        /* Check game end */
        if ( iScore == MAX_X_BRICKS * MAX_Y_BRICKS )
        {
            ascii   RspStr[ 100 ];
                
            /* You win ! */
            gam_State = GAME_ST_END;
            
            /* Send Unsolicited result */
            wm_sprintf ( RspStr, "\r\nYou win... Score : %d\r\n", iScore );
            adl_atSendResponse ( ADL_AT_UNS, RspStr );
            
            return;
        }
    }
    
    /* Launch animation timer */
    gam_Timer = adl_tmrSubscribe ( FALSE, iCursorAnimationTimer, ADL_TMR_TYPE_100MS, gam_BallAnimation );
}



/* Keyboard Handler */
void gam_KeyboardHandler ( u8 iKey, u8 iPressed )
{
    if ( iPressed )
    {
        /* Key pressed, switch on Game State */
        switch ( gam_State )
        {
            case GAME_ST_IDLE :
                /* Idle state, just move bar and ball */
                if ( iKey == GAME_KEY_SELECT )
                {
                    /* Launch ball animation */
                    gam_State = GAME_ST_ANIMATION;
                    gam_BallAnimation ( 0 );
                    break;
                }
                if ( iKey == GAME_KEY_LEFT )
                {
                    iBarStep = -INT_ABS ( iBarStep );
                }
                else if ( iKey == GAME_KEY_RIGHT )
                {
                    iBarStep = INT_ABS ( iBarStep );
                }
                else
                {
                    break;
                }
                
                /* Move bar */
                drw_MoveSprite ( iBarID, iBarStep, 0 );
                
                {
                    u8 X, Y;
                    drw_GetSpritePos ( iBallID, &X, &Y );
                    if ( ( ( iBarStep < 0 ) && ( X > 8 ) )
                      || ( ( iBarStep > 0 ) && ( X < ( KS0719_NB_COLS - 16 ) ) ) )
                    {
                        /* Screen left or right not reached yet, move ball */
                        drw_MoveSprite ( iBallID, iBarStep, 0 );
                    }
                }
            break;
            
            case GAME_ST_ANIMATION :
                if ( iKey == GAME_KEY_LEFT )
                {
                    iBarStep = -INT_ABS ( iBarStep );
                }
                else if ( iKey == GAME_KEY_RIGHT )
                {
                    iBarStep = INT_ABS ( iBarStep );
                }
                else
                {
                    break;
                }
            
                /* Bar can be moved now ! */
                drw_MoveSprite ( iBarID, iBarStep, 0 );

                {
                    /* Update vector */
                    u8  iWidth, iHeight;
                    
                    /* Get Bar dimensions */
                    drw_GetSpriteDim ( iBarID, &iWidth, &iHeight );
                    
                    /* Set Flag to move bar as soon as possible */
                    bBarMove = TRUE;
                    
                    /* Update Vector, to go faster */
                    if ( INT_ABS ( iBarStep ) < iWidth )
                    {
                        if ( iBarStep > 0 )
                        {
                            iBarStep++;
                        }
                        else
                        {
                            iBarStep--;
                        }
                    }
                }
            break;
            
            case GAME_ST_END :
                /* Wait for select to restart game */
                if ( iKey == GAME_KEY_SELECT )
                {
                    u8  iXBrick, iYBrick, iBrickID = iBarID + 1;
                    
                    /* Return to Idle */
                    gam_State = GAME_ST_IDLE;
                    
                    /* Move Bar and Ball to init pos */
                    drw_MoveSpriteTo ( iBallID, BALL_X_INIT, BALL_Y_INIT );
                    drw_MoveSpriteTo ( iBarID, BAR_X_INIT, BAR_Y_INIT );
                    
                    /* Refresh brick sprites */
                    for ( iXBrick = 0 ; iXBrick < MAX_X_BRICKS ; iXBrick++ )
                    {
                        for ( iYBrick = 0 ; iYBrick < MAX_Y_BRICKS ; iYBrick++ )
                        {
                            /* Refresh Sprite ID */
                            bricks_Table[ iXBrick ][ iYBrick ] = iBrickID;
                            drw_RefreshSprite ( iBrickID );
                            iBrickID++;
                        }
                    }
                    
                    /* Init variables */
                    iScore = 0;
                    iYCursorVector = -iYStep;
                    iXCursorVector = iXStep;
                }
            break;
        }
    }
    else
    {
        /* Key released */
        
        if ( ( iKey == GAME_KEY_LEFT )
          || ( iKey == GAME_KEY_RIGHT ) )
        {
            /* Reset flags and vectors */
            bBarMove = FALSE;
            iBarStep = X_STEP;
        }
    }
}




/***************************************************************************/
/*  Function   : gam_Stop                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void gam_Stop ( void )
{
    TRACE (( gam_TraceLevel, "Stop LCD Game application" ));
    
    // Unsubscribe from Animation Timer if any
    if ( gam_State == GAME_ST_ANIMATION )
    {
        adl_tmrUnSubscribe ( gam_Timer, gam_BallAnimation, ADL_TMR_TYPE_100MS );
    }
    
    // Unsubscribe from Sprites
    drw_DeleteAllSprites();
    
    // Unsubscribe from Driver
    drv_Unsubscribe ( DRV_LCD_SPI_KS0719 );
    
    // Unsubscribe from Keyboard
    key_Unsubscribe ( gam_KeyboardHandler );
    
    // Reset Game state
    gam_State = GAME_ST_IDLE;
}





/***************************************************************************/
/*  Function   : gam_Start                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool gam_Start ( u8 Port )
{
    u8  iXBrick, iYBrick;
    TRACE (( gam_TraceLevel, "Start LCD Game application" ));
    
    /* Init LCD */
    drv_Subscribe ( DRV_LCD_SPI_KS0719, ( drv_Settings_t * ) &LCD_Settings );
    
    /* Cursor Variables */
    iXStep                  = X_STEP;   /* Default X move step      */
    iYStep                  = Y_STEP;   /* Default Y move step      */
    iCursorAnimationTimer   = 1;        /* Default animation timer  */
    iBarStep                = X_STEP;   /* Default Bar move step    */
    
    /* Subscribe to keyboard handler */
    key_Subscribe ( gam_KeyboardHandler, 3, 10 );
    
    /* Draw ball on the first position */
    iBallID = drw_CreateSprite ( BALL_SPRITE,
                                 BALL_X_INIT,
                                 BALL_Y_INIT );
                                 
    /* Draw bar on the first position */
    iBarID = drw_CreateSprite ( BAR_SPRITE,
                                BAR_X_INIT,
                                BAR_Y_INIT );

    /* Create Brick Sprites */
    for ( iXBrick = 0 ; iXBrick < MAX_X_BRICKS ; iXBrick++ )
    {
        for ( iYBrick = 0 ; iYBrick < MAX_Y_BRICKS ; iYBrick++ )
        {
            /* Print Sprite */
            bricks_Table[ iXBrick ][ iYBrick ] = drw_CreateSprite ( BRICK_SPRITE,
                                                 ( u8 ) ( X_BRICKS_START + ( iXBrick * ( BRICK_WIDTH + BRICK_SPACE_WIDTH ) ) ),
                                                 ( u8 ) ( ( Y_BRICKS_START + iYBrick ) * 8 ) );
        }
    }
    
    /* Init vectors */
    iYCursorVector = -iYStep;
    iXCursorVector = iXStep;
                
    /* Init score */
    iScore = 0;
    
    return TRUE;
}




/***************************************************************************/
/*  Function   : gam_init                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Application entry point                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code to use on SIM service subs.   */
/*--------------------+---+---+---+----------------------------------------*/
/*  ApplicationData   | X | X |   | Application data struct to fill        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void gam_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    gam_TraceLevel = ApplicationData->AppTrcID;
    
    TRACE (( gam_TraceLevel, "LCD Game sample init" ));
    TRACE (( gam_TraceLevel, __DATE__ ));
    TRACE (( gam_TraceLevel, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = gam_NameBuffer;
    ApplicationData->AppCmd = LCDGAM_STR_CMD_START;
    ApplicationData->AppStart = gam_Start;
    ApplicationData->AppStop =  gam_Stop;
    
    // LCD clock driver initialization
    
    /* Set RS IO according to product type */
    switch ( adl_ioGetProductType() )
    {
        case ADL_IO_PRODUCT_TYPE_Q24X3 :
            LCD_Settings.RS_Gpio = ADL_IO_Q24X3_GPIO_4;
        break;
    
        case ADL_IO_PRODUCT_TYPE_Q24X0 :
        case ADL_IO_PRODUCT_TYPE_Q24X6 :
            LCD_Settings.RS_Gpio = ADL_IO_Q24X6_GPIO_4;
        break;
        
        case ADL_IO_PRODUCT_TYPE_Q25X1 :
            LCD_Settings.RS_Gpio = ADL_IO_Q25X1_GPIO_4;
        break;
    
        case ADL_IO_PRODUCT_TYPE_P32X3 :
            LCD_Settings.RS_Gpio = ADL_IO_P32X3_GPIO_4;
        break;
    
        case ADL_IO_PRODUCT_TYPE_P32X6 :
            LCD_Settings.RS_Gpio = ADL_IO_P32X6_GPIO_4;
        break;
    }
}

