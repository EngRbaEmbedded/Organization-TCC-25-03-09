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
/*  File       : Appli.c                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\New_Project\src\appli.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.2            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | dpo    | 1.1            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  16.12.02 | dpo    | 1.0            | Initial revision.                  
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
#define wm_apmCustomStackSize   1024
u32 wm_apmCustomStack1[ wm_apmCustomStackSize / 4 ];
u32 wm_apmCustomStack2[ wm_apmCustomStackSize / 4 ];
u32 wm_apmCustomStack3[ wm_apmCustomStackSize / 4 ];


/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/


/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/



/***************************************************************************/
/*  Function   : wm_apmAppliInit1                                          */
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
s32 wm_apmAppliInit1 ( wm_apmInitType_e InitType )
{
    wm_osDebugTrace ( 1, "Embedded Application Task 1 Init" );

    // TO DO : Add your initialization code here

    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliInit2                                          */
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
s32 wm_apmAppliInit2 ( wm_apmInitType_e InitType )
{
    wm_osDebugTrace ( 1, "Embedded Application Task 2 Init" );

    // TO DO : Add your initialization code here

    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliInit3                                          */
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
s32 wm_apmAppliInit3 ( wm_apmInitType_e InitType )
{
    wm_osDebugTrace ( 1, "Embedded Application Task 3 Init" );

    // TO DO : Add your initialization code here

    return OK;
}


/***************************************************************************/
/*  Function   : wm_apmAppliParser1                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer task body                                        */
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
    wm_osDebugTrace ( 1, "Embedded Application Task 1 Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_TIMER" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_AT_RESPONSE : 
            /*==================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_RESPONSE" );
            
            // TO DO : Add your message processing code here
        break;
        
     
        case WM_AT_UNSOLICITED :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_UNSOLICITED" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_AT_INTERMEDIATE :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_INTERMEDIATE" );
            
            // TO DO : Add your message processing code here
        break;
        
     
        case WM_AT_CMD_PRE_PARSER :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_CMD_PRE_PARSER" );
            
            // TO DO : Add your message processing code here
		break;

     
        case WM_AT_RSP_PRE_PARSER :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_RSP_PRE_PARSER" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_OS_RELEASE_MEMORY :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_RELEASE_MEMORY" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_RECEIVE_BLOCK :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RECEIVE_BLOCK" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_OPEN_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_OPEN_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_CLOSE_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_CLOSE_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_RESUME_DATA_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RESUME_DATA_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_IO_SERIAL_SWITCH_STATE_RSP :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_IO_SERIAL_SWITCH_STATE_RSP" );
            
            // TO DO : Add your message processing code here
        break;
     
     
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type" );
        break;
  
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}

/***************************************************************************/
/*  Function   : wm_apmAppliParser2                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer task body                                        */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 wm_apmAppliParser2 ( wm_apmMsg_t * pMessage )
{
    wm_osDebugTrace ( 1, "Embedded Application Task 2 Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_TIMER" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_AT_RESPONSE : 
            /*==================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_RESPONSE" );
            
            // TO DO : Add your message processing code here
        break;
        
     
        case WM_AT_UNSOLICITED :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_UNSOLICITED" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_AT_INTERMEDIATE :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_INTERMEDIATE" );
            
            // TO DO : Add your message processing code here
        break;
        
     
        case WM_AT_CMD_PRE_PARSER :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_CMD_PRE_PARSER" );
            
            // TO DO : Add your message processing code here
		break;

     
        case WM_AT_RSP_PRE_PARSER :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_RSP_PRE_PARSER" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_OS_RELEASE_MEMORY :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_RELEASE_MEMORY" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_RECEIVE_BLOCK :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RECEIVE_BLOCK" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_OPEN_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_OPEN_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_CLOSE_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_CLOSE_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_RESUME_DATA_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RESUME_DATA_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_IO_SERIAL_SWITCH_STATE_RSP :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_IO_SERIAL_SWITCH_STATE_RSP" );
            
            // TO DO : Add your message processing code here
        break;
     
     
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type" );
        break;
  
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}

/***************************************************************************/
/*  Function   : wm_apmAppliParser3                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer task body                                        */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 wm_apmAppliParser3 ( wm_apmMsg_t * pMessage )
{
    wm_osDebugTrace ( 1, "Embedded Application Task 3 Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_TIMER" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_AT_RESPONSE : 
            /*==================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_RESPONSE" );
            
            // TO DO : Add your message processing code here
        break;
        
     
        case WM_AT_UNSOLICITED :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_UNSOLICITED" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_AT_INTERMEDIATE :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_INTERMEDIATE" );
            
            // TO DO : Add your message processing code here
        break;
        
     
        case WM_AT_CMD_PRE_PARSER :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_CMD_PRE_PARSER" );
            
            // TO DO : Add your message processing code here
		break;

     
        case WM_AT_RSP_PRE_PARSER :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_AT_RSP_PRE_PARSER" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_OS_RELEASE_MEMORY :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_OS_RELEASE_MEMORY" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_RECEIVE_BLOCK :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RECEIVE_BLOCK" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_OPEN_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_OPEN_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_CLOSE_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_CLOSE_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_FCM_RESUME_DATA_FLOW :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_FCM_RESUME_DATA_FLOW" );
            
            // TO DO : Add your message processing code here
        break;
        
        
        case WM_IO_SERIAL_SWITCH_STATE_RSP :
            /*=====================*/
            wm_osDebugTrace ( 1, "Embedded : WM_IO_SERIAL_SWITCH_STATE_RSP" );
            
            // TO DO : Add your message processing code here
        break;
     
     
        default :
            /*======*/
            wm_osDebugTrace ( 1, "Embedded : Unknown Message Type" );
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
{ wm_apmCustomStackSize, wm_apmCustomStack1, wm_apmAppliInit1, wm_apmAppliParser1 },
{ wm_apmCustomStackSize, wm_apmCustomStack2, wm_apmAppliInit2, wm_apmAppliParser2 },
{ wm_apmCustomStackSize, wm_apmCustomStack3, wm_apmAppliInit3, wm_apmAppliParser3 }
};
