/********************************************************************************************/
/*  Appli.c   -  Copyright Wavecom S.A. (c) 2002											*/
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
/*  File       : Hello World.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\Open-AT\Hello_World\src\hello_world.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  24.09.03 | dpo    | 1.2            | * Multi-Tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  06.11.02 | dpo    | 1.1            | * Set call stack as an u32 table   
 * ----------+--------+----------------+-------------------------------------
 *  03.10.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

// Stack sizes
#define MY_STACK_SIZES 1024
u32 AppliStack1 [ MY_STACK_SIZES / 4 ];
u32 AppliStack2 [ MY_STACK_SIZES / 4 ];
u32 AppliStack3 [ MY_STACK_SIZES / 4 ];


/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/



/***************************************************************************/
/*  Function   : wm_apmAppliInitX                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application tasks initialisation functions       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 wm_apmAppliInit1 ( wm_apmInitType_e  InitType )
{
    /* Set 1s cyclic timer */
    s32 sReturn = wm_osStartTimer ( 1, TRUE, 10 );
    
    wm_osDebugTrace ( 1, "Embedded Application task %d : Appli Init (start timer %d)", wm_osGetTask(), sReturn );
    
    return OK;
}

s32 wm_apmAppliInit2 ( wm_apmInitType_e  InitType )
{
    /* Set 2s cyclic timer */
    s32 sReturn = wm_osStartTimer ( 1, TRUE, 20 );
    
    wm_osDebugTrace ( 1, "Embedded Application task %d : Appli Init (start timer %d)", wm_osGetTask(), sReturn );
    
    return OK;
}

s32 wm_apmAppliInit3 ( wm_apmInitType_e  InitType )
{
    /* Set 3s cyclic timer */
    s32 sReturn = wm_osStartTimer ( 1, TRUE, 30 );
    
    wm_osDebugTrace ( 1, "Embedded Application task %d : Appli Init (start timer %d)", wm_osGetTask(), sReturn );
    
    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliParserX                                        */
/*-------------------------------------------------------------------------*/
/*  Objet      : Customer taskX bodies                                     */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 wm_apmAppliParser1 ( wm_apmMsg_t * pMessage )
{
    switch (pMessage->MsgTyp)
    {
        case WM_OS_TIMER :
            /*==================*/
            
            /* Hello World */
            wm_osDebugTrace ( 1, "Embedded Application task 0 : Hello World" );
            wm_atSendUnsolicitedExternalApp ( 36, "\r\nHello World from Open-AT task 0\r\n" );
        break;
    } /* switch (pMessage->MsgTyp) */

    return OK;
}

s32 wm_apmAppliParser2 ( wm_apmMsg_t * pMessage )
{
    switch (pMessage->MsgTyp)
    {
        case WM_OS_TIMER :
            /*==================*/
            
            /* Hello World */
            wm_osDebugTrace ( 1, "Embedded Application task 1 : Hello World" );
            wm_atSendUnsolicitedExternalApp ( 36, "\r\nHello World from Open-AT task 1\r\n" );
        break;
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}

s32 wm_apmAppliParser3 ( wm_apmMsg_t * pMessage )
{
    switch (pMessage->MsgTyp)
    {
        case WM_OS_TIMER :
            /*==================*/
            
            /* Hello World */
            wm_osDebugTrace ( 1, "Embedded Application task 2 : Hello World" );
            wm_atSendUnsolicitedExternalApp ( 36, "\r\nHello World from Open-AT task 2\r\n" );
        break;
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}

/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmTask                                                             */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
const wm_apmTask_t wm_apmTask[] =
{
{ MY_STACK_SIZES, AppliStack1, wm_apmAppliInit1, wm_apmAppliParser1 },
{ MY_STACK_SIZES, AppliStack2, wm_apmAppliInit2, wm_apmAppliParser2 },
{ MY_STACK_SIZES, AppliStack3, wm_apmAppliInit3, wm_apmAppliParser3 }
};
