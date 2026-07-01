/********************************************************************************************/
/*  recompact.c   -  Copyright Wavecom S.A. (c) 2003					     			    */
/*																							*/
/*																							*/
/* DISCLAIMER OF WARRANTY																    */
/* ======================																    */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by Wavecom S.A. in relation to the Software of the uses to which it may be put by you,   */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. Wavecom S.A. shall furthermore be under no obligation      */
/* to provide support of any nature for the Software and the Documentation.				    */
/*																						    */
/* LIMIT OF LIABILITY																	    */
/* ==================																		*/
/* In no event shall Wavecom S.A. be liable for any loss or damages whatsoever or howsoever	*/
/* caused arising directly or indirectly in connection with this licence, the Software,		*/
/* its use or otherwise except to the extent that such liability may not be lawfully		*/
/* excluded. Notwithstanding the generality of the foregoing, Wavecom S.A. expressly		*/
/* excludes liability for indirect, special, incidental or consequential loss or damage		*/
/* which may arise in respect of the Software or its use, or in respect of other equipment	*/
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.	*/
/*																						    */
/********************************************************************************************/

/***************************************************************************/
/*  File       : recompact.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Application data storage recompact process task           */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Data_Storage\src\recompact.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  17.09.04 | DPO    | 1.1            | * New AT+REPAIR command * Implement
 *           |        |                |  huge write process in one time    
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"
#include "data.h"

/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/


/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/



/***************************************************************************/
/*  Function   : RecompactInit                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Recompact task init                                       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Init              |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 RecompactInit ( wm_apmInitType_e InitType )
{
    wm_adSpaceState_e State;
    
    wm_osDebugTrace ( 1, "Recompact Task Init" );

    // Get AD state
    State = wm_adSpaceState();
    wm_osDebugTrace ( 1, "Current volume state : %d", State );
    
    // Check AD state
    if ( State >= WM_AD_READY )
    {
        // Start recompact timer
        wm_osStartTimer ( RECOMPACT_TIMER, TRUE, 20 );
    }
    
    return OK;
}


/***************************************************************************/
/*  Function   : RecompactParser                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Recompact task body                                       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 RecompactParser ( wm_apmMsg_t * pMessage )
{
    wm_osDebugTrace ( 1, "Recompact Task Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_TIMER" );
            
            // Check for Recompact timer
            if ( pMessage->Body.OSTimer.Ident == RECOMPACT_TIMER )
            {
                wm_adSpaceState_e State;
                
                // Get AD state
                State = wm_adSpaceState();
                wm_osDebugTrace ( 2, "Current volume state : %d", State );
                
                // Get space state
                if ( State == WM_AD_REPAIR )
                {
                    static bInitDone = FALSE;
                    s32 sReturn;
                    
                    // Test for First Recompact step
                    if ( !bInitDone )
                    {
                        // Init Recompact process
                        sReturn = wm_adRecompactInit();
                        wm_osDebugTrace ( 2, "Recompact Init : %d", sReturn );
                        
                        // Test for success
                        if ( sReturn == OK )
                        {
                            // Ready for next steps
                            bInitDone = TRUE;
                        }
                    }
                    else
                    {
                        // Recompact next steps
                        sReturn = wm_adRecompact();
                        wm_osDebugTrace ( 2, "Recompact : %d", sReturn );
                        
                        // Test for success
                        if ( sReturn >= 100 )
                        {
                            // Recompaction done
                            wm_osDebugTrace ( 2, "Recompaction done" );
                            bInitDone = FALSE;
                        }
                    }
                }
            }
        break;
        
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type" );
        break;
  
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}
