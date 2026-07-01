/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_smtp.h $ $Revision: 1.1 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:56 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_smtp.h   -  Copyright eDevice (c) 2003                                               */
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
/****************************************************************************************/
/*                                                                                      */
/*                         e d _ s m t p . h                                            */
/*                                                                                      */
/*  SMTP e-mail services interface.                                                     */
/*                                                                                      */
/*                                                            Created CB Apr/28/2003    */
/*                                                                                      */
/* Copyright  2003 eDevice, Inc.  PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.      */
/****************************************************************************************/

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  Apr.28.03| CB     | 00.01          | Initial revision.                  
 *  Aug.26.03| OJ     | 00.02          | Added ed_emailAddrParam_t type     
 *           |        |                | and ed_EmailAddrSet, ed_EmailAddrGet 
 *           |        |                | API
 *  May.09.05| OJ     | 00.02          | Updated for eDlib V3.02
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_SMTP_H__
#define __ED_SMTP_H__


#include "wm_types.h"   // Wavecom types definitions
#include "ed_common.h"  // Shared eDLib SPI definitions.


/*************/
/* Constants */
/*************/

#define SMTP_STRMAXSIZE     120 // Max string length.

#define SMTP_AUTHSTRMAXSIZE 64  // Max string length for authentication strings.



/**************/
/* Types      */
/**************/

// Pre-recorded e-mail messages settings structure.
typedef struct 
{
  u8    Id;                       // Identifier of the pre-recorded message. 
                                  // Possible values: [1,3]
  ascii CcRec[SMTP_STRMAXSIZE+1]; // Carbon copy setting (up to SMTP_STRMAXSIZE characters).
  ascii Rec[SMTP_STRMAXSIZE+1];   // Recipient setting (up to SMTP_STRMAXSIZE characters).
  ascii Subj[SMTP_STRMAXSIZE+1];  // Subject setting (up to SMTP_STRMAXSIZE characters).
  ascii Body[SMTP_STRMAXSIZE+1];  // e-mail pre-recorded body (up to SMTP_STRMAXSIZE 
                                  // characters).
}ed_emailSetupParams_t;

typedef struct 
{
  u8    Id;                       // Identifier of the pre-recorded message. 
  u8    MailAddrIdx;              // Email address rank into the address list
  ascii MailAddr[SMTP_STRMAXSIZE+1]; // email address
}ed_emailAddrParams_t;


// Global SMTP e-mail settings structure.
typedef struct
{
  u16   SmtpPort;                       // SMTP server port number.
  ascii SmtpServ[SMTP_STRMAXSIZE+1];    // SMTP server address in dotted-decimal notation
                                        // or alphanumeric ascii text string if DNS is 
                                        // available (up to SMTP_STRMAXSIZE characters).
  ascii Domain[SMTP_STRMAXSIZE+1];      // Sender domain name.
  ascii SmtpUn[SMTP_AUTHSTRMAXSIZE+1];  // SMTP user name.
  ascii SmtpPw[SMTP_AUTHSTRMAXSIZE+1];  // SMTP password associated with the SmtpUn field.
  ascii SenderName[SMTP_STRMAXSIZE+1];  // Sender name.
  ascii SenderAddr[SMTP_STRMAXSIZE+1];  // Sender e-mail address.
}ed_SMTPSetupParams_t;



/**************/
/* Prototypes */
/**************/

/***************************************************************************/
/*  Function   : ed_EmailSetConfig                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Set one of the three pre-recorded e-mail message settings */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL */
/*                                  pointer).                              */
/*               ED_ERR_PARAM_BAD_VALUE The input Params->Id field value   */
/*                                      is invalid.                        */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too */
/*                                     long.                               */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.               */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x |   |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_EmailSetConfig( ed_emailSetupParams_t *Params );


/***************************************************************************/
/*  Function   : ed_EmailGetConfig                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Get one of the three pre-recorded e-mail message settings */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)*/
/*               ED_ERR_PARAM_BAD_VALUE The input Params->Id field value   */
/*                                      is invalid.                        */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x | x |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_EmailGetConfig( ed_emailSetupParams_t *Params );

/***************************************************************************/
/*  Function   : ed_EmailAddrSet                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Set one of the three pre-recorded e-mail recipient        */
/*                settings                                                 */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL */
/*                                  pointer).                              */
/*               ED_ERR_PARAM_BAD_VALUE The input Params->Id field value   */
/*                                      is invalid.                        */
/*               ED_ERR_PARAM_BAD_MAILIDX The input Params->MailAddrIdx    */
/*                                      field value is invalid.            */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too */
/*                                     long.                               */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed. Some          */
/*                                      parameters may have been updated,  */
/*                                      while others not.                  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x |   |   | Settings parameter                     */
/*  bRecCcRecSwitch   | x |   |   | Rec or CcRec selection                 */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_EmailAddrSet( ed_emailAddrParams_t *Params, bool bRecCcRecSwitch );

/***************************************************************************/
/*  Function   : ed_EmailAddrGet                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Get one of the three pre-recorded e-mail recipient        */
/*                settings                                                 */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL */
/*                                  pointer).                              */
/*               ED_ERR_PARAM_BAD_VALUE The input Params->Id field value   */
/*                                      is invalid.                        */
/*               ED_ERR_PARAM_BAD_MAILIDX The input Params->MailAddrIdx    */
/*                                      field value is invalid.            */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too */
/*                                     long.                               */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed. Some          */
/*                                      parameters may have been updated,  */
/*                                      while others not.                  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x | x |   | Settings parameter                     */
/*  bRecCcRecSwitch   | x |   |   | Rec or CcRec selection                 */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_EmailAddrGet( ed_emailAddrParams_t *Params, bool bRecCcRecSwitch );


/***************************************************************************/
/*  Function   : ed_SMTPSetConfig                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Set the global SMTP e-mail settings.                      */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL */
/*                                  pointer).                              */
/*               ED_ERR_PARAM_BAD_VALUE one of the parameters has an       */
/*                                      invalid value.                     */
/*               ED_ERR_PARAM_TOO_LONG one of the string parameters is too */
/*                                     long.                               */
/*               ED_ERR_PARAM_WRITE_E2P EEPROM write failed.               */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            | x |   |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_SMTPSetConfig( ed_SMTPSetupParams_t *Params );


/***************************************************************************/
/*  Function   : ed_SMTPGetConfig                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : Get the global SMTP e-mail settings.                      */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input parameter is invalid(NULL)*/
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Params            |   | x |   | Settings parameter                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_SMTPGetConfig( ed_SMTPSetupParams_t *Params );



/***************************************************************************/
/*  Function   : ed_SendMail                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Send one of the pre-recorded e-mail messages.             */
/*                                                                         */
/*  Return     : OK on success                                             */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if the input pfResponseCbk is invalid  */
/*                                  (NULL pointer).                        */
/*               ED_ERR_PARAM_BAD_VALUE The input Id parameter value is    */
/*                                      invalid.                           */
/*               ED_ERR_STACK_BAD_CONFIG: Bad parameter configuration to   */
/*                                        send an email.                   */
/*               ED_ERR_PHY_NOT_ACTIVATED the eDLib network connection is  */
/*                                        not active.                      */
/*               ED_ERR_STACK_BUSY one of the eDLib services is already    */
/*                                 active.                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Id                | x |   |   | Pre-recorded e-mail message id[1,3]    */
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib  */
/*                    |   |   |   | once the e-mail is sent or if an error */
/*                    |   |   |   | occurs.                                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_SendMail( u8 Id, ed_ResponseCbk_f pfResponseCbk );



/***************************************************************************/
/*  Function   : ed_PutMail                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Initiate the sending of an e-mail.                        */
/*                                                                         */
/*  Return     : 0 on success                                              */
/*               ED_ERR_NO_HIGH_LEVEL_INTERNET                             */
/*                     if the TCP/IP service is not supported by           */
/*                               the product.                              */
/*               ED_ERR_NOT_INIT The eDLib cannot be used because its init */
/*                               function ed_Init() has not been called.   */
/*               ED_ERR_INVALID_ARG if one of the input parameter is       */
/*                                  invalid.                               */
/*               ED_ERR_STACK_BAD_CONFIG: Bad parameter configuration to   */
/*                                        send an email.                   */
/*               ED_ERR_PHY_NOT_ACTIVATED the eDLib network connection is  */
/*                                        not active.                      */
/*               ED_ERR_STACK_BUSY one of the eDLib services is already    */
/*                                 active.                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilization                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  pfResponseCbk     | x |   |   | Response callback called by the eDlib  */
/*                    |   |   |   | once the e-mail body transfer starts   */
/*                    |   |   |   | or once the e-mail is sent or if an    */
/*                    |   |   |   | error occurs.                          */
/*  pfDataRequest     | x |   |   | Data transfer callback called by the   */
/*                    |   |   |   | eDLib everytime it can send new data   */
/*                    |   |   |   | to the SMTP server.                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 ed_PutMail( ed_ResponseCbk_f pfResponseCbk, ed_DataRequest_f pfDataRequest );



#endif // __ED_SMTP_H__

//*** END OF FILE *************************************************************