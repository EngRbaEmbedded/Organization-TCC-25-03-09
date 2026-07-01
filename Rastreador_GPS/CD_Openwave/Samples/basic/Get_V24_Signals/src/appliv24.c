/********************************************************************************************/
/*  AppliV24.c   -  Copyright Wavecom S.A. (c) 2002											*/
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
/*  File       : appliv24.c                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Get_V24_Signals\src\appliv24.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | dpo    | 1.2            | * Updates for Open-AT V3           
 * ----------+--------+----------------+-------------------------------------
 *  07.11.02 | dpo    | 1.1            | * Updates for v2r00 version        
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

#define wm_apmCustomStackSize   1024
u32 wm_apmCustomStack[ wm_apmCustomStackSize / 4 ];

s32 Serial_Dsr;
s32 Serial_Cts;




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
    /* Variables Init */
    Serial_Dsr = 0;
    Serial_Cts = 0;
    
    wm_osDebugTrace ( 1, "Application Initialization" );
    wm_osDebugTrace ( 1, "DSR signal state : %u", Serial_Dsr );
    wm_osDebugTrace ( 1, "CTS signal state : %u", Serial_Cts );

    wm_osStartTimer ( 1, TRUE, WM_S_TO_TICK ( 1 ) );
        
    return OK;    
}



/***************************************************************************/
/*  Function   : wm_apmAppliParser                                         */
/*-------------------------------------------------------------------------*/
/*  Object      : Customer task body                                       */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 wm_apmAppliParser ( wm_apmMsg_t * pMessage )
{
    char    strMsgTrace[255];
      
    wm_osDebugTrace ( 1, "Embedded  : wm_apmAppliParser()" );
    
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
      	    wm_osDebugTrace ( 1, "WM_OS_TIMER received" );
    
      	    if ( Serial_Cts != wm_ioSerialGetSignal ( WM_IO_SERIAL_CTS ) )
      	    {
      	        Serial_Cts = wm_ioSerialGetSignal ( WM_IO_SERIAL_CTS );
      	        wm_osDebugTrace ( 1, "New Serial CTS : %u", Serial_Cts );
      	    
          	    wm_sprintf ( strMsgTrace, "\r\nNew Serial CTS : %d\r\n", Serial_Cts );
          	    wm_atSendUnsolicitedExternalApp ( ( u16 ) ( wm_strlen ( strMsgTrace ) + 1 ), strMsgTrace );
      	    }
      	    
      	    if ( Serial_Dsr != wm_ioSerialGetSignal ( WM_IO_SERIAL_DSR ) )
      	    {
      	        Serial_Dsr = wm_ioSerialGetSignal ( WM_IO_SERIAL_DSR );
      	        wm_osDebugTrace ( 1, "New Serial DSR : %u", Serial_Dsr );
      	    
      	        wm_sprintf ( strMsgTrace, "\r\nNew Serial DSR : %d\r\n", Serial_Dsr );
      	        wm_atSendUnsolicitedExternalApp ( ( u16 ) ( wm_strlen ( strMsgTrace ) + 1 ), strMsgTrace );
      	    }
        break;
       
        default :
        break;
    } /* switch (pMessage->MsgTyp) */
    
    return TRUE;
}


/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmTask                                                             */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
const wm_apmTask_t wm_apmTask[] =
{
{ wm_apmCustomStackSize, wm_apmCustomStack, wm_apmAppliInit, wm_apmAppliParser },
{ 0, NULL, NULL, NULL },
{ 0, NULL, NULL, NULL }
};
