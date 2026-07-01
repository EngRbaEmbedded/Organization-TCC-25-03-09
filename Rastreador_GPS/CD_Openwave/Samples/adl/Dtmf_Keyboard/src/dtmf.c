/********************************************************************************************/
/*  dtmf.c   -  Copyright Wavecom S.A. (c) 2003                                             */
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
/*  File       : dtmf.c                                                    */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Dtmf_Keyboard\src\dtmf.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.1            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* Includes */
/* -------- */

#include "adl_global.h"
#include "keyboard.h"
#include "multi_app.h"


/* --------- */
/* Constants */
/* --------- */

// Application name
static const ascii * dk_NameBuffer = "Wavecom DTMF keyboard";

// Commands strings
static const ascii * DK_CMD_START = "at+DKSTART";

// Keys constants
enum
{
    DK_KEY_DTMF_1,
    DK_KEY_DTMF_2,
    DK_KEY_DTMF_3,
    DK_KEY_DTMF_4,
    DK_KEY_DTMF_5,
    DK_KEY_DTMF_6,
    DK_KEY_DTMF_7,
    DK_KEY_DTMF_8,
    DK_KEY_DTMF_9,
    DK_KEY_DTMF_STAR,
    DK_KEY_DTMF_0,
    DK_KEY_DTMF_HASH,
    DK_KEY_DTMF_A,
    DK_KEY_DTMF_B,
    DK_KEY_DTMF_C,
    DK_KEY_DTMF_D,
    DK_KEY_DTMF_LAST,
    DK_KEY_LEVEL_UP = 20,
    DK_KEY_LEVEL_DOWN
};

// Sound level constants
#define DK_SND_LEVEL_MAX    15
#define DK_SND_LEVEL_MIN    0

// DTMF table
static const ascii dk_DtmfTable [] =
{ '1', '2', '3', '4', '5', '6', '7', '8', '9', '*', '0', '#', 'A', 'B', 'C', 'D' };


/* --------- */
/* Variables */
/* --------- */
static u8  dk_TraceLevel;   // Trace Level defined on entry point
static u8  dk_SndLevel = 7; // Current sound level




/***************************************************************************/
/*  Function   : dk_KeyboardHandler                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Keyboard Handler                                          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Key               | X |   |   | Key index                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  Pressed           | X |   |   | Key pressed or released                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void dk_KeyboardHandler ( u8 Key, u8 Pressed )
{
    // Check for DTMF key
    if ( Key < DK_KEY_DTMF_LAST )
    {
        s32 sReturn;
        
        if ( Pressed )
        {
            // DTMF play
            sReturn = wm_sndDtmfPlay ( WM_SND_DEST_SPEAKER, dk_DtmfTable [ Key ], 0, dk_SndLevel );
            TRACE (( dk_TraceLevel, "Play DTMF %c on speaker : %d", dk_DtmfTable [ Key ], sReturn ));
            sReturn = wm_sndDtmfPlay ( WM_SND_DEST_GSM, dk_DtmfTable [ Key ], 0, dk_SndLevel );
            TRACE (( dk_TraceLevel, "Play DTMF %c on GSM : %d", dk_DtmfTable [ Key ], sReturn ));
        }
        else
        {
            // DTMF stop
            sReturn = wm_sndDtmfStop ( WM_SND_DEST_SPEAKER );
            TRACE (( dk_TraceLevel, "Stop DTMF on speaker : %d", sReturn ));
            sReturn = wm_sndDtmfStop ( WM_SND_DEST_GSM );
            TRACE (( dk_TraceLevel, "Stop DTMF on GSM : %d", sReturn ));
        }
    }
    else if ( Key == DK_KEY_LEVEL_UP )
    {
        // Sound level up
        if ( Pressed )
        {
            // Check if max is not reached yet
            if ( dk_SndLevel < DK_SND_LEVEL_MAX )
            {
                dk_SndLevel++;
                TRACE (( dk_TraceLevel, "New sound level : %d", dk_SndLevel ));
            }
            else
            {
                TRACE (( dk_TraceLevel, "Max sound level : %d", dk_SndLevel ));
            }
            
            // Play a little sound
            wm_sndTonePlay ( WM_SND_DEST_SPEAKER, 1000, 10, dk_SndLevel );
        }
    }
    else if ( Key == DK_KEY_LEVEL_DOWN )
    {
        // Sound level down
        if ( Pressed )
        {
            // Check if max is not reached yet
            if ( dk_SndLevel > DK_SND_LEVEL_MIN )
            {
                dk_SndLevel--;
                TRACE (( dk_TraceLevel, "New sound level : %d", dk_SndLevel ));
            }
            else
            {
                TRACE (( dk_TraceLevel, "Min sound level : %d", dk_SndLevel ));
            }
            
            // Play a little sound
            wm_sndTonePlay ( WM_SND_DEST_SPEAKER, 1000, 10, dk_SndLevel );
        }
    }
}



/***************************************************************************/
/*  Function   : dk_run                                                    */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool dk_run ( u8 Port )
{
    TRACE (( dk_TraceLevel, "Start DTMF keyboard application" ));
    
    /* Subscribe to Keyboard service */
    key_Subscribe ( dk_KeyboardHandler, 0, 0 );
    
    return TRUE;
}


/***************************************************************************/
/*  Function   : dk_stop                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Stop Application Function                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void dk_stop ( void )
{
    TRACE (( dk_TraceLevel, "Stop DTMF keyboard application" ));
    
    /* Unsubscribe from Keyboard service */
    key_Unsubscribe ( dk_KeyboardHandler );
}


/***************************************************************************/
/*  Function   : dk_init                                                   */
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
void dk_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    dk_TraceLevel = ApplicationData->AppTrcID;
    
    TRACE (( dk_TraceLevel, "DTMF Keyboard sample init" ));
    TRACE (( dk_TraceLevel, __DATE__ ));
    TRACE (( dk_TraceLevel, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = dk_NameBuffer;
    ApplicationData->AppCmd = DK_CMD_START;
    ApplicationData->AppStart = dk_run;
    ApplicationData->AppStop = dk_stop;
}
