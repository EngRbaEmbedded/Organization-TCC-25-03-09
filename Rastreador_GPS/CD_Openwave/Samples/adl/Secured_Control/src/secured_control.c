/********************************************************************************************/
/*  secured_control.c   -  Copyright Wavecom S.A. (c) 2003                                  */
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
/*  File       : secured_control.c                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Secured_Control\src\secured_control.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  30.07.04 | DPO    | 1.5            | * Add suspend mode                 
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.4            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.3            | * New Multi-App process            
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.2            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.1            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  21.07.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* Includes */
/* -------- */

#include "adl_global.h"
#include "multi_app.h"


/* --------- */
/* Constants */
/* --------- */
#define SC_PASSWORD_LENGTH 20

static const ascii * sc_NameBuffer = "Wavecom Secured Control";
static const ascii * SC_CMD_START = "at+SECSTART";
static const ascii * _SC_CMD_PASSWORD = "at+PASSWORD";

#define SC_CMD_PASSWORD     (ascii*)(_SC_CMD_PASSWORD)

// Password Object ID
#define sc_PasswordObjID    1

/* --------- */
/* Variables */
/* --------- */
static u8  sc_TraceLevel;                              // Trace Level defined on entry point
static ascii sc_Password [ SC_PASSWORD_LENGTH + 1 ];   // Safe mode password




/* Safe mode handler */
bool sc_safeHandler ( adl_safeCmdType_e CmdType, adl_atCmdPreParser_t * paras )
{
    bool bReturn = TRUE;
    
    /* Switch on event type */
    switch ( CmdType )
    {
        case ADL_SAFE_CMD_WDWL_READ :
        case ADL_SAFE_CMD_WOPEN_START :
        case ADL_SAFE_CMD_WOPEN_GET_VERSION :
        case ADL_SAFE_CMD_WOPEN_ERASE_OBJ :
        case ADL_SAFE_CMD_WOPEN_ERASE_APP :
        case ADL_SAFE_CMD_WOPEN_READ :
        case ADL_SAFE_CMD_WOPEN_TEST :
            TRACE (( sc_TraceLevel, "Event allowed by app" ));
        break;
        
        case ADL_SAFE_CMD_WDWL :
        case ADL_SAFE_CMD_WOPEN_STOP :
        case ADL_SAFE_CMD_WOPEN_SUSPEND_APP :
            TRACE (( sc_TraceLevel, "Download or Stop app not allowed" ));
            adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            bReturn = FALSE;
        break;
        
        case ADL_SAFE_CMD_WDWL_OTHER :
        case ADL_SAFE_CMD_WOPEN_OTHER :
        {
            u8 PswdParamId = ( ( CmdType == ADL_SAFE_CMD_WDWL_OTHER ) ? 0 : 1 );
            u8 WopenMode = wm_atoi ( ADL_GET_PARAM ( paras, 0 ) );
            TRACE (( sc_TraceLevel, "Parse command for password" ));
            bReturn = FALSE;
            
            /* Check param */
            if ( ( paras->NbPara != ( PswdParamId + 1 ) )   // param nb error
              || ( ( CmdType == ADL_SAFE_CMD_WOPEN_OTHER )  // WOPEN first param error ( != 0 or != 5 )
                && ( WopenMode != 0 ) && ( WopenMode != 5 ) )
                                                            // password length
              || ( wm_strlen ( ADL_GET_PARAM ( paras, PswdParamId ) ) > SC_PASSWORD_LENGTH ) )
            {
                /* Param error */
                TRACE (( sc_TraceLevel, "param error" ));
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                break;
            }
            
            /* Check password */
            if ( wm_strcmp ( ADL_GET_PARAM ( paras, PswdParamId ), sc_Password ) )
            {
                /* Password error */
                TRACE (( sc_TraceLevel, "password error" ));
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                break;
            }
            
            /* Send command */
            if ( CmdType == ADL_SAFE_CMD_WDWL_OTHER )
            {
                /* Download */
                adl_safeRunCommand ( ADL_SAFE_CMD_WDWL, NULL );
            }
            else
            {
                if ( WopenMode )
                {
                    /* Suspend app */
                    adl_safeRunCommand ( ADL_SAFE_CMD_WOPEN_SUSPEND_APP, NULL );
                }
                else
                {
                    /* Stop app */
                    adl_safeRunCommand ( ADL_SAFE_CMD_WOPEN_STOP, NULL );
                }
            }
        }
        break;
    }
    
    return bReturn;
}



/* AT+PASSWORD command handler */
void sc_cmdPASSWORDHandler ( adl_atCmdPreParser_t * param )
{
    /* Switch on command type */
    switch ( param->Type )
    {
        case ADL_CMD_TYPE_PARA :
            /* Param command */
            
            /* Check parameters */
            if ( ( wm_strlen ( ADL_GET_PARAM ( param, 0 ) ) > SC_PASSWORD_LENGTH )
              || ( wm_strlen ( ADL_GET_PARAM ( param, 1 ) ) > SC_PASSWORD_LENGTH ) )
            {
                /* Length error */
                TRACE (( sc_TraceLevel, "param length error" ));
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                break;
            }
            
            /* Check password */
            if ( wm_strcmp ( ADL_GET_PARAM ( param, 0 ), sc_Password ) )
            {
                /* Password error */
                TRACE (( sc_TraceLevel, "password error" ));
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                break;
            }
            
            /* Update password */
            wm_strcpy ( sc_Password, ADL_GET_PARAM ( param, 1 ) );
            adl_flhWrite ( sc_NameBuffer, sc_PasswordObjID, ( u16 ) ( wm_strlen ( sc_Password ) + 1 ), sc_Password );
            
            TRACE (( sc_TraceLevel, "new password" ));
            TRACE (( sc_TraceLevel, sc_Password ));
            
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_TEST :
        {
            /* Test command */
            ascii RspStr [ 40 ];
            wm_sprintf ( RspStr, "\r\n%s: (%d),(%d)\r\n", SC_CMD_PASSWORD + 2, SC_PASSWORD_LENGTH, SC_PASSWORD_LENGTH );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
    }
}



/* Start Application Function */
bool sc_run ( u8 Port )
{
    s32 ObjLen;
    ascii ObjPassword [ SC_PASSWORD_LENGTH + 1 ];
    
    TRACE (( sc_TraceLevel, "Start Secured Control application" ));
    
    /* Subscribe to Safe mode service */
    /* WDWL option : 1 parameter */
    /* WOPEN option : 2 parameters */
    adl_safeSubscribe ( ADL_CMD_TYPE_PARA | 0x11, 0x22, sc_safeHandler );
    
    /* Subscribe to password command */
    adl_atCmdSubscribe ( SC_CMD_PASSWORD, sc_cmdPASSWORDHandler, ADL_CMD_TYPE_PARA | 0x0022 | ADL_CMD_TYPE_TEST );
    
    /* Init password */
    if ( ( ( ObjLen = adl_flhExist ( sc_NameBuffer, sc_PasswordObjID ) ) <= 0 ) // Obj len is null
      || ( ObjLen > ( SC_PASSWORD_LENGTH + 1 ) )                // Obj len is too big
      || adl_flhRead ( sc_NameBuffer, sc_PasswordObjID, ObjLen, ObjPassword )   // Read error
      || ObjPassword [ ObjLen - 1 ] )                           // Last char is not \0
    {
        TRACE (( sc_TraceLevel, "ObjLen : %d ; ObjPassword [ ObjLen - 1 ] : %d ; adl_flhRead : %d", ObjLen, ObjPassword [ ObjLen - 1 ], adl_flhRead ( sc_NameBuffer, sc_PasswordObjID, ObjLen, ObjPassword ) ));
        
        /* Object does not exist or is corrupted */
        TRACE (( sc_TraceLevel, "Default password :" ));
        wm_strcpy ( sc_Password, "openat" );
    }
    else
    {
        /* Password read from flash */
        TRACE (( sc_TraceLevel, "Password read from flash :" ));
        wm_strcpy ( sc_Password, ObjPassword );
    }
    TRACE (( sc_TraceLevel, sc_Password ));
    
    return TRUE;
}


/* Stop Application Function */
void sc_stop ( void )
{
    TRACE (( sc_TraceLevel, "Stop Secured Control application" ));
    
    /* Unsubscribe from Safe mode service */
    adl_safeUnsubscribe ( sc_safeHandler );
    
    /* Unsubscribe from password command */
    adl_atCmdUnSubscribe ( SC_CMD_PASSWORD, sc_cmdPASSWORDHandler );
}


/***************************************************************************/
/*  Function   : sc_init                                                   */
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
void sc_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    sc_TraceLevel = ApplicationData->AppTrcID;
    
    TRACE (( sc_TraceLevel, "Secured Control sample init" ));
    TRACE (( sc_TraceLevel, __DATE__ ));
    TRACE (( sc_TraceLevel, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = sc_NameBuffer;
    ApplicationData->AppCmd = SC_CMD_START;
    ApplicationData->ObjRange = sc_PasswordObjID;
    ApplicationData->AppStart = sc_run;
    ApplicationData->AppStop =  sc_stop;
}
