/********************************************************************************************/
/*  gps.c   -  Copyright Wavecom S.A. (c) 2004											    */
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
/*  File       : gps.c                                                     */
/*-------------------------------------------------------------------------*/
/*  Object     : GPS Open-AT basic sample application                      */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Gps\src\gps.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  11.05.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmCustomStack                                                      */
/*  wm_apmCustomStackSize                                                  */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
u32 wm_apmCustomStack [ 256 ];
const u16 wm_apmCustomStackSize = sizeof ( wm_apmCustomStack );



/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/

wm_gpsPosition_t MyPosition;        // GPS Position
wm_gpsSpeed_t    MySpeed;           // GPS Speed
wm_gpsSatView_t  MyView;            // GPS SatView


/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/



/***************************************************************************/
/*  Function   : wm_apmAppliInit                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application initialisation                       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Init              |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 wm_apmAppliInit ( wm_apmInitType_e InitType )
{
    wm_osDebugTrace ( 1, "GPS Application Task 1 Init" );

    // Start 5s timer
    wm_osStartTimer ( 1, TRUE, 50 );

    return OK;
}



/***************************************************************************/
/*  Function   : wm_apmAppliParser                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer task body                                        */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           | X |   |   |  Message sent by real time kernel      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s32 wm_apmAppliParser ( wm_apmMsg_t * pMessage )
{
    wm_osDebugTrace ( 1, "GPS Application Task 1 Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_TIMER" );
            
            // Try to get position
            if ( wm_gpsGetPosition ( &MyPosition ) < OK )
            {
                // GPS driver not ready : nothing to do anymore
                wm_osDebugTrace ( 2, "GPS driver not ready" );
                wm_osStopTimer ( 1 );
            }
            else
            {
                // Position got, trace it
                wm_osDebugTrace ( 2, "GPS Position :" );
                wm_osDebugTrace ( 2, MyPosition.UTC_time );
                wm_osDebugTrace ( 2, MyPosition.date );
                wm_osDebugTrace ( 2, MyPosition.latitude );
                wm_osDebugTrace ( 2, MyPosition.latitude_Indicator );
                wm_osDebugTrace ( 2, MyPosition.longitude );
                wm_osDebugTrace ( 2, MyPosition.longitude_Indicator );
                
                // Get speed
                wm_gpsGetSpeed ( &MySpeed );
                
                // Speed got, trace it
                wm_osDebugTrace ( 2, "GPS Speed :" );
                wm_osDebugTrace ( 2, MySpeed.course );
                wm_osDebugTrace ( 2, MySpeed.speed_knots );
                wm_osDebugTrace ( 2, MySpeed.speed_km_p_hour );
                
                // Get SatView
                wm_gpsGetSatview ( &MyView );
                
                // View got, trace it
                wm_osDebugTrace ( 2, "GPS Sat View : %d satellites in view", MyView.Sat_view );
            }
        break;
        
        
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type" );
        break;
  
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}

