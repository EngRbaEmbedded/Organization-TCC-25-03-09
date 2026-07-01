/********************************************************************************************/
/*  ipconnect.h   -  Copyright Wavecom S.A. (c) 2003                                        */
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
/* File    :   ipconnect.h                                                  */
/*                                                                          */
/* Scope   :   IP connectivity settings functions                           */
/*                                                                          */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\IPConnect\itf\ipconnect.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  04.05.04 | DPO    | 1.1            | * New GET_STATE mode               
 * ----------+--------+----------------+-------------------------------------
 *  29.08.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __IP_CONNECT_H__
#define __IP_CONNECT_H__


// IP library headers
#include "ed_common.h"
#include "ed_msgcodes.h"


/***************/
/* Trace Level */
/***************/
extern u8 ip_TraceLevel;

/**********************/
/* Connection Handler */
/**********************/
typedef ed_ResponseCbk_f ip_ConnectHdlr_f;

/****************/
/* Data Handler */
/****************/
typedef ed_DataHandler_f ip_DataHdlr_f;

/************************/
/* Data Request Handler */
/************************/
typedef ed_DataRequest_f ip_DataReqHdlr_f;


/*************/
/* Constants */
/*************/

// Connection bearer
enum
{
    IP_BEARER_GSM,
    IP_BEARER_GPRS,
    IP_BEARER_DEFAULT
};

// Connection mode
enum
{
    IP_MODE_DISCONNECT,
    IP_MODE_CONNECT,
    IP_MODE_DISCONNECTING,
    IP_MODE_CONNECTING,
    IP_MODE_SET_BEARER,
    IP_MODE_GET_STATE
};

// FTP modes
enum
{
    IP_FTP_MODE_GET,
    IP_FTP_MODE_PUT
};


/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ip_Subscribe                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Subscribe to the IP interface library                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  CHandler          | x |   |   | IP connection handler                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_Subscribe ( ip_ConnectHdlr_f CHandler );

/***************************************************************************/
/*  Function   : ip_Unsubscribe                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Unsubscribe from the IP interface library                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ip_Unsubscribe ( void );

/***************************************************************************/
/*  Function   : ip_Connect                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Connect/Disconnect to/from the Internet                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Bearer            | x |   |   | Used bearer for connection             */
/*--------------------+---+---+---+----------------------------------------*/
/*  Mode              | x |   |   | Connect or Disconnect                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_Connect ( u8 Bearer, u8 Mode );

/***************************************************************************/
/*  Function   : ip_FTPSet                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : FTP Parameters Set process                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpPort           | x |   |   | FTP server port                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpType           | x |   |   | FTP server type                        */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpServ           | x |   |   | FTP server URL / IP                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpUn             | x |   |   | FTP server User Name                   */
/*--------------------+---+---+---+----------------------------------------*/
/*  FtpPw             | x |   |   | FTP server Password                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_FTPSet ( ascii * FtpPort, ascii * FtpType, ascii * FtpServ, ascii * FtpUn, ascii * FtpPw );

/***************************************************************************/
/*  Function   : ip_FTPGet                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : FTP Get process                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  FilePath          | x |   |   | FilePath on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  FileName          | x |   |   | FileName on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  CtrlHdlr          | x |   |   | FTP connection handler                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  DataHdlr          | x |   |   | FTP data handler                       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_FTPGet ( ascii * FilePath, ascii * FileName, ip_ConnectHdlr_f CtrlHdlr, ip_DataHdlr_f DataHdlr );

/***************************************************************************/
/*  Function   : ip_FTPPut                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : FTP Put process                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  FilePath          | x |   |   | FilePath on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  FileName          | x |   |   | FileName on the server                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  CtrlHdlr          | x |   |   | FTP connection handler                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  DataHdlr          | x |   |   | FTP data request handler               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ip_FTPPut ( ascii * FilePath, ascii * FileName, ip_ConnectHdlr_f CtrlHdlr, ip_DataReqHdlr_f DataHdlr );

#endif // __IP_CONNECT_H__

