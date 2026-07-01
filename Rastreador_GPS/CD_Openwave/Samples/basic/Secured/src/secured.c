/********************************************************************************************/
/*  secured.c   -  Copyright Wavecom S.A. (c) 2003											*/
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
/*  File       : secured.c                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : secured Open-AT application                               */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\Secured\src\secured.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-tasks update               
 * ----------+--------+----------------+-------------------------------------
 *  23.10.03 | dpo    | 1.2            | * Update for Open-AT V3            
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.1            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  17.07.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

#define __AT_SEND_VAR__
#include "at_send.h"
#undef __AT_SEND_VAR__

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
#define OPEN_MODE_NO_INIT   0xFF
#define OPEN_MODE_ERROR     0xFE

#define OBJ_PASSWORD_ID     0x20

ascii CmdPassword [ 21 ];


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
    s32 PswdLen;
    
    wm_osDebugTrace ( 1, "Secured Open-AT application" );

    // Subscribe to pre-parsed commands
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_EMBEDDED_TREATMENT );
    
    // Subscribe to Open-AT control commands
    wm_atCmdPreParserSubscribe ( WM_AT_CMD_PRE_APP_CONTROL_EMBEDDED );
    
    // Get password
    if ( ( PswdLen = wm_osGetLenFlashData ( OBJ_PASSWORD_ID ) ) > 0 )
    {
        /* Read stored password */
        wm_osReadFlashData ( OBJ_PASSWORD_ID, ( u16 ) ( PswdLen ), CmdPassword );
        wm_osDebugTrace ( 1, "Read Password from flash" );
        
        /* Check '0' char */
        if ( CmdPassword [ PswdLen - 1 ] != 0 )
        {
            wm_osDebugTrace ( 1, "Flash Password corrupted" );
            CmdPassword [ 0 ] = 0;
        }
    }
    if ( ! CmdPassword [ 0 ] )
    {
        // Default password
        wm_osDebugTrace ( 1, "Default password" );
        wm_strcpy ( CmdPassword, "openat" );
    }
    wm_osDebugTrace ( 1, "Password :" );
    wm_osDebugTrace ( 1, CmdPassword );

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
/*  Message           |   |   |   |  Message sent by real time kernel      */
/***************************************************************************/
s32 wm_apmAppliParser ( wm_apmMsg_t * pMessage )
{
    ascii * StrCmd;
    wm_osDebugTrace ( 1, "Embedded Application Parser" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_AT_CMD_PRE_PARSER :
            /*=====================*/
            CurrentPort = pMessage->Body.ATCmdPreParser.Source;
            wm_osDebugTrace ( 1, "Embedded : WM_AT_CMD_PRE_PARSER from %d", CurrentPort );
            StrCmd = pMessage->Body.ATCmdPreParser.StrData;
            
            // Check command type
            if ( ( !wm_strnicmp ( "AT+WOPEN=", StrCmd, 9 )
                && ( StrCmd[ 9 ] != '?' ) )
              || ( !wm_strnicmp ( "AT+WDWL", StrCmd, 7 )
                && ( StrCmd[ 7 ] != '?' ) ) )
            {
                /* +WOPEN or +WDWL command */
                u8 OpenMode = OPEN_MODE_NO_INIT;
                ascii Password [ 21 ], Tmp [ 5 ], Cmd [ 20 ];
                
                wm_osDebugTrace ( 1, "+WOPEN or +WDWL command" );
                
                /* Get Parameters */
                if ( ( StrCmd[ 4 ] == 'D' )
                  || ( StrCmd[ 4 ] == 'd' ) )
                {
                    /* WDWL */
                    /* Get Password */
                    if ( ! wm_strGetParameterString ( Password, StrCmd, 1 ) )
                    {
                        Password [ 0 ] = 0;
                    }
                }
                else
                {
                    /* WOPEN */
                    /* Get Open mode */
                    if ( wm_strGetParameterString ( Tmp, StrCmd, 1 ) )
                    {
                        OpenMode = wm_atoi ( Tmp );
                        /* Check OpenMode value */
                        if ( OpenMode > 4 )
                        {
                            OpenMode = OPEN_MODE_ERROR;
                        }
                    }
                    else
                    {
                        OpenMode = OPEN_MODE_ERROR;
                    }
                    /* Get Password */
                    if ( ! wm_strGetParameterString ( Password, StrCmd, 2 ) )
                    {
                        Password [ 0 ] = 0;
                    }
                }
                wm_osDebugTrace ( 1, "Open Mode : %d ; Password :", OpenMode );
                wm_osDebugTrace ( 1, Password );
                
                /* Check Parameters */
                if ( ( !Password [ 0 ] )
                  || ( OpenMode == OPEN_MODE_ERROR ) )
                {
                    /* Parameter Error */
                    wm_osDebugTrace ( 1, "Param error" );
                    SND_RSP ( "\r\nPARAM ERROR\r\n" );
                    return OK;
                }
                
                /* Check Password */
                if ( wm_strcmp ( Password, CmdPassword ) )
                {
                    /* Password Error */
                    wm_osDebugTrace ( 1, "Bad password" );
                    SND_RSP ( "\r\nPASSWORD ERROR\r\n" );
                    return OK;
                }
                
                /* Forward command */
                if ( OpenMode == OPEN_MODE_NO_INIT )
                {
                    wm_strcpy ( Cmd, "at+wdwl\r" );
                }
                else
                {
                    wm_sprintf ( Cmd, "at+wopen=%d\r", OpenMode );
                }
                wm_osDebugTrace ( 1, "Forward command" );
                SND_CMD_EXT ( Cmd );
            }
            else if ( !wm_strnicmp ( "AT+PASSWORD=", StrCmd, 12 ) )
            {
                /* Change password command */
                ascii OldPassword [ 21 ], Password [ 21 ];
                
                wm_osDebugTrace ( 1, "Change password" );
                
                /* Get Parameters */
                if ( ! wm_strGetParameterString ( OldPassword, StrCmd, 1 ) )
                {
                    OldPassword [ 0 ] = 0;
                }
                if ( ! wm_strGetParameterString ( Password, StrCmd, 2 ) )
                {
                    Password [ 0 ] = 0;
                }
                
                /* Check parameters */
                if ( !OldPassword[ 0 ] || !Password[ 0 ] )
                {
                    /* Parameter Error */
                    wm_osDebugTrace ( 1, "Param error" );
                    SND_RSP ( "\r\nPARAM ERROR\r\n" );
                    return OK;
                }
                
                /* Check Password */
                if ( wm_strcmp ( OldPassword, CmdPassword ) )
                {
                    /* Password Error */
                    wm_osDebugTrace ( 1, "Bad password" );
                    wm_osDebugTrace ( 1, OldPassword );
                    SND_RSP ( "\r\nPASSWORD ERROR\r\n" );
                    return OK;
                }
                
                /* Change Password */
                wm_osDebugTrace ( 1, "New password" );
                wm_osDebugTrace ( 1, Password );
                wm_osWriteFlashData ( OBJ_PASSWORD_ID, ( u16 ) ( wm_strlen ( Password ) + 1 ), Password );
                wm_strcpy ( CmdPassword, Password );
                
                SND_RSP ( "\r\nOK\r\n" );
            }
            else
            {
                /* Forward command */
                wm_osDebugTrace ( 1, "Other command : just forward" );
                SND_CMD_EXT ( StrCmd );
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
