/********************************************************************************************/
/*  phone_disp_parallel.c   -  Copyright Wavecom S.A. (c) 2002								*/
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
/*  File       : phone_disp_parallel.c                                     */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Phone_Display_Parallel\src\phone_disp_parallel.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.5            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  23.10.03 | dpo    | 1.4            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.3            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  07.01.03 | dpo    | 1.2            | * Syntax error                     
 * ----------+--------+----------------+-------------------------------------
 *  06.01.03 | dpo    | 1.1            | * Parallel bus CS polarity change  
 * ----------+--------+----------------+-------------------------------------
 *  13.12.02 | dpo    | 1.0            | Initial revision.                  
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
u32 wm_apmCustomStack[ wm_apmCustomStackSize / 4 ];


/***************************************************************************/
/*  Local variables                                                        */
/***************************************************************************/

/* Parallel bus configuration */
wm_busParallelSettings_t ParaBusSettings =
{
    WM_BUS_PARA_LCDEN_AS_CS,        // LCD_EN as Chip Select
    15,                             // Address Setup Time : at least 140 ns
    15,                             // Pulse Duration : at least 230 ns
    WM_BUS_PARA_LCDEN_POL_HIGH,     // Polarity control : high (falling edge)
    0,                              // Not Used
    WM_BUS_PARA_DATA_DIRECT_ORDER   // Direct data order
};

/* Parallel bus handle */
s32 ParaBusHandle;

/* Phone Number to Display */
ascii Phone [ 25 ];

/* Network Name to Display */
ascii Network [ 30 ];

/* Flag for first RING */
bool bFirstRing = FALSE;

/* LCD definitions */
#define DDRAM_ADDRESS   0x80
#define LCD_1ST_LINE    0x00
#define LCD_2ND_LINE    0x40

/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/

void WriteOnLCD ( u8 Length, u8 * Data, bool WriteData )
{
    /* Write one or several bytes to LCD */
    /* As LCD need from 40 to 80 ms to treat an instruction, */
    /* Write bytes one by one, and waits some time           */
    
    u8 i;
    u32 j;
    s32 sResult;
    /* Address : A2 pin set to 0 or 1, according to WriteData Parameter */
    /* other parameters are not used                                    */
    wm_busAccess_t Access = { 0, 0, 0, 0 };
    Access.Address = WriteData ? WM_BUS_PARA_ADDRESS_A2_SET : WM_BUS_PARA_ADDRESS_A2_RESET;
    
    for ( i = 0 ; i < Length ; i++ )
    {
        /* Write on Parallel bus */
        sResult = wm_busWrite ( ParaBusHandle, &Access, ( void * ) ( Data + i ), 1 );
        wm_osDebugTrace ( 2, "Parallel bus write, result : %d", sResult );
        
        /* Wait a little time */
        for ( j = 0 ; j < 1000 ; j++ );
    }
}

void ClearLine ( u8 Pos, u8 Length )
{
    /* Clear requested line, on requested length */
    u8 CommandToWrite = DDRAM_ADDRESS | Pos;

    /* Set Address */
    WriteOnLCD ( 1, &CommandToWrite, FALSE );

    /* Clear Line */
    WriteOnLCD ( Length, "                ", TRUE );

    /* Set Address */
    WriteOnLCD ( 1, &CommandToWrite, FALSE );
}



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
s32 wm_apmAppliInit ( wm_apmInitType_e InitType )
{
    u8 CommandToWrite [ 4 ];
    
    wm_osDebugTrace ( 1, "Phone Number Display on Parallel LCD" );
    
    /* Subscribe to unsolicited responses in broadcast mode */
    wm_atUnsolicitedSubscription( WM_AT_UNSOLICITED_BROADCAST );
    
    /* Subscribe to commands in broadcast mode */
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_BROADCAST );

    /* Set the +WIND indications */
    wm_atSendCommand ( 13, WM_AT_SEND_RSP_TO_EMBEDDED, "at+wind=255\r" );

    /* Set Timer to get the network */
    wm_osStartTimer ( 1, TRUE, 50 );
    
    /* Set LCD Settings */
    /* Open Parallel bus */
    ParaBusHandle = wm_busOpen ( WM_BUS_PARALLEL, WM_BUS_MODE_STANDARD, ( wm_busSettings_u * ) &ParaBusSettings );
    wm_osDebugTrace ( 2, "Parallel bus open, result : %d", ParaBusHandle );
    
    /* Function Set : 8 bits */
    CommandToWrite[ 0 ] = 0x30;
    /* Function Set : 8 bits ; 2 Lines ; 5*7 dot matrix */
    CommandToWrite[ 1 ] = 0x38;
    /* Cursor and Blink On */
    CommandToWrite[ 2 ] = 0x0F;
    /* Clear Display and return home */
    CommandToWrite[ 3 ] = 0x01;
    WriteOnLCD ( 4, CommandToWrite, FALSE );
    
    return OK;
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
        case WM_OS_TIMER :
            /*==================*/
            
            if ( pMessage->Body.OSTimer.Ident == 1 )
            {
                /* Request network in ascii format */
                wm_atSendCommand ( 20, WM_AT_SEND_RSP_TO_EMBEDDED, "at+cops=3,0;+cops?\r" );
            }
        break;
    
        case WM_AT_CMD_PRE_PARSER :
            /*==================*/
            if ( !wm_strnicmp ( pMessage->Body.ATCmdPreParser.StrData, "ath", 3 ) )
            {
                wm_osDebugTrace ( 1, "End of call" );
                bFirstRing = FALSE;
                
                /* Clear first line and return home */
                ClearLine ( LCD_1ST_LINE, ( u8 ) wm_strlen ( Phone ) );
            }
        break;
        
        case WM_AT_RESPONSE : 
            /*==================*/
            if ( !wm_strncmp ( pMessage->Body.ATResponse.StrData, "\r\n+CLCC: ", 7 ) )
            {
                wm_osDebugTrace ( 1, "+CLCC response" );
                
                /* Get phone number */
                wm_strGetParameterString ( Phone, pMessage->Body.ATResponse.StrData, 6 );
                
                /* Set Address */
                WriteOnLCD ( 1, "\x80", FALSE );
                
                /* If Number not present, display string */
                if ( !wm_strlen ( Phone ) )
                {
                    wm_strcpy ( Phone, "Incoming Call" );
                }
                
                /* Trace Number */
                wm_osDebugTrace ( 1, Phone );
                    
                /* Display number */
                WriteOnLCD ( ( u8 ) ( wm_strlen ( Phone ) ), Phone, TRUE );
            }
            else if ( !wm_strncmp ( pMessage->Body.ATResponse.StrData, "\r\n+COPS: ", 7 ) )
            {
                ascii NewNetwork [ 30 ];
                
                wm_osDebugTrace ( 1, "+COPS response" );

                /* Get network */
                wm_strGetParameterString ( NewNetwork, pMessage->Body.ATResponse.StrData, 3 );

                /* Compare Network to current one */
                if ( wm_strcmp ( Network, NewNetwork ) )
                {
                    /* Clear second line and return home */
                    ClearLine ( LCD_2ND_LINE, ( u8 ) wm_strlen ( Network ) );
                    
                    /* Display New Network */
                    wm_strcpy ( Network, NewNetwork );

                    /* Trace New Network */
                    wm_osDebugTrace ( 1, Network );
                    
                    /* Print New Network */
                    WriteOnLCD ( ( u8 ) ( wm_strlen ( Network ) ), Network, TRUE );
                }
            }
        break;
     
        case WM_AT_UNSOLICITED :
            /*=====================*/
            if ( ( !wm_strcmp ( pMessage->Body.ATUnsolicited.StrData, "\r\nRING\r\n" ) )
              && !bFirstRing )
            {
                wm_osDebugTrace ( 1, "Incoming call" );
                bFirstRing = TRUE;
                
                /* Send at+clcc to get the phone number */
                wm_atSendCommand ( 9, WM_AT_SEND_RSP_TO_EMBEDDED, "at+clcc\r" );
            }
            else if ( !wm_strncmp ( pMessage->Body.ATUnsolicited.StrData, "\r\n+WIND: 6,", 11 ) )
            {
                wm_osDebugTrace ( 1, "End of call" );
                bFirstRing = FALSE;
                
                /* Clear first line and return home */
                ClearLine ( LCD_1ST_LINE, ( u8 ) wm_strlen ( Phone ) );
            }
            else if ( !wm_strcmp ( pMessage->Body.ATUnsolicited.StrData, "\r\n+WIND: 0\r\n" ) )
            {
                wm_osDebugTrace ( 1, "No SIM" );
                
                /* Clear Second line and return home */
                ClearLine ( LCD_2ND_LINE, ( u8 ) wm_strlen ( Network ) );

                Network [ 0 ] = 0;
            }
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
{ wm_apmCustomStackSize, wm_apmCustomStack, wm_apmAppliInit, wm_apmAppliParser },
{ 0, NULL, NULL, NULL },
{ 0, NULL, NULL, NULL }
};
