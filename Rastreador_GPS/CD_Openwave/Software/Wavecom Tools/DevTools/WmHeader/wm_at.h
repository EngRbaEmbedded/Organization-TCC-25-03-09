/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_at.h                                                       */
/*--------------------------------------------------------------------------*/
/*  Scope   : AT API, methods for managing :                                */
/*            - send of AT commands string                                  */
/*            - reception of AT responses                                   */
/*            - pre-parsing of at commands and at responses                 */
/*            - intermediate at responses                                   */
/*            - unsolicited responses                                       */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 09.05.00 | J.Montes   |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
   $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_at.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  15.04.04 | DPO    | 1.12           | * Add destination field in pre-pars
 *           |        |                | ed response message body           
 * ----------+--------+----------------+-------------------------------------
 *  21.10.03 | dpo    | 1.11           | * Prototypes update                
 * ----------+--------+----------------+-------------------------------------
 *  10.10.03 | dpo    | 1.10           | * New wm_atSendRspExternalAppExt() 
 *           |        |                | and wm_atSendIntermediateExternalAp
 *           |        |                | pExt() APIs to send responses on al
 *           |        |                | l ports. * WM_AT_CMD_PRE_PARSER mes
 *           |        |                | sage structure updated, to receive 
 *           |        |                | commands from all ports.           
 * ----------+--------+----------------+-------------------------------------
 *  17.07.03 | dpo    | 1.9            | * wm_atCmdPreParserSubscribe() API 
 *           |        |                | update                             
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.8   Jan 25 2002 16:35:46   dpo
 * * New wm_atSendUnsolicitedExternalApp() and wm_atSendIntermediateExternalApp() APIs
 * 
 *    Rev 1.7   Aug 30 2001 11:27:24   lho
 * add subscription body and primitive for intermediate at response
 * 
 *    Rev 1.6   Jan 10 2001 16:27:34   jmo
 * Modification of structures for REMOTE_TASK, padding pb
 * 
 *    Rev 1.5   Dec 26 2000 14:59:06   jmo
 * till some pb with new enum naming
 * 
 *    Rev 1.4   Dec 26 2000 14:50:22   jmo
 * Modify enum names to clarify when to use then, see wm_atSendRspType_e, wm_atCmdPreSubscribe_e, wm_atRspPreSubscribe_e
 * 
 *    Rev 1.3   Dec 20 2000 11:49:52   lho
 * suppress wm_types.h include
 * 
 *    Rev 1.2   Dec 19 2000 16:07:22   jmo
 * Add $log tag for comments
*/
/****************************************************************************/

#ifndef __WM_AT_H__
#define __WM_AT_H__                                                        




#include "wm_bases.h"
#include "wm_io.h"


/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
/*                                                                          */
/*    CUSTOMER to WAVECOM communication                                     */
/*                                                                          */
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/


/****************************************************************************/
/*  AT Command SEND management                                              */
/****************************************************************************/
typedef enum
{
  WM_AT_SEND_RSP_TO_EMBEDDED, /* Default value */ 
  WM_AT_SEND_RSP_TO_EXTERNAL,
  WM_AT_SEND_RSP_BROADCAST
} wm_atSendRspType_e;

void  wm_atSendCommand ( u16 AtStringSize, wm_atSendRspType_e ResponseType, ascii *AtString );

/* Parameters :                                                             */
/*  AtString :                                                              */
/*    This parameter can be any kind of AT command string in ascii          */
/*  character, many strings can be sent at one time.                        */
/*                                                                          */
/*  ResponseType :                                                          */
/*   WM_AT_SEND_RSP_TO_EMBEDDED :                                           */  
/*     All AT responses will redirected to the Embedded application         */
/*     (default mode).                                                      */
/*                                                                          */
/*   WM_AT_SEND_RSP_TO_EXTERNAL :                                           */
/*     All AT responses will redirected to the external application (PC).   */
/*                                                                          */
/*   WM_AT_SEND_RSP_BROADCAST :                                             */
/*     All AT responses will broadcasted to the Embedded and to the         */
/*     external application (PC).                                           */

/* AT Command responses are received by the application in  a message with  */
/* MsgType = WM_AT_RESPONSE and the associated structure.                   */



/****************************************************************************/
/*  AT response to External appli SEND management                           */
/****************************************************************************/
void wm_atSendRspExternalApp ( u16 AtStringSize, ascii *AtString );
/* Sending of AT response to the external application                       */
/* (On Uart 1)                                                              */
/* PARAMETERS :                                                             */
/* - AtString can be any kind of AT response string in ascii character      */

void wm_atSendRspExternalAppExt ( u16 AtStringSize, ascii *AtString, wm_ioPort_e Dest );
/* Sending of AT response to the external application                       */
/* PARAMETERS :                                                             */
/* - AtString can be any kind of AT response string in ascii character      */
/* - Dest : Serial link where to send the response                          */


/****************************************************************************/
/*  AT unsolicited to External appli SEND management                        */
/****************************************************************************/
void wm_atSendUnsolicitedExternalApp ( u16 AtStringSize, ascii *AtString );
/* Sending of AT unsolicited response to the external application           */
/* (On all Uart and USB ports)                                              */
/* PARAMETERS :                                                             */
/* - AtString can be any kind of AT unsolicited response string             */


/****************************************************************************/
/*  AT intermediate to External appli SEND management                       */
/****************************************************************************/
void wm_atSendIntermediateExternalApp ( u16 AtStringSize, ascii *AtString );
/* Sending of AT intermediate response to the external application          */
/* (On Uart 1)                                                              */
/* PARAMETERS :                                                             */
/* - AtString can be any kind of AT intermediate response string            */

void wm_atSendIntermediateExternalAppExt ( u16 AtStringSize, ascii *AtString, wm_ioPort_e Dest );
/* Sending of AT intermediate response to the external application          */
/* PARAMETERS :                                                             */
/* - AtString can be any kind of AT intermediate response string            */
/* - Dest : Serial link where to send the intermediate response             */


/****************************************************************************/
/*  Unsolicited AT Command management                                       */
/****************************************************************************/
/* If the  application wants to receive unsolicited AT command (incoming    */
/* call etc) It has to subscribe to the corresponding service               */
typedef enum
{
  WM_AT_UNSOLICITED_TO_EXTERNAL,  /* Default value */
  WM_AT_UNSOLICITED_TO_EMBEDDED,
  WM_AT_UNSOLICITED_BROADCAST
} wm_atUnsolicited_e;

void wm_atUnsolicitedSubscription(wm_atUnsolicited_e  Unsolicited); 

/* Parameters :                                                             */
/*  Unsolicited :                                                           */
/*    This parameter describes the action when an unsolicited AT command    */
/*  arrives                                                                 */
/*                                                                          */
/*   WM_AT_UNSOLICITED_TO_EXTERNAL :                                        */  
/*     All unsolicited commands will redirected to the external application */
/*     (PC) (default mode)                                                  */
/*                                                                          */
/*   WM_AT_UNSOLICITED_TO_CUSTOMER :                                        */
/*     All unsolicited commands will redirected to the Embedded application */
/*                                                                          */
/*   WM_AT_UNSOLICITED_TO_EXTERNAL :                                        */
/*     All unsolicited commands will redirected to the external application */
/*     (PC)                                                                 */
/*                                                                          */
/*   WM_AT_UNSOLICITED_BROADCAST :                                          */
/*     All unsolicited commands will broadcasted to the Embedded and  to the*/
/*     external application (PC).                                           */


/****************************************************************************/
/*  Intermediate AT Command management                                      */
/****************************************************************************/
/* If the  application wants to receive Intermediate AT response            */
/*  It has to subscribe to the corresponding service                        */
typedef enum
{
  WM_AT_INTERMEDIATE_TO_EXTERNAL,  /* Default value */
  WM_AT_INTERMEDIATE_TO_EMBEDDED,
  WM_AT_INTERMEDIATE_BROADCAST
} wm_atIntermediate_e;

void wm_atIntermediateSubscription(wm_atIntermediate_e  Intermediate); 






/****************************************************************************/
/*  AT COMMAND PRE-PARSING management                                       */
/****************************************************************************/
/* If the application wishes to perform pre  parsing of AT commands         */
/* arriving from the Serial Link then it should subscribe to the            */
/* corresponding services.                                                  */
typedef enum
{
    WM_AT_CMD_PRE_WAVECOM_TREATMENT,    /* Default value */
    WM_AT_CMD_PRE_EMBEDDED_TREATMENT,
    WM_AT_CMD_PRE_BROADCAST,
  
    /* Open-AT control commands processing */
    WM_AT_CMD_PRE_APP_CONTROL_WAVECOM,  /* Default value */
    WM_AT_CMD_PRE_APP_CONTROL_EMBEDDED
} wm_atCmdPreSubscribe_e;

void wm_atCmdPreParserSubscribe ( wm_atCmdPreSubscribe_e SubscribeType );
/* The AT messages received from the remote application are given to the    */
/* Pre Parser and are sent to the customer application in a message with the*/
/* message type WM_ATPRE_PARSER and the associated structure.               */
/* IMPORTANT NOTE : The customer application will process the received      */
/* command and for example will redirect it to the wm_atSendCommand enterily*/
/* or not, it is the responsability of the Embedded application to assure   */
/* that the external application receives an AT response                    */

/* Parameters :                                                             */
/*  SubscribeType :                                                         */
/*  This parameter describes the action when an AT command arrives.         */
/*                                                                          */
/*   WM_AT_CMD_PRE_WAVECOM_TREATMENT :                                      */  
/*     Embedded application doesn't want to filter (or spy ) the commands   */
/*     sent by external application (default mode).                         */
/*                                                                          */
/*   WM_AT_CMD_PRE_EMBEDDED_TREATMENT :                                     */
/*     Embedded application wants to filter the AT commands sent by         */
/*     external application.                                                */
/*                                                                          */
/*   WM_AT_CMD_PRE_BROADCAST :                                              */
/*     Embedded application wants to spy the AT commands sent by external   */
/*     application (PC).                                                    */
/*                                                                          */
/*  Open-AT application control commands processing                         */
/*                                                                          */
/*  WM_AT_CMD_PRE_APP_CONTROL_WAVECOM :                                     */
/*     +WDWL and +WOPEN commands are always processed by the Wavecom core   */
/*     software (default mode).                                             */
/*                                                                          */
/*  WM_AT_CMD_PRE_APP_CONTROL_EMBEDDED :                                    */
/*     +WDWL and +WOPEN commands are processed as other commands and may be */
/*     filtered as other commands.                                          */


/****************************************************************************/
/*  AT RESPONSE PRE-PARSING management                                      */
/****************************************************************************/
typedef enum
{
  WM_AT_RSP_PRE_WAVECOM_TREATMENT,  /* Default value */ 
  WM_AT_RSP_PRE_EMBEDDED_TREATMENT,
  WM_AT_RSP_PRE_BROADCAST
} wm_atRspPreSubscribe_e;

void  wm_atRspPreParserSubscribe (wm_atRspPreSubscribe_e   SubscribeType); 
/* Subscription to Response Pre Parsing of AT Command String.               */
/* The AT messages given to the Pre Parser are sent to the application in   */
/* a message with the message type WM_AT_RSP_PRE_PARSER and the associated  */
/* structure.                                                               */

/* Parameters :                                                             */
/*  SubscribeType :                                                         */
/*  This parameter describes the action when an AT response arrives.        */
/*                                                                          */
/*   WM_AT_RSP_PRE_WAVECOM_TREATMENT :                                      */  
/*     Embedded application doesn't want to filter (or spy ) the responses  */
/*     sent to external application (default mode).                         */
/*                                                                          */
/*   WM_AT_RSP_PRE_CUSTOMER_TREATMENT :                                     */
/*     Embedded application wants to filter the AT responses sent to        */
/*     external application.                                                */
/*                                                                          */
/*   WM_AT_RSP_PRE_BROADCAST :                                              */
/*     Embedded application wants to spy the AT responses sent to external  */
/*     application (PC).                                                    */



/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
/*                                                                          */
/*    WAVECOM to CUSTOMER communication                                     */
/*                                                                          */
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/

/****************************************************************************/
/*  AT API Message definition                                               */
/****************************************************************************/

/* ------------------------------- */
/* Incoming AT Message definitions */
/* ------------------------------- */
enum
{
  WM_AT_RESPONSE     = WM_AT_API_BASE,/* Response received after the call of the wm_atSendCommand() function */
  WM_AT_UNSOLICITED,                  /* Unsolicited AT command for application, note that a new message */
                                      /* has been created to prefrom the RING indication : String = 'RING' */
  WM_AT_INTERMEDIATE,
  WM_AT_CMD_PRE_PARSER,               /* Pre parsing subscribed and AT command received from remote application */
  WM_AT_RSP_PRE_PARSER                /* Post parsing subscribed and AT command received from remote application */
};

/****************************************************************************/
/*  Body structures assosicated to AT Messages                              */
/*  see msg_api.ht too                                                      */
/****************************************************************************/


/* -------------------------------------- */
/* Body for WM_AT_RESPONSE message type : */
/*  see wm_apm.h too                      */
/* -------------------------------------- */
typedef struct  
{
#ifndef __REMOTETASKS__
  wm_atSendRspType_e    Type;
#else
  u8                    Type;
#endif
  u16                   StrLength;  /* Length of strData */
  ascii                 StrData[1]; /* AT response */
} wm_atResponse_t;



/* ----------------------------------------- */
/* Body for WM_AT_UNSOLICITED message type : */
/*  see wm_apm.h too                         */
/* ----------------------------------------- */
typedef struct
{
#ifndef __REMOTETASKS__
  wm_atUnsolicited_e    Type;
#else
  u8                    Type;
#endif
  u16                   StrLength;
  ascii                 StrData[1];
} wm_atUnsolicited_t;



/* ----------------------------------------- */
/* Body for WM_AT_INTERMEDIATE message type :*/
/*  see wm_apm.h too                         */
/* ----------------------------------------- */
typedef struct
{
#ifndef __REMOTETASKS__
  wm_atIntermediate_e   Type;
#else
  u8                    Type;
#endif
  u16                   StrLength;
  ascii                 StrData[1];
} wm_atIntermediate_t;



/* -------------------------------------------- */
/* Body for WM_AT_CMD_PRE_PARSER message type : */
/*  see wm_apm.h too                            */
/* -------------------------------------------- */
typedef struct
{
#ifndef __REMOTETASKS__
  wm_atCmdPreSubscribe_e  Type;
  wm_ioPort_e             Source;
#else
  u8                      Type;
  u8                      Source;
#endif
  u16             	      StrLength;
  ascii                   StrData[1];
} wm_atCmdPreParser_t;



/* -------------------------------------------- */
/* Body for WM_AT_RSP_PRE_PARSER message type : */
/*  see wm_apm.h too                            */
/* -------------------------------------------- */
typedef struct
{
#ifndef __REMOTETASKS__
  wm_atRspPreSubscribe_e  Type;
  wm_ioPort_e             Dest;
#else
  u8                      Type;
  u8                      Dest;
#endif
  u16         	          StrLength;
  ascii                   StrData[1];
} wm_atRspPreParser_t;


#endif  /* __WM_AT_H__ */
