/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_fcm.h                                                       */
/*--------------------------------------------------------------------------*/
/*  Scope   : flow control manager API                                      */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 25.06.01 | LHO        |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
  $LogWavecom: G:\projet\mmi\pvcsarch\archives\OPEN-MMI\APP-ITF\wm_fcm.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  02.12.03 | dpo    | 1.10           | * Add flag for internal compilation
 * ----------+--------+----------------+-------------------------------------
 *  21.10.03 | dpo    | 1.9            | * New wm_fcmOpen and wm_fcmClose fu
 *           |        |                | nctions                            
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.8            | * wm_fcmQuery update               
 * ----------+--------+----------------+-------------------------------------
 *  09.04.03 | slr    | 1.7            | update wm_fcmQuery                 
 * ----------+--------+----------------+-------------------------------------
 *  31.03.03 | slr    | 1.6            | Ajout wm_fcmQuery                  
 * ----------+--------+----------------+-------------------------------------
 *  04.10.02 | dpo    | 1.5            | * Remove warning                   
 * ----------+--------+----------------+-------------------------------------
 *  02.10.02 | slr    | 1.4            | OpeanAT under GPRS                 
 * ----------+--------+----------------+-------------------------------------
 *  02.10.02 | slr    | 1.3            | OpenAT under GPRS                  
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.2   Feb 21 2002 13:13:42   lho
 * API return s32
 * 
 *    Rev 1.1   Oct 19 2001 17:51:40   lho
 * no functional change
 * 
 *    Rev 1.0   Aug 30 2001 13:31:28   lho
 * Initial revision.
*/
/****************************************************************************/

#ifndef __FCM_API__
#define __FCM_API__

#include "wm_bases.h"

/****************************************************************************/
/*  Body structures assosiated to FCM                                       */
/****************************************************************************/

/* Flow IDs */
typedef enum
{
    WM_FCM_DATA,            /* gsm network      */
    WM_FCM_GPRS,            /* gprs network     */
    WM_FCM_V24,             /* serial interface : default UART 1 */
    
    WM_FCM_V24_UART1 = WM_FCM_V24,  // Uart 1 flow
    WM_FCM_V24_UART2,               // Uart 2 flow
    WM_FCM_USB,                     // USB flow
    
    WM_FCM_LAST_FLOW
} wm_fcmFlow_e;

/* Flow Ways */
typedef enum
{
    WM_FCM_WAY_FROM_EMBEDDED,
    WM_FCM_WAY_TO_EMBEDDED
} wm_fcmWay_e;

typedef struct{
#ifndef __REMOTETASKS__
	wm_fcmFlow_e FlowId;      /* flow is opened with the specified IO         */ 
#else
	u8 FlowId;     		        /* flow is opened with the specified IO         */ 
#endif
	u16 DataMaxToSend;        /* maximum number of bytes                      */
                            /*              the customer may send at a time */
} wm_fcmOpenFlow_t;

typedef struct{
  u16 Reserved1[4];
	u16 DataLength;           /* number of bytes of data to send              */
	u16 Reserved2[5];
	u8 Data[1];               /* data to send                                 */
} wm_fcmSendBlock_t;

typedef struct{
	u16 DataLength;           /* number of bytes of data received             */
	u8 Reserved1[2];
#ifndef __REMOTETASKS__
	wm_fcmFlow_e FlowId;      /* flow is opened with the specified IO         */ 
#else
	u8 FlowId;     		        /* flow is opened with the specified IO         */ 
#endif
	u8 Reserved2[7];
	u8 Data[1];               /* data received                                */
} wm_fcmReceiveBlock_t;


/****************************************************************************/
/*        flow control management                                           */
/****************************************************************************/
#ifndef __WAVECOM_DEC__

s32 wm_fcmOpen ( wm_fcmFlow_e Flow, u16 DataMaxToReceive );
/* open the requested flow                                                  */
/* PARAMETERS                                                               */
/* Flow: flow to open                                                       */
/* DataMaxToReceive: maximum packet size                                    */
/* RETURN                                                                   */
/* WM_FCM_ERR_UNKNOWNFLOW if the opening of data flow has failed            */
/* WM_NO_GPRS_SERVICE if the GPRS is not supported			                */
/* WM_FCM_ERR_NO_LINK if another flow Serial/Data flow is already open		*/
/* a WM_FCM_OPEN_FLOW message confirm the request is accepted               */ 

s32 wm_fcmClose ( wm_fcmFlow_e Flow );
/* close the requested flow                                                 */
/* PARAMETERS                                                               */
/* Flow: flow to close                                                      */
/* RETURN                                                                   */
/* WM_FCM_KO if the closing of data flow has failed                         */
/* WM_NO_GPRS_SERVICE if the GPRS is not supported			                */
/* WM_FCM_ERR_NO_LINK if the flow is not open			                    */

#define WM_NO_GPRS_SERVICE      -2

s32  wm_fcmSubmitData(wm_fcmFlow_e Flow, wm_fcmSendBlock_t* fcmDataBlock);
/* open at submits to flow control manager, a packet of data to send        */
/* the data must be stored in the wm_fcmSendBlock_t structure               */
/* PARAMETERS                                                               */
/* Flow specifies the IO                                                    */
/* fcmDataBlock point to the wm_fcmSendBlock_t structure where is stored    */
/*                                                              the data.   */
/* RETURN                                                                   */
/* A value returned < 0 means an ERROR occured                              */
/* retuns WM_FCM_OK or one of the following error codes                     */
/* WM_FCM_EOK_NO_CREDIT, WM_FCM_ERR_NO_CREDIT, WM_FCM_ERR_NO_LINK           */
/* WM_FCM_ERR_UNKNOWN_FLOW                                                  */

#define WM_FCM_OK                   0  /* The Block is sent */
#define WM_FCM_EOK_NO_CREDIT        -1 /* OK: Block sent but no more credit */
#define WM_FCM_ERR_NO_CREDIT        -2 /* Error: Block not sent, no more credit */
#define WM_FCM_ERR_NO_LINK          -3 /* Error: Flow not opened */
#define WM_FCM_ERR_UNKNOWN_FLOW     -10 /* Error: Unkown Flow Id */
#define WM_FCM_KO		    -11 /* The releasing of data flow with FCM as failed */

s32 wm_fcmCreditToRelease(wm_fcmFlow_e Flow, u8 Credits);
/* tells the flow control manager that the customer already used the data   */
/* received in one or several messages.                                     */
/* If the customer receives data messages and does not compute them,        */
/* the flow control manager will inform the emiter.                         */
/* It will stop sending the data messages untils enough credit are released */
/* PARAMETERS                                                               */
/* Flow specifies the IO                                                    */
/* Lets call the data included in a message a data block.                   */
/* Credits indicates the number of data blocks to release.                  */     
/* RETURN                                                                   */
/* A value returned < 0 means an ERROR occured                              */
/* The flow control manager did not release the credits                     */
/* WARNING                                                                  */
/* The data messages are automatiquely released by the system after         */
/* the call of the application parser. If the application cannot compute    */
/* data righ away,the application may copy the data into a buffer.          */
/* The application may compute the data and release credit  after a delay.  */

#define WM_FCM_BUFFER_EMPTY     1
#define WM_FCM_BUFFER_NOT_EMPTY 0

s32 wm_fcmQuery ( wm_fcmFlow_e Flow, wm_fcmWay_e Way );
/* inform of the empty status of the FCM buffers                            */
/* PARAMETERS                                                               */
/* Flow specifies the IO (WM_FCM_DATA, WM_FCM_GPRS and WM_FCM_V24)          */
/* Way specifies the way of the IO according to the OpenAT side :           */
/* WM_FCM_WAY_FROM_EMBEDDED means flow from Open-AT to V24, GSM or GPRS     */
/* WM_FCM_WAY_TO_EMBEDDED means flow from V24, GSM or GPRS to Open-AT       */
/* RETURN                                                                   */
/* returned values :                                                        */
/* WM_FCM_BUFFER_EMPTY if empty								                */
/* WM_FCM_BUFFER_NOT_EMPTY if not empty	                                    */
/* A value returned < 0 means an ERROR occured                              */

#endif /* __WAVECOM_DEC__ */

/****************************************************************************/
/*  FCM API Message definition                                               */
/****************************************************************************/

/* -------------------------------  */
/* Incoming FCM Message definitions */
/* -------------------------------  */
enum
{
  WM_FCM_OPEN_FLOW          = WM_FCM_API_BASE,  
  WM_FCM_CLOSE_FLOW,
  WM_FCM_RESUME_DATA_FLOW,
  WM_FCM_RECEIVE_BLOCK
};

#endif  /* __FCM_API__ */
