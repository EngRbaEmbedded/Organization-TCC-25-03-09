/********************************************************************************************/
/*  ipcmd.c   -  Copyright Wavecom S.A. (c) 2003                                            */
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
/*  File       : ipcmd.c                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : IP connectivity settings command handlers                 */
/*                                                                         */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\IPConnect\src\ipcmd.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  04.05.04 | DPO    | 1.2            | * New GET_STATE mode               
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.1            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  29.08.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* includes */
/* -------- */

#include "adl_global.h"
#include "ipint.h"



/***************************************************************************/
/*  Function   : ipint_CmdGSMHandler                                       */
/*-------------------------------------------------------------------------*/
/*  Object     : GSM command AT handler                                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             | x |   |   | AT command parameters                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ipint_CmdGSMHandler ( adl_atCmdPreParser_t * paras )
{
    ascii RspStr [ 200 ];
    
    // Switch on command type
    switch ( paras->Type )
    {
        case ADL_CMD_TYPE_TEST :
            wm_sprintf ( RspStr, "\r\n%s: (1-2),(64),(64),(64),(64),(0-255),(0-255),(0-255)\r\n", IP_STR_CMD_GSM + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_READ :
            wm_sprintf ( RspStr, "\r\n%s: %d,\"%s\",\"%s\",\"%s\",\"%s\",%d,%d,%d\r\n",
                         IP_STR_CMD_GSM + 2,
                         ipint_gsmParams.DialSelect,
                         ipint_gsmParams.DialN1,
                         ipint_gsmParams.DialN2,
                         ipint_gsmParams.IspUn,
                         ipint_gsmParams.IspPw,
                         ipint_gsmParams.RedialCount,
                         ipint_gsmParams.RedialDelay,
                         ipint_gsmParams.PhyTimeout );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            s8 TmpReturn;
            ed_dialupSetupParams_t LocalGsmParam;
            ascii * P0 = ADL_GET_PARAM ( paras, 0 ),
                  * P1 = ADL_GET_PARAM ( paras, 1 ),
                  * P2 = ADL_GET_PARAM ( paras, 2 ),
                  * P3 = ADL_GET_PARAM ( paras, 3 ),
                  * P4 = ADL_GET_PARAM ( paras, 4 ),
                  * P5 = ADL_GET_PARAM ( paras, 5 ),
                  * P6 = ADL_GET_PARAM ( paras, 6 ),
                  * P7 = ADL_GET_PARAM ( paras, 7 );
            
            // Copy settings
            wm_memcpy ( ( ascii * ) &LocalGsmParam, ( ascii * ) &ipint_gsmParams, sizeof ( ed_dialupSetupParams_t ) );
            
            // Get DialSelect if set
            if ( P0 && P0[0] )
            {
                TRACE (( ip_TraceLevel, P0 ));
                LocalGsmParam.DialSelect = wm_atoi ( P0 );
            }
            
            // Get DialN1 if set
            if ( P1 && P1[0] )
            {
                TRACE (( ip_TraceLevel, P1 ));
                wm_strcpy ( LocalGsmParam.DialN1, P1 );
            }
            
            // Get DialN2 if set
            if ( P2 && P2[0] )
            {
                TRACE (( ip_TraceLevel, P2 ));
                wm_strcpy ( LocalGsmParam.DialN2, P2 );
            }
            
            // Get IspUn if set
            if ( P3 && P3[0] )
            {
                TRACE (( ip_TraceLevel, P3 ));
                wm_strcpy ( LocalGsmParam.IspUn, P3 );
            }
            
            // Get IspPw if set
            if ( P4 && P4[0] )
            {
                TRACE (( ip_TraceLevel, P4 ));
                wm_strcpy ( LocalGsmParam.IspPw, P4 );
            }
            
            // Get RedialCount if set
            if ( P5 && P5[0] )
            {
                TRACE (( ip_TraceLevel, P5 ));
                LocalGsmParam.RedialCount = wm_atoi ( P5 );
            }
            
            // Get RedialDelay if set
            if ( P6 && P6[0] )
            {
                TRACE (( ip_TraceLevel, P6 ));
                LocalGsmParam.RedialDelay = wm_atoi ( P6 );
            }
            
            // Get PhyTimeout if set
            if ( P7 && P7[0] )
            {
                TRACE (( ip_TraceLevel, P7 ));
                LocalGsmParam.PhyTimeout = wm_atoi ( P7 );
            }
            
            // Set GPRS parameters
            TmpReturn = ed_DialupSetConfig ( &LocalGsmParam );
            TRACE (( ip_TraceLevel, "Set GSM conf : %d", TmpReturn ));
            
            // Check for error
            if ( TmpReturn >= 0 )
            {
                // Update settings
                wm_memcpy ( ( ascii * ) &ipint_gsmParams, ( ascii * ) &LocalGsmParam, sizeof ( ed_dialupSetupParams_t ) );
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
            }
            else
            {
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
    }
}



/***************************************************************************/
/*  Function   : ipint_CmdGPRSHandler                                      */
/*-------------------------------------------------------------------------*/
/*  Object     : GPRS command AT handler                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             | x |   |   | AT command parameters                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ipint_CmdGPRSHandler ( adl_atCmdPreParser_t * paras )
{
    ascii RspStr [ 200 ];
    
    // Switch on command type
    switch ( paras->Type )
    {
        case ADL_CMD_TYPE_TEST :
            wm_sprintf ( RspStr, "\r\n%s: (1-4),(100),(50),(50)\r\n", IP_STR_CMD_GPRS + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_READ :
            wm_sprintf ( RspStr, "\r\n%s: %d,\"%s\",\"%s\",\"%s\"\r\n",
                         IP_STR_CMD_GPRS + 2,
                         ipint_gprsParams.Cid,
                         ipint_gprsParams.ApnServ,
                         ipint_gprsParams.ApnUn,
                         ipint_gprsParams.ApnPw );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            s8 TmpReturn;
            ed_gprsSetupParams_t LocalGprsParam;
            ascii * P0 = ADL_GET_PARAM ( paras, 0 ),
                  * P1 = ADL_GET_PARAM ( paras, 1 ),
                  * P2 = ADL_GET_PARAM ( paras, 2 ),
                  * P3 = ADL_GET_PARAM ( paras, 3 );
            
            // Copy settings
            wm_memcpy ( ( ascii * ) &LocalGprsParam, ( ascii * ) &ipint_gprsParams, sizeof ( ed_gprsSetupParams_t ) );
            
            // Get CID if set
            if ( P0 && P0[0] )
            {
                TRACE (( ip_TraceLevel, P0 ));
                LocalGprsParam.Cid = wm_atoi ( P0 );
            }
            
            // Get APN if set
            if ( P1 && P1[0] )
            {
                TRACE (( ip_TraceLevel, P1 ));
                wm_strcpy ( LocalGprsParam.ApnServ, P1 );
            }
            
            // Get UN if set
            if ( P2 && P2[0] )
            {
                TRACE (( ip_TraceLevel, P2 ));
                wm_strcpy ( LocalGprsParam.ApnUn, P2 );
            }
            
            // Get PW if set
            if ( P3 && P3[0] )
            {
                TRACE (( ip_TraceLevel, P3 ));
                wm_strcpy ( LocalGprsParam.ApnPw, P3 );
            }
            
            // Set GPRS parameters
            TmpReturn = ed_GprsSetConfig ( &LocalGprsParam );
            TRACE (( ip_TraceLevel, "Set GPRS conf : %d", TmpReturn ));
            
            // Check for error
            if ( TmpReturn >= 0 )
            {
                // Update settings
                wm_memcpy ( ( ascii * ) &ipint_gprsParams, ( ascii * ) &LocalGprsParam, sizeof ( ed_gprsSetupParams_t ) );
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
            }
            else
            {
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
    }
}



/***************************************************************************/
/*  Function   : ipint_CmdCONNECTHandler                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : CONNECT command AT handler                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             | x |   |   | AT command parameters                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ipint_CmdCONNECTHandler ( adl_atCmdPreParser_t * paras )
{
    ascii RspStr [ 200 ];
    
    // Switch on command type
    switch ( paras->Type )
    {
        case ADL_CMD_TYPE_TEST :
            wm_sprintf ( RspStr, "\r\n%s: (0-1),(0-1)\r\n", IP_STR_CMD_CONNECT + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_READ :
            wm_sprintf ( RspStr, "\r\n%s: %d,%d\r\n",
                         IP_STR_CMD_CONNECT + 2,
                         ipint_gprsParams.Mode,
                         ipint_connectState );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            u8 ConnectMode = IP_MODE_SET_BEARER, ConnectBearer = IP_BEARER_DEFAULT;
            ascii * P0 = ADL_GET_PARAM ( paras, 0 ),
                  * P1 = ADL_GET_PARAM ( paras, 1 );
            
            // Get Mode if set
            if ( P0 && P0[0] )
            {
                TRACE (( ip_TraceLevel, P0 ));
                ConnectBearer = wm_atoi ( P0 );
            }
            
            // Get Connection start/stop if set
            if ( P1 && P1[0] )
            {
                TRACE (( ip_TraceLevel, P1 ));
                ConnectMode = wm_atoi ( P1 );
            }
            
            // Use connect API
            if ( ip_Connect ( ConnectBearer, ConnectMode ) >= 0 )
            {
                // Set flag for response
                ipint_ConnectCmdFlag = TRUE;
            }
            else
            {
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
    }
}



/***************************************************************************/
/*  Function   : ipint_CmdFTPHandler                                       */
/*-------------------------------------------------------------------------*/
/*  Object     : FTP command AT handler                                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             | x |   |   | AT command parameters                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ipint_CmdFTPHandler ( adl_atCmdPreParser_t * paras )
{
    ascii RspStr [ 200 ];
    
    // Switch on command type
    switch ( paras->Type )
    {
        case ADL_CMD_TYPE_TEST :
            wm_sprintf ( RspStr, "\r\n%s: (0-65535),(\"A\",\"I\"),(120),(64),(64)\r\n", IP_STR_CMD_FTP + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_READ :
            wm_sprintf ( RspStr, "\r\n%s: %d,\"%c\",\"%s\",\"%s\",\"%s\"\r\n",
                         IP_STR_CMD_FTP + 2,
                         ipint_ftpParams.FtpPort,
                         ipint_ftpParams.FtpType,
                         ipint_ftpParams.FtpServ,
                         ipint_ftpParams.FtpUn,
                         ipint_ftpParams.FtpPw );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), RspStr );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            ascii * P0 = ADL_GET_PARAM ( paras, 0 ),
                  * P1 = ADL_GET_PARAM ( paras, 1 ),
                  * P2 = ADL_GET_PARAM ( paras, 2 ),
                  * P3 = ADL_GET_PARAM ( paras, 3 ),
                  * P4 = ADL_GET_PARAM ( paras, 4 );
            
            // Check for error
            if ( ip_FTPSet ( P0, P1, P2, P3, P4 ) >= 0 )
            {
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
            }
            else
            {
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
        }
        break;
    }
}
