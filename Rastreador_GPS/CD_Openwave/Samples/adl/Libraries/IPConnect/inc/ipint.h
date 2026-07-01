/********************************************************************************************/
/*  ip_int.h   -  Copyright Wavecom S.A. (c) 2003                                           */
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

/****************************************************************************/
/* File    :   ip_int.h                                                     */
/*                                                                          */
/* Scope   :   IP connectivity internal header                              */
/*                                                                          */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\IPConnect\inc\ipint.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  04.05.04 | DPO    | 1.1            | * New GET_STATE mode               
 * ----------+--------+----------------+-------------------------------------
 *  29.08.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __IP_INT_H__
#define __IP_INT_H__


#ifdef __IP_DEF_VARS__
#define DefExtern
#else
#define DefExtern extern
#endif


// IP library headers
#include "ipconnect.h"
#include "ed_gprs.h"
#include "ed_dialup.h"
#include "ed_ftp.h"


/*****************/
/* Vars & Consts */
/*****************/

// Cmd constants
#ifdef __IP_DEF_VARS__
DefExtern const ascii * _IP_STR_CMD_GPRS    =  "AT+IPGPRS";
DefExtern const ascii * _IP_STR_CMD_GSM     =  "AT+IPGSM";
DefExtern const ascii * _IP_STR_CMD_FTP     =  "AT+IPFTP";
DefExtern const ascii * _IP_STR_CMD_CONNECT =  "AT+IPCONNECT";
#else
DefExtern const ascii * _IP_STR_CMD_GPRS;
DefExtern const ascii * _IP_STR_CMD_GSM;
DefExtern const ascii * _IP_STR_CMD_FTP;
DefExtern const ascii * _IP_STR_CMD_CONNECT;
#endif

#define IP_STR_CMD_GPRS     ( ascii * ) _IP_STR_CMD_GPRS
#define IP_STR_CMD_GSM      ( ascii * ) _IP_STR_CMD_GSM
#define IP_STR_CMD_FTP      ( ascii * ) _IP_STR_CMD_FTP
#define IP_STR_CMD_CONNECT  ( ascii * ) _IP_STR_CMD_CONNECT

// Connection Handler
DefExtern ip_ConnectHdlr_f ipint_CHandler;

// GPRS Settings
DefExtern ed_gprsSetupParams_t ipint_gprsParams;

// GSM Settings
DefExtern ed_dialupSetupParams_t ipint_gsmParams;

// FTP server Settings
DefExtern ed_FTPSetupParams_t ipint_ftpParams;

// Connection state
DefExtern u8 ipint_connectState;

// Flag for IPCONNECT command
DefExtern bool ipint_ConnectCmdFlag;


/**************/
/* Prototypes */
/**************/

void ipint_CmdGSMHandler ( adl_atCmdPreParser_t * paras );
void ipint_CmdFTPHandler ( adl_atCmdPreParser_t * paras );
void ipint_CmdGPRSHandler ( adl_atCmdPreParser_t * paras );
void ipint_CmdCONNECTHandler ( adl_atCmdPreParser_t * paras );


#undef DefExtern

#endif // __IP_INT_H__

