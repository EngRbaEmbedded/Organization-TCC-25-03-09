/***************************************************************************/
/*  File       : AppliGprs.h                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   :                                                           */
/*                                                                         */
/*  Change     :                                                           */
/*-------------------------------------------------------------------------*/
/*   Date   | Author    | Modification                                     */
/*----------+-----------+--------------------------------------------------*/
/* 26/12/00 |   FCA     | Creation                                         */
/*----------+-----------+--------------------------------------------------*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\GPRS\inc\appligprs.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | dpo    | 1.4            | * Update for Open-AT v3            
 * ----------+--------+----------------+-------------------------------------
 *  07.05.03 | dpo    | 1.2            | * Add a new line at end of file    
 * ----------+--------+----------------+-------------------------------------
 *  30.10.02 | slr    | 1.1            | Amelioration de l'appli            
 * ----------+--------+----------------+-------------------------------------
 *  02.10.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
 */
/***************************************************************************/

#ifndef __APPLI_H__
#define __APPLI_H__

#ifdef __GPRS_VARS__
#define DefExtern
#else
#define DefExtern   extern
#endif

// User messages
#define MSG_OPEN_GPRS   0
#define MSG_OPEN_FLOW   1
#define MSG_CLOSE_FLOW  2

// Timers
#define TIMER_ATT      02
#define TIMER_DET      03
#define TIMER_PING     04

// Macros
#define STR_EQUAL(X,Y)        (wm_strnicmp( (X), (Y), wm_strlen ( Y ) ) == 0)
#define STR_N_EQUAL(X,Y,N)    (wm_strnicmp( (X), (Y), (N) ) == 0)

// States
typedef enum {
    AT_CMD_WIND_RSP,
    AT_CMD_CGATT_STATUS_RSP,
    AT_CMD_CGATT_RSP,
    AT_CMD_CGDCONT_SET_RSP,
    AT_CMD_CGACT_RSP,
    AT_CMD_CGPADDR_RSP,
    AT_CMD_CGACT_DE_RSP,
    AT_CMD_CGATT_DE_RSP,
    AT_CMD_CGATT_DET_STATUS_RSP
} AtCmdRsp_e;

typedef enum {
    AT_CMD_WIND_REQ,
    AT_CMD_CGATT_STATUS_REQ,
    AT_CMD_CGATT_REQ,
    AT_CMD_CGDCONT_SET_REQ,
    AT_CMD_CGACT_REQ,
    AT_CMD_CGPADDR_REQ,
    AT_CMD_CGACT_DE_REQ,
    AT_CMD_CGATT_DE_REQ,
    AT_CMD_CGATT_DET_STATUS_REQ   
} AtCmdReq_e;



DefExtern ascii       apn [ 50 ];         //Addr of the GGSN
DefExtern ascii       Login [ 50 ];       //GPRS Account Login
DefExtern ascii       Password [ 50 ];    //GPRS Account Password
DefExtern u32         HostAddr;           //IP Host Addr from the PING response


/***************************************************************************/
/*  Locale variables                                                       */
/*-------------------------------------------------------------------------*/
/*  eAtCmdRsp       : Get the previous AT command                          */
/*  strBuffer       : string buffer                                        */
/*  strReceived     : string buffer                                        */
/*  LocalIPAddr     : Ip Addr of the modem                 */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
DefExtern AtCmdRsp_e   eAtCmdRsp;
DefExtern AtCmdReq_e   eAtCmdReq;
DefExtern char         strBuffer  [300];
DefExtern char         strReceived[300];
DefExtern u32          LocalIPAddr; 
DefExtern u8           Ping_Send;
DefExtern u8           Ping_Rec;
DefExtern bool         Ping_Ready;

/***************************************************************************/
/*  Locale functions                                                       */
/*-------------------------------------------------------------------------*/
/*  AtResponseToEmbedded      : Analyse AT responses according with        */
/*                              the state of eAtCmdRsp                     */
/*  SendAutomate              : Send an AT command                         */
/*  OsTimer                   : Analyses timers                            */
/*  ConvertInNativeIpAddresse : Convert a 4*u8 IP addr into native u32     */
/*  SendPacket                : Send a Packet                              */
/*-------------------------------------------------------------------------*/
/***************************************************************************/  
bool AtResponseToEmbedded     (ascii       *strReceived);
bool SendAutomate             (AtCmdReq_e  eAtCmdReq);
void OsTimer                  (u8          TimerId);
void FcmTimer                 (u8          TimerId);
u32 ConvertInNativeIpAddresse (ascii* PdpAddr);
void SendPacket               ( void );
void AT_CommandFromExt        (wm_atCmdPreParser_t *pCommand);

s32 fcmTaskInit ( wm_apmInitType_e  InitType );
s32 fcmTaskParser ( wm_apmMsg_t * pMessage );

#undef DefExtern

#endif /* __APPLI_H__ */
