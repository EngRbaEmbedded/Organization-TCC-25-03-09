/********************************************************************************************/
/*  sound.c   -  Copyright Wavecom S.A. (c) 2003											*/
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
/*  File       : sound.c                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Sound\src\sound.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

#define __AT_SEND_VAR__
#include "at_send.h"
#undef __AT_SEND_VAR__


const u16 Melody_Sample[ ]=
{
    WM_SND_E0  |  WM_SND_QUAVER,
    WM_SND_F0S |  WM_SND_QUAVER,
    WM_SND_G0  |  WM_SND_QUAVER, 
    WM_SND_A0  |  WM_SND_QUAVER, 
    WM_SND_B0  |  WM_SND_QUAVER, 
    WM_SND_G0  |  WM_SND_QUAVER, 
    WM_SND_B0  |  WM_SND_MBLACK, 
    WM_SND_A0S |  WM_SND_QUAVER, 
    WM_SND_F0S |  WM_SND_QUAVER, 
    WM_SND_A0S |  WM_SND_MBLACK, 
    WM_SND_A0  |  WM_SND_QUAVER, 
    WM_SND_F0  |  WM_SND_QUAVER, 
    WM_SND_A0  |  WM_SND_MBLACK, 
    WM_SND_E0  |  WM_SND_QUAVER, 
    WM_SND_F0S |  WM_SND_QUAVER, 
    WM_SND_G0  |  WM_SND_QUAVER, 
    WM_SND_A0  |  WM_SND_QUAVER, 
    WM_SND_B0  |  WM_SND_QUAVER, 
    WM_SND_G0  |  WM_SND_QUAVER, 
    WM_SND_B0  |  WM_SND_QUAVER, 
    WM_SND_E1  |  WM_SND_QUAVER, 
    WM_SND_D1  |  WM_SND_QUAVER, 
    WM_SND_B0  |  WM_SND_QUAVER, 
    WM_SND_G0  |  WM_SND_QUAVER, 
    WM_SND_B0  |  WM_SND_QUAVER, 
    WM_SND_D1  |  WM_SND_MWHITE, 
    0
};

const u16 beepToFreq[] = {         
    1046,   //  DO1,         
    1109,   //  DO1D,        
    1175,   //  RE1,         
    1245,   //  RE1D,        
    1319,   //  MI1,         
    1397,   //  FA1,         
    1480,   //  FA1D,        
    1568,   //  SOL1,        
    1661,   //  SOL1D,       
    1760,   //  LA1,         
    1865,   //  LA1D,        
    1976,   //  SI1,         
    2093,   //  DO2,         
    2218,   //  DO2D,        
    2349,   //  RE2,         
    2489,   //  RE2D,        
    2637,   //  MI2,         
    2794,   //  FA2,         
    2960,   //  FA2D,        
    3136,   //  SOL2,        
    3323,   //  SOL2D,       
    3520,   //  LA2,         
    3730,   //  LA2D,        
    3951   //  SI2,         
    };


/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/

u16 Do;
u8  vol;
wm_snd_dest_e Dest = WM_SND_DEST_SPEAKER;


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
/*  InitType          |   |   |   |  Application start mode reason         */
/***************************************************************************/
s32 wm_apmAppliInit ( wm_apmInitType_e  InitType )
{
    wm_osDebugTrace ( 1, "Embedded : Appli Init" );

	Do = 64;
	vol = 6;

	// Enable keyboard indications
	SND_CMD ( "at+cmer=,1\r" );
    
	/* - Unsolicited */
    wm_atUnsolicitedSubscription ( WM_AT_UNSOLICITED_TO_EMBEDDED );
    /* - Commands    */
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_EMBEDDED_TREATMENT );
    
    return OK;
}


/***************************************************************************/
/*  Function   : parse_UnsolicitedToEmbedded                               */
/*-------------------------------------------------------------------------*/
/*  Object     : treat unsolicited to embedded                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Buffer            | X |   |   |  buffer to treat                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void parse_UnsolicitedToEmbedded( ascii * Buffer )
{
	u16 note, type = 0, time;
	ascii UnsStr [ 128 ];
		
    ascii tone[ 10 ];
    ascii start_stop[ 10 ];
    
    wm_osDebugTrace ( 1, Buffer );
    
    // Check for CKEV even
    if ( !STR_CMP ( Buffer + 2, "+CKEV:" ) )
    {
        // Nothing to do
        return;
    }
    
    if ( wm_strGetParameterString ( start_stop, Buffer, 2 ) == NULL )
    {
        wm_osDebugTrace ( 1, "Unable to get param 2" );
    }
    else
    {
        wm_osDebugTrace ( 1, start_stop );
    }
    wm_osDebugTrace ( 1, "start_stop : %d", wm_atoi ( start_stop ) );
   
    if ( wm_atoi ( start_stop ) == 1 )
    {  		
        u8 NoteID;
        wm_strGetParameterString ( tone, Buffer, 1 );
        NoteID = wm_atoi ( tone );
        wm_osDebugTrace ( 1, "Note ID : %d", NoteID );
        
		wm_osStartTimer ( 1, 0, 10000 );
		
        note = beepToFreq[ NoteID ];
	    wm_sndTonePlay( Dest, note, 0, vol);
	    	    
        wm_sprintf ( UnsStr, "\r\nnote : %d\r\n", note);
        wm_osDebugTrace ( 3, UnsStr );
		wm_atSendUnsolicitedExternalApp ( wm_strlen ( UnsStr ) + 1, UnsStr );
	    type = 1;
    }
	else
	{
	    wm_sndToneStop( Dest );
	    
		time = wm_osStopTimer ( 1 );
		
		wm_sprintf ( UnsStr, "\r\nSTOP: %d\r\n", 10000 - time);
		wm_osDebugTrace ( 3, UnsStr );
		wm_atSendUnsolicitedExternalApp ( wm_strlen ( UnsStr ) + 1, UnsStr );		
	}


}



/***************************************************************************/
/*  Function   : parse_PreCommandToEmbedded                                */
/*-------------------------------------------------------------------------*/
/*  Object     : treat preparsed command to embedded                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Buffer            | X |   |   |  buffer to treat                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void parse_PreCommandToEmbedded( ascii * Buffer )
{
    // DTMF command
    if ( STR_CMP ( Buffer, "AT+DTMF=" ) )
    {
        
        if (  wm_strlen ( Buffer ) == 10  )
        {		
	        wm_sndDtmfPlay ( WM_SND_DEST_SPEAKER, Buffer[ 8 ], 40, vol );
	        wm_sndDtmfPlay ( WM_SND_DEST_GSM, Buffer[ 8 ], 40, vol );  
	        
	        SND_RSP( "\r\nOK\r\n" ); 
	    }
	    else
	    {
	        SND_RSP( "\r\nERROR\r\n" );	        
	    }
	                 
    }
    
    // TONE command
    else if ( STR_CMP ( Buffer, "AT+TONE=" ) )
    {
        if ( wm_strlen ( Buffer ) <= 13  )
        {
            ascii tone[ 5 ];
            
            wm_strGetParameterString ( tone, Buffer, 1 );
	        wm_sndTonePlay ( Dest, ( u16 ) wm_atoi ( tone ), 40, vol ); 
	        
	        SND_RSP( "\r\nOK\r\n" );
	    }
	    else
	    {
	        SND_RSP( "\r\nERROR\r\n" );	        
	    }
	                 
    }
    
    // Dest command
    else if ( STR_CMP ( Buffer, "AT+DEST=" ) )
    {
        if ( wm_strlen ( Buffer ) == 10  )
        {
            if ( Buffer [ 8 ] == '0' )
            {
                Dest = WM_SND_DEST_SPEAKER;
            }
            else
            {
                Dest = WM_SND_DEST_BUZZER;
            }
	        
	        SND_RSP( "\r\nOK\r\n" );
	    }
	    else
	    {
	        SND_RSP( "\r\nERROR\r\n" );	        
	    }
	                 
    }
    
    // VOL command
    else if ( STR_CMP ( Buffer, "AT+VOL=" ) )
    {
        if ( wm_strlen ( Buffer ) <= 10 )
        {
            ascii volume[ 2 ];

            wm_strGetParameterString ( volume, Buffer, 1 );
	        vol = ( u8 ) wm_atoi ( volume ); 
	        
	        SND_RSP( "\r\nOK\r\n" );  
	    }
	    else
	    {
	        SND_RSP( "\r\nERROR\r\n" );	        
	    }        
    }
    
    // MELO command
    else if ( STR_CMP ( Buffer, "AT+MELO" ) )
    {    
        wm_sndMelodyPlay ( Dest, (u16 *) Melody_Sample, 6, 1, vol);    
    }
    
    else
    {
        /* Other commands : transmit to AT */
        SND_CMD_EXT ( Buffer );
    }
}


/***************************************************************************/
/*  Function   : wm_apmAppliParser                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Customer task body                                        */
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
    switch (pMessage->MsgTyp)
    {
        case WM_AT_UNSOLICITED :
            /* =============== */
            wm_osDebugTrace ( 1, "-> Unsolicited" );
            parse_UnsolicitedToEmbedded ( pMessage->Body.ATUnsolicited.StrData );
        break;
        
        case WM_AT_CMD_PRE_PARSER :
            /* =============== */
            CurrentPort = pMessage->Body.ATCmdPreParser.Source;
            TRACE (( 1, "-> Command from %d", CurrentPort ));
            parse_PreCommandToEmbedded ( pMessage->Body.ATCmdPreParser.StrData );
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
/***************************************************************************/
#define wm_apmCustomStackSize   1024
u32 wm_apmCustomStack [ wm_apmCustomStackSize / 4 ];

const wm_apmTask_t wm_apmTask [] =
{
{ wm_apmCustomStackSize, wm_apmCustomStack, wm_apmAppliInit, wm_apmAppliParser },
{ 0,                     NULL,              NULL,            NULL              },
{ 0,                     NULL,              NULL,            NULL              }
};
