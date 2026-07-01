/********************************************************************************************/
/*  keyboard.c   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/*  File       : keyboard.c                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Keyboard handling library main file                       */
/*                                                                         */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Keyboard\src\keyboard.c-arc $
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
#include "keyboard.h"

/* Keyboard Handler */
key_Handler_f key_Handler;

/* First Subscription flag */
bool    bOnce = TRUE;

/* Timer for key repetition */
adl_tmr_t * tRepeat;

/* Constants */
#define KEY_NONE    0xFF

/* Timer delays */
u32 key_RepeatTickTime;     // Timer before each repeat
u32 key_RepeatTickDelay;    // Delay before repeat

/* Prototypes */
bool key_UnsoHandler ( adl_atUnsolicited_t * Param );
void key_TimerHandler ( u8 Id );



/* Keyboard Timer Handler */
void key_TimerHandler ( u8 Id )
{
    /* ReStart the Key timer, faster */
    tRepeat = adl_tmrSubscribe ( FALSE, key_RepeatTickTime, ADL_TMR_TYPE_TICK, key_TimerHandler );
    
    /* Call Unsolicited handler */
    key_UnsoHandler ( ( adl_atUnsolicited_t * ) NULL );
}



/* Keyboard unsolicited handler */
bool key_UnsoHandler ( adl_atUnsolicited_t * Param )
{
    u8      iKey = KEY_NONE,
            iPressed = 1;
    ascii   lBuffer[ 3 ];
    
    /* Last pressed key */
    static u8 iPressedKey = KEY_NONE;
        
    /* Get Key code */
    if ( Param )
    {
        iKey     = wm_atoi ( wm_strGetParameterString ( lBuffer, Param->StrData, 1 ) );
        iPressed = wm_atoi ( wm_strGetParameterString ( lBuffer, Param->StrData, 2 ) );
    }
    
    if ( iPressed )
    {
        /* Key Pressed */
        if ( iKey != KEY_NONE )
        {
            /* Save the pressed key */
            iPressedKey = iKey;
        
            /* Start the Key timer on the first time */
            if ( key_RepeatTickDelay )
            {
                tRepeat = adl_tmrSubscribe ( FALSE, key_RepeatTickDelay, ADL_TMR_TYPE_TICK, key_TimerHandler );
            }
        }
        
        TRACE (( key_TraceLevel, "Key pressed %d", iPressedKey ));
        
        /* Call Key handler */
        if ( key_Handler )
        {
            key_Handler ( iPressedKey, iPressed );
        }
    }
    else
    {
        /* Stop the Key timer */
        adl_tmrUnSubscribe ( tRepeat, key_TimerHandler, ADL_TMR_TYPE_TICK );
        tRepeat = NULL;
        
        TRACE (( key_TraceLevel, "Key released %d", iPressedKey ));
        
        /* Call Key handler */
        if ( key_Handler )
        {
            key_Handler ( iPressedKey, iPressed );
        }
        
        /* Reset the saved key */
        iPressedKey = KEY_NONE;
    }
    
    /* Do not display keyboard events */
    return FALSE;
}



/* Keyboard handler subscription */
void key_Subscribe ( key_Handler_f KeyHandler, u32 RepeatTickTime, u32 RepeatTickDelay )
{
    TRACE (( key_TraceLevel, "Keyboard Handler Subscription (%d,%d)", RepeatTickTime, RepeatTickDelay ));
    
    /* Set Keyboard Handler */
    key_Handler = KeyHandler;
    
    /* Set Repeat Timers parameters */
    key_RepeatTickTime = RepeatTickTime ? RepeatTickTime : 1;
    key_RepeatTickDelay = RepeatTickDelay;
    
    if ( bOnce )
    {
        /* Only first time */
        bOnce = FALSE;
        
        /* Send command to get keyboard events */
        adl_atCmdCreate ( "at+cmer=,1", FALSE, ( adl_atRspHandler_t ) NULL, NULL );
        
        /* Subscribe to Keyboard events */
        adl_atUnSoSubscribe ( "+CKEV: ", key_UnsoHandler );
    }
}



/* Keyboard handler Unsubscription */
void key_Unsubscribe ( key_Handler_f KeyHandler )
{
    TRACE (( key_TraceLevel, "Keyboard Handler Unsubscription" ));
    
    if ( KeyHandler == key_Handler )
    {
        /* Unsubscribe from keyboard handler */
        adl_atCmdCreate ( "at+cmer=,0", FALSE, ( adl_atRspHandler_t ) NULL, NULL );
        adl_atUnSoUnSubscribe ( "+CKEV: ", key_UnsoHandler );
        key_Handler = NULL;
        
        /* Unsubscribe from all timers */
        if ( tRepeat )
        {
            adl_tmrUnSubscribe ( tRepeat, key_TimerHandler, ADL_TMR_TYPE_TICK );
            tRepeat = NULL;
        }
        
        bOnce = TRUE;
    }
}
