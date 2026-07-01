/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_apm.h                                                      */
/*--------------------------------------------------------------------------*/
/*  Scope   : APPLICATION MANDATORY API,                                    */
/*            contains the mandatory set of function that the customer      */
/*            application must provide                                      */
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
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_apm.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.03.05 | DPO    | 1.23.1.0       | * WAP API removed                  
 * ----------+--------+----------------+-------------------------------------
 *  25.08.04 | DPO    | 1.23           | * New body field for WM_IO_UPDATE_I
 *           |        |                | NFO message                        
 * ----------+--------+----------------+-------------------------------------
 *  11.05.04 | DPO    | 1.22           | * New wm_gps.h header file         
 * ----------+--------+----------------+-------------------------------------
 *  07.04.04 | DPO    | 1.21           | * New WAP data request message     
 * ----------+--------+----------------+-------------------------------------
 *  05.11.03 | dpo    | 1.20           | * Update Init type                 
 * ----------+--------+----------------+-------------------------------------
 *  28.10.03 | dpo    | 1.19           | * New Application & Data storage AP
 *           |        |                | I                                  
 * ----------+--------+----------------+-------------------------------------
 *  21.10.03 | lbv    | 1.18           | WAP open-at                        
 * ----------+--------+----------------+-------------------------------------
 *  13.10.03 | dpo    | 1.17           | * Updates for message sending API  
 * ----------+--------+----------------+-------------------------------------
 *  10.10.03 | dpo    | 1.16           | * New wm_snd.h header file         
 * ----------+--------+----------------+-------------------------------------
 *  15.09.03 | dpo    | 1.15           | * New Task table definition        
 * ----------+--------+----------------+-------------------------------------
 *  09.09.03 | dpo    | 1.14           | * Internal compilation update      
 * ----------+--------+----------------+-------------------------------------
 *  18.10.02 | dpo    | 1.13           | * Set wm_apmCustomStack as an u32 p
 *           |        |                | ointer                             
 * ----------+--------+----------------+-------------------------------------
 *  04.10.02 | dpo    | 1.12           | * New wm_gprs.h header file        
 * ----------+--------+----------------+-------------------------------------
 *  23.09.02 | dpo    | 1.11           | * New wm_scmem.h header file       
 * ----------+--------+----------------+-------------------------------------
 *  05.08.02 | dpo    | 1.10           | * New wm_list.h header file        
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.9   Feb 21 2002 15:06:48   lho
 * appli functions return a s32
 * 
 *    Rev 1.8   Feb 19 2002 15:46:30   dpo
 * * New bus API
 * 
 *    Rev 1.7   Oct 25 2001 15:29:12   lho
 * change declarations of body
 * 
 *    Rev 1.6   Aug 30 2001 11:40:36   lho
 * add intermediate at response and flow control management in body 
 * 
 *    Rev 1.5   Jun 22 2001 15:57:18   lho
 * add OSRelease
 * 
 *    Rev 1.4   Dec 20 2000 19:30:18   lho
 * suppress Customer Exeption Handling
 * 
 *    Rev 1.3   Dec 20 2000 11:49:52   lho
 * suppress wm_types.h include
 * 
 *    Rev 1.2   Dec 19 2000 16:07:20   jmo
 * Add $log tag for comments
*/
/****************************************************************************/

#ifndef __WM_APM_H__
#define __WM_APM_H__                                                        



#include "wm_stdio.h"
#include "wm_at.h"
#include "wm_os.h"
#include "wm_fcm.h"
#include "wm_io.h"
#include "wm_bus.h"
#include "wm_list.h"
#include "wm_scmem.h"
#include "wm_gprs.h"
#include "wm_snd.h"
#include "wm_ad.h"
#include "wm_gps.h"

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
/*                                                                          */
/*    WAVECOM to CUSTOMER communication                                     */
/*                                                                          */
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/

/****************************************/
/* Embedded Application Message Parsing */
/****************************************/
/*
** =========================================================================
**     MESSAGE STRUCTURE DEFINITION
**
**
**                               -----------
**          type                | MsgTyp    |
**                              |-----------|
**          Specific area       | Body      |
**                              |     .     |
**                              |     .     |
**                               ----------- 
**                             
** =========================================================================
*/


/*
** ------------------------------
**   Primitives structure 
** ------------------------------
*/

/* Body Part of the Message */
typedef union
{
  /* Include here all the specific structures associated to MsgTyp */
  wm_atResponse_t             ATResponse;             /* Msg_Typ = WM_AT_RESPONSE */
  wm_atUnsolicited_t          ATUnsolicited;          /* Msg_Typ = WM_AT_UNSOLICITED */
  wm_atIntermediate_t         ATIntermediate;         /* Msg_Typ = WM_AT_INTERMEDIATE */
  wm_atCmdPreParser_t         ATCmdPreParser;         /* Msg_Typ = WM_AT_CMD_PRE_PARSER */
  wm_atRspPreParser_t         ATRspPreParser;         /* Msg_Typ = WM_AT_RSP_PRE_PARSER */
  wm_osTimer_t                OSTimer;                /* Msg_Typ = WM_OS_TIMER  */
  wm_osRelease_t              OSRelease;              /* Msg_Typ = WM_OS_RELEASE_MEMORY */
  wm_fcmReceiveBlock_t        FCMReceiveBlock;        /* Msg_Typ = WM_FCM_RECEIVE_BLOCK */
  wm_fcmOpenFlow_t            FCMOpenFlow;            /* Msg_Typ = WM_FCM_OPEN_FLOW */
#ifndef __REMOTETASKS__
  wm_fcmFlow_e                FCMCloseFlow;           /* Msg_Typ = WM_FCM_CLOSE_FLOW */
#else
  u8                          FCMCloseFlow;           /* Msg_Typ = WM_FCM_CLOSE_FLOW */
#endif
#ifndef __REMOTETASKS__
  wm_fcmFlow_e                FCMResumeFlow;          /* Msg_Typ = WM_FCM_RESUME_DATA_FLOW */
#else
  u8                          FCMResumeFlow;          /* Msg_Typ = WM_FCM_RESUME_DATA_FLOW */
#endif
  wm_ioSerialSwitchStateRsp_t IOSerialSwitchStateRsp; /* Msg_Typ = WM_IO_SERIAL_SWITCH_STATE_RSP */
  wm_ioUpdateInfo_t           IOUpdateInfo;           /* Msg_Typ = WM_IO_UPDATE_INFO    */
  u8                          UserMsg [ 1 ];          /* Msg_Typ = WM_USER_MSG_BASE + (User message ID) */
} wm_apmBody_t;


/* Structure of the Message */
typedef struct
{ 
    u16 SrcTask;    // Task from which the message is coming
    u16 DstTask;    // Destiation task (current task)
    u16 Length;     // Message length
    s16 MsgTyp;     /* Type of the message received, allows to determine the
                       associated structure of the Body part of the message */
    wm_apmBody_t  Body; /* Specific body of the message */
} wm_apmMsg_t;


/* Extract the message type offset */
#define WM_APM_GET_MESSAGE_TYPE_OFFSET(MsgTyp)  ((MsgTyp)&0xFFE0)


/***************************************/
/* Embedded Application Initialisation */
/***************************************/
#ifndef __WAVECOM_DEC__
typedef enum
{
  WM_APM_POWER_ON,
  WM_APM_REBOOT_FROM_EXCEPTION,
  WM_APM_DOWNLOAD_SUCCESS,
  WM_APM_DOWNLOAD_ERROR
} wm_apmInitType_e;
#endif

/****************************************************************************/
/*  APPLICATION tasks definition type                                       */
/****************************************************************************/
typedef struct
{
    u32 StackSize;                      /* Stack Size              */
    u32 *Stack;                         /* Stack pointer           */
    s32 (*Init) ( wm_apmInitType_e );   /* Initialisation function */
    s32 (*Parser) ( wm_apmMsg_t * );    /* Parser function         */
} wm_apmTask_t;



/****************************************************************************/
/* Mandatory APPLICATION tasks definition                                   */
/****************************************************************************/
extern const wm_apmTask_t wm_apmTask [ WM_OS_TASK_MAX ];


#endif  /* __WM_APM_H__ */

