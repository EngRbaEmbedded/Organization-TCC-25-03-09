/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_ftp.h $ $Revision: 1.2 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:54 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_ftp.h   -  Copyright eDevice (c) 2003                                                */
/*                                                                                          */
/*                                                                                          */
/* DISCLAIMER OF WARRANTY                                                                   */
/* ======================                                                                   */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by eDevice in relation to the Software of the uses to which it may be put by you,        */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. eDevice shall furthermore be under no obligation           */
/* to provide support of any nature for the Software and the Documentation.                 */
/*                                                                                          */
/* LIMIT OF LIABILITY                                                                       */
/* ==================                                                                       */
/* In no event shall eDevice be liable for any loss or damages whatsoever or howsoever      */
/* caused arising directly or indirectly in connection with this licence, the Software,     */
/* its use or otherwise except to the extent that such liability may not be lawfully        */
/* excluded. Notwithstanding the generality of the foregoing, eDevice expressly             */
/* excludes liability for indirect, special, incidental or consequential loss or damage     */
/* which may arise in respect of the Software or its use, or in respect of other equipment  */
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.  */
/*                                                                                          */
/********************************************************************************************/
//*****************************************************************************
//
//                         e d _ f t p . h
//
//  FTP services interface.
//
//                                                  Created CB May/19/2003
//                                                                        
// Copyright 2003 eDevice, Inc.PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.
//*****************************************************************************

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  May.21.03| CB     | 00.01          | Initial revision.                  
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_FTP_H__
#define __ED_FTP_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define FTP_STRMAXSIZE      120 // Max string length.

#define FTP_AUTHSTRMAXSIZE  64  // Max string length for authentication strings

enum {
  ED_FTP_MODE_ACTIVE,
  ED_FTP_MODE_PASSIVE
};

/**************/
/* Types      */
/**************/

// FTP settings structure.
typedef struct
{
  u16   FtpPort;                      // FTP server control port number.
  u8    FtpMode;                      // Mode active (default) or passive
  ascii FtpType;                      // File transfer type. 
                                      // (A: ascii, I: binary).
  ascii FtpServ[FTP_STRMAXSIZE+1];    // FTP server address in dotted-decimal 
                                      // notation or alphanumeric ascii text 
                                      // string if DNS is available (up to 
                                      // FTP_STRMAXSIZE characters).
  ascii FtpUn[FTP_AUTHSTRMAXSIZE+1];  // FTP user name.
  ascii FtpPw[FTP_AUTHSTRMAXSIZE+1];  // FTP password associated with FtpUn.
}ed_FTPSetupParams_t;


// FTP get specific parameters structure.
typedef struct
{
  ascii FtpGetFilename[FTP_STRMAXSIZE+1]; // Name of the file to download from 
                                          // the server.
  ascii FtpGetPath[FTP_STRMAXSIZE+1];     // Directory path on the server where
                                          // the file to download is.
}ed_FTPGetFileParams_t;


// FTP put specific parameters structure.
typedef struct
{
  ascii FtpPutFilename[FTP_STRMAXSIZE+1]; // Name of the file to upload to the 
                                          // server.
  ascii FtpPutPath[FTP_STRMAXSIZE+1];     // Directory path on the server where
                                          // the file is to be uploaded to.
}ed_FTPPutFileParams_t;



/**************/
/* Prototypes */
/**************/

/*****************************************************************************/
/*  Function   : ed_FTPSetConfig                                             */
/*---------------------------------------------------------------------------*/
/*  Object     : Set the global FTP settings.                                */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL   */
/*                                  pointer).                                */
/*               ED_ERR_PARAM_BAD_VALUE one of the parameters has an         */
/*                                      invalid value.                       */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too   */
/*                                     long.                                 */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.                 */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            | x |   |   | Settings parameter                       */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPSetConfig( ed_FTPSetupParams_t *Params );


/*****************************************************************************/
/*  Function   : ed_FTPGetConfig                                             */
/*---------------------------------------------------------------------------*/
/*  Object     : Get the global FTP settings.                                */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            |   | x |   | Settings parameters                      */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPGetConfig( ed_FTPSetupParams_t *Params ); 


/*****************************************************************************/
/*  Function   : ed_FTPGetFileSetConfig                                      */
/*---------------------------------------------------------------------------*/
/*  Object     : Set the ed_FTPGet settings.                                 */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL   */
/*                                  pointer).                                */
/*               ED_ERR_PARAM_BAD_VALUE one of the parameters has an         */
/*                                      invalid value.                       */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too   */
/*                                     long.                                 */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.                 */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            | x |   |   | Settings parameter                       */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPGetFileSetConfig( ed_FTPGetFileParams_t *Params );


/*****************************************************************************/
/*  Function   : ed_FTPGetFileGetConfig                                      */
/*---------------------------------------------------------------------------*/
/*  Object     : Get the ed_FTPGet settings.                                 */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            |   | x |   | Settings parameters                      */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPGetFileGetConfig( ed_FTPGetFileParams_t *Params );


/*****************************************************************************/
/*  Function   : ed_FTPPutFileSetConfig                                      */
/*---------------------------------------------------------------------------*/
/*  Object     : Set the ed_FTPPut settings.                                 */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL   */
/*                                  pointer).                                */
/*               ED_ERR_PARAM_BAD_VALUE one of the parameters has an         */
/*                                      invalid value.                       */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too   */
/*                                     long.                                 */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.                 */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            | x |   |   | Settings parameter                       */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPPutFileSetConfig( ed_FTPPutFileParams_t *Params );


/*****************************************************************************/
/*  Function   : ed_FTPPutFileGetConfig                                      */
/*---------------------------------------------------------------------------*/
/*  Object     : Get the ed_FTPPut settings.                                 */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  Params            |   | x |   | Settings parameters                      */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPPutFileGetConfig( ed_FTPPutFileParams_t *Params );
  
  
/*****************************************************************************/
/*  Function   : ed_FTPGet                                                   */
/*---------------------------------------------------------------------------*/
/*  Object     : Initiate the retrieval of a file(which name is specified in */
/*               the ed_FTPGet specific settings) from a FTP server.         */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if one of the input parameter is         */
/*                                  invalid.                                 */
/*               ED_ERR_STACK_BAD_CONFIG: Bad parameter configuration to     */
/*                                        get a file.                        */
/*               ED_ERR_PHY_NOT_ACTIVATED the eDLib network connection is    */
/*                                        not active.                        */
/*               ED_ERR_STACK_BUSY one of the eDLib services is already      */
/*                                 active.                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib    */
/*                    |   |   |   | once the FTP connection is opened,       */
/*                    |   |   |   | or once the file is fully retrieved,     */
/*                    |   |   |   | or if an error occurs.                   */
/*  pfDataHnd         | x |   |   | Data transfer callback called by the     */
/*                    |   |   |   | eDLib to give the file content to the    */
/*                    |   |   |   | eDLib user and to signify the end of the */
/*                    |   |   |   | transfer.                                */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPGet( ed_ResponseCbk_f pfResponseCbk, ed_DataHandler_f pfDataHnd );


/*****************************************************************************/
/*  Function   : ed_FTPPut                                                   */
/*---------------------------------------------------------------------------*/
/*  Object     : Initiate the upload of a file(which name is specified in    */
/*               the ed_FTPPut specific settings) to a FTP server.           */
/*                                                                           */
/*  Return     : 0 on success                                                */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                               */
/*                     if the TCP/IP service is not supported by             */
/*                               the product.                                */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init   */
/*                               function ed_Init() has not been called.     */
/*               ED_ERR_INVALID_ARG if one of the input parameter is         */
/*                                  invalid.                                 */
/*               ED_ERR_STACK_BAD_CONFIG: Bad parameter configuration to     */
/*                                        upload a file.                     */
/*               ED_ERR_PHY_NOT_ACTIVATED the eDLib network connection is    */
/*                                        not active.                        */
/*               ED_ERR_STACK_BUSY one of the eDLib services is already      */
/*                                 active.                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                             */
/*--------------------+---+---+---+------------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib    */
/*                    |   |   |   | once the file transfer starts            */
/*                    |   |   |   | or once the file is fully sent           */
/*                    |   |   |   | or if an error occurs.                   */
/*  pfDataRequest     | x |   |   | Data transfer callback called by the     */
/*                    |   |   |   | eDLib everytime it can send new data     */
/*                    |   |   |   | to the FTP server.                       */
/*--------------------+---+---+---+------------------------------------------*/
/*****************************************************************************/
s8 ed_FTPPut( ed_ResponseCbk_f pfResponseCbk, ed_DataRequest_f pfDataRequest );



#endif // __ED_FTP_H__

//*** END OF FILE *************************************************************