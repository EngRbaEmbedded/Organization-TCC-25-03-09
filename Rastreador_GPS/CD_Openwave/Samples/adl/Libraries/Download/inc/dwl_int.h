/********************************************************************************************/
/*  dwl_int.h   -  Copyright Wavecom S.A. (c) 2002                                          */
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
/*  File       : dwl_int.h                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : Download internal functions definition                    */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Download\inc\dwl_int.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  12.05.05 | DPO    | 1.7            | *   Resolution for 28438: Automatic
 *           |        |                |  downloaded application install mod
 *           |        |                | e does not work (dup #28436)       
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.6            | * FTP & XModem enhancement         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.5            | * New Flash API                    
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.4            | * A&D service support              
 * ----------+--------+----------------+-------------------------------------
 *  30.10.03 | dpo    | 1.3            | * Constant renamed                 
 * ----------+--------+----------------+-------------------------------------
 *  04.09.03 | dpo    | 1.2            | * FTP support                      
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.1            | * Use external variable for trace l
 *           |        |                | evel and object ID                 
 * ----------+--------+----------------+-------------------------------------
 *  17.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

#ifndef __DWL_INT_H__
#define __DWL_INT_H__

/* Include interface file */
#include "downloader.h"

/* Include IP interface connect file */
#ifndef __NO_IP_SUPPORT__
#include "ipconnect.h"
#endif

#ifdef __DWL_DEF_VARS__
#define DefExtern
#else
#define DefExtern extern
#endif

/* XMODEM defines */
#define NACK        0x15
#define ACK         0x06

// Use this value for 1K XMODEM protocol
#define SOH_1K      0x02
// Use this value for XMODEM protocol
#define SOH         0x01

#define EOT         0x04
#define XEOF        0x1A
#define CRC         0x43
#define CAN         0x18

// Use this value for 1K XMODEM protocol
#define DATASIZE_1K 1024
// Use this value for XMODEM protocol
#define DATASIZE128 128

#define DATA_SIZE(_X_)  ( ( _X_ == SOH_1K ) ? DATASIZE_1K : DATASIZE128 )

#define DATA_OFFSET 3
#define BLOCK_SIZE(_X_) DATA_SIZE(_X_) + DATA_OFFSET + 1

/* DWL modes */
#define DWL_MODE_IDLE       0
#define DWL_MODE_INIT       3
#define DWL_MODE_CLOSED     4

/* Max password tries before error */
#define DWL_PASSWORD_MAX_TRIES  3

/* Default password */
#define DWL_PASSWORD_DEFAULT    "startdota"

/* Max Password Size */
#define DWL_PASSWORD_SIZE   11

/* Password object ID */
#define dwl_ObjectID    0

/* FTP start timer length */
#define DWL_FTP_START_TIMER 20

/* Upload variables */
DefExtern u8  *dwl_UpBuffer;
DefExtern u32 dwl_UpLength;
DefExtern u8  dwl_BlockID;

/* Download variables */
DefExtern u8  *dwl_DnBuffer;
DefExtern u32 dwl_DnLength;
DefExtern u8  dwl_InstallMode;

/* Up/Download variables */
DefExtern u32 dwl_CurrPos;

/* Authentification variables */
DefExtern u8      dwl_AuthMode;
DefExtern u8      dwl_AuthPswdTries;
DefExtern ascii   dwl_Password [ DWL_PASSWORD_SIZE ];

/* Protocol variable */
DefExtern u8      dwl_Protocol;

/* FCM handles */
#ifdef __DWL_DEF_VARS__
DefExtern s8  dwl_FCMHandle     = ERROR;
#else
DefExtern s8  dwl_FCMHandle;
#endif

/* Flow ID */
DefExtern u8  dwl_FlowId;

/* Downloader mode */
DefExtern u8  dwl_Mode;

/* Up/Download type */
DefExtern u8  dwl_Type;

/* Download Callback */
DefExtern dwl_Callback_f dwl_Callback;

/* Flag for End */
DefExtern bool  bEnd,
                bError,
                bWaitForResume,
                bReceivedAckOrNack,
                bIsCRCMode,
                bIsDataState,
                bResetDataState;

// Error values
DefExtern s32 sFtpErrorValue;
DefExtern s32 sIpConnectErrorValue;

/* DWL Idle Timer */
DefExtern adl_tmr_t * tmr_DWLIdle;

/* FTP file parameters */
DefExtern ascii dwl_FileName [ 120 ];
DefExtern ascii dwl_FilePath [ 120 ];

/* Count timer */
DefExtern u32 dwl_TimeCounter;
DefExtern u32 dwl_TimeUsed;

// Flag for internal / command connection
DefExtern bool dwl_bConnectFlag;

/* A&D service handle */
DefExtern s32 dwl_AppCellHandle;
DefExtern u32 dwl_CellID;



/* Prototypes */
void dwl_SwitchOff ( void );
void dwl_SwitchOn ( void );
u16 dwl_GetCRC ( u8 * ptr, u16 pcount );
void dwl_DownProc ( u16 Length, u8 * Data );
void dwl_UpProc ( u16 Length, u8 * Data );
void dwl_BlockBuild ( u32 Pos );
void dwl_AppDwlEndTimer ( u8 Id );

/* Download initialization function */
bool dwl_Init ( u8 FlowID );

/* Downloader Close Proc */
void dwl_Close ( void );

/* Write data got from download */
void dwl_Write ( u16 DataLength, u8 * pData );

/* Read data for upload */
bool dwl_Read ( u16 * DataLength, u8 * pData );

// Init Flash storage API
bool dwl_StorageInit ( u32 CellID );

// Close Flash storage API
void dwl_StorageClose ( bool bInstall );

/* IP Connect handler */
void dwl_IPConnectHandler ( s32 Event );

/* Stop Downloader or Uploader */
void dwl_StopEngine ( void );

/* FCM Control Handler */
bool dwl_FCMCtrlHandler ( u8 Event );

/* Start transfer timer */
void dwl_StartTimer ( void );

/* Stop transfer timer */
u32 dwl_StopTimer ( void );

/* Start FTP transfert timer */
void dwl_FTPStartTimerHandler ( u8 );

// FTP stop function
void dwl_FTPStop ( void );

// FTP start function
bool dwl_FTPStart ( void );

// Callback launcher
void dwl_callTheCallback ( void );

#endif // __DWL_INT_H__

