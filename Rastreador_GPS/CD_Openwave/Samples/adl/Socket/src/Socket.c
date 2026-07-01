/********************************************************************************************/
/*  Socket.c   -  Copyright Wavecom S.A. (c) 2004                                           */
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
/*  File       : Socket.c                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Socket\src\Socket.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  27.05.05 | DPO    | 1.2            | *   Resolution for 28520: [eDLib] P
 *           |        |                | roblem when opening several sockets
 *           |        |                |  simultaneously                    
 * ----------+--------+----------------+-------------------------------------
 *  03.12.04 | DPO    | 1.1            | * Apply TCPIP Add-on interface chan
 *           |        |                | ge                                 
 * ----------+--------+----------------+-------------------------------------
 *  03.12.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* Includes */
/* -------- */

#include "adl_global.h"
#include "multi_app.h"
#include "ipconnect.h"
#include "ed_socket.h"
#include "ed_dialup.h"


/* --------- */
/* Constants */
/* --------- */

// Application name
static const ascii * Socket_NameBuffer = "Wavecom Server Socket";

/* Global variables */
static u8 socket_TraceLevel;
static int i=1;
static bool ready_to_send;
static bool get_request_received;


// Commands strings
static const ascii * SOCKET_CMD_START = "at+SOCKETSTART";


void tcp_pfDataRequest ( u16 MaxLen, u32 id );
u16 tcp_pfDataHnd ( u16 DataLen, u8 * Data, u32 id );



/***************************************************************************/
/*  Local functions                                                        */
/***************************************************************************/
/* Convert an IP address from u32 to ascii * */
ascii * ConvertIP_itoa ( u32 iIP, ascii * aIP )
{
    wm_sprintf ( aIP, "%d.%d.%d.%d",
                      ( iIP >> 24 ) & 0xFF,
                      ( iIP >> 16 ) & 0xFF,
                      ( iIP >> 8  ) & 0xFF,
                        iIP         & 0xFF );
    return aIP;
}


void tcp_Stop_pfResponseCbk ( s32 Event, u32 id )
{	
	switch ( Event )
    {
		case ED_OK_TCP_CLOSED:
			TRACE (( socket_TraceLevel, "tcp_Stop_pfResponseCbk: Socket close" )); 
		break;
	}
}



//Called when the Socket TCP connection is opened or when an error occured
void tcp_pfResponseCbk ( s32 Event, u32 id )
{
	ascii Buff[50];
	s8  sReturn = ERROR;
	u8 Listen=1;

	wm_sprintf ( Buff, "tcp_pfResponseCbk: %d (id : %d)", Event, id );
     TRACE (( socket_TraceLevel, Buff )); 
	 switch ( Event )
    {
		case ED_OK_TCP_CLOSED:
			TRACE (( socket_TraceLevel, "tcp_pfResponseCbk: Socket close" ));
			adl_atSendResponse(ADL_AT_UNS, "\r\nSocket Closed\r\n");
			sReturn = ed_SocketTCPStart ( ED_ID_TCPSOCKET_1, Listen,tcp_pfResponseCbk, tcp_pfDataHnd, tcp_pfDataRequest);
			wm_sprintf ( Buff, "ed_SocketTCPStart: %d", sReturn);
			TRACE (( socket_TraceLevel, Buff )); 
			i=1;
			break;

		case ED_INFO_LISTEN_SET:
			adl_atSendResponse(ADL_AT_UNS, "\r\nSocket Created\r\n");
			break;

	} 
}

//called to send data when a Get Request is received and the distant is ready to receive data
void tcp_sendData (void)
{
	ascii Buff_data[30];
	s8 sReturn2=-1;
	bool bEnd = TRUE;
	int len=0;
	
	len=205;
	sReturn2 = ed_SendDataExt ( "HTTP/1.0 200 OK \n\n <HTML> <head><title>OpenAT</title><meta http-equiv=\"Content-Type\" content=\"text/html; charset=iso-8859-1\"></head><body bgcolor=\"#FFFFFF\" text=\"#000000\"><p>Hello world.</p></body></html>",len , bEnd, ED_ID_TCPSOCKET_1 );
    wm_sprintf ( Buff_data, " ed_SendData: %d", sReturn2);
	TRACE (( socket_TraceLevel, Buff_data ));
	
    // Update the "semaphore flag"
    ready_to_send = FALSE;
    get_request_received = FALSE;
}

//Called to inform the application that it can send new data
void tcp_pfDataRequest ( u16 MaxLen, u32 id )
{
	ascii Buff[50];


	wm_sprintf ( Buff, " tcp_pfDataRequest: %d", MaxLen);
    TRACE (( socket_TraceLevel, Buff )); 

    ready_to_send = TRUE;
    
    if (get_request_received == TRUE)
        //Send Data
        tcp_sendData();    
    
}

//Called to send data received from the remote to the application
u16 tcp_pfDataHnd ( u16 DataLen, u8 * Data, u32 id )
{
	ascii Buff[50];
	ascii * TheBuffer;
	s32 sreturn=ERROR;
	
	 if ( DataLen && Data && i)
    {
		TRACE (( socket_TraceLevel, "tcp_pfDataHnd: %d", DataLen ));
        wm_strncpy ( Buff, Data, 10 );
        Buff [ 10 ] = 0;
        TRACE (( socket_TraceLevel, Buff ));
		
		// Check for "GET" request
		sreturn = wm_strncmp ( Data, "GET", 3 );
		if (sreturn==0)
		{
			adl_atSendResponse(ADL_AT_UNS, "\r\nGet Request\r\n"); 
			i=0;
			
			TheBuffer = adl_memGet ( ( u16 ) ( DataLen + 9 ) );
			wm_strcpy ( TheBuffer, " Data: " );
			wm_memcpy ( TheBuffer + 8, Data, DataLen );
			wm_strcpy ( TheBuffer + DataLen + 8, "" );
			
			adl_memRelease ( TheBuffer );
			
			get_request_received = TRUE;
			if (ready_to_send == TRUE)
                //Send Data
			    tcp_sendData();
			    
		}
		else
			TRACE (( socket_TraceLevel, "NO get" )); 
			
		
		
	}
	else if ( DataLen==0 && Data==NULL)
	{
		TRACE (( socket_TraceLevel,"tcp_pfDataHnd: Socket close" ));  
		
	}
	return DataLen; // Accept all data => eDlib delete them from its queue
	
}


s16 CGATT_0_Response_Handler (adl_atResponse_t *paras)
{
	
	TRACE (( socket_TraceLevel, "CGATT_Response_Handler" ));  
	switch ( paras->RspID )
    {
		case ADL_STR_OK:
			//GPRS is attached, we set a timer 
			TRACE (( socket_TraceLevel, "CGATT_0_Response_Handler: ADL_STR_OK" ));  
			ip_Unsubscribe(); 
			break;
	}

	return FALSE;
}

void tcp_ConnectHandler ( s32 Event, u32 id )
{
	ascii Buff[50];
	s8  sReturn = ERROR;
	u8 Listen=1;
	ed_SocketSetupParams_t Params;
	ed_dialupIPInfos_t Infos;
	ascii locIP[ 20 ];
	ascii distIP[ 20 ];
	ascii gway[ 20 ];

	wm_sprintf ( Buff, " tcp_ConnectHandler: %d", Event);
	TRACE (( socket_TraceLevel, Buff ));
  
	
	 switch ( Event )
    {
		case ED_OK_GPRS_SESSION_SET:
			
			Params.TcpPort=80;
			Params.TcpTxDelay=100;
			wm_sprintf ( Params.TcpServ, "255.255.255.255");
			sReturn = ed_SocketSetConfig ( ED_ID_TCPSOCKET_1, &Params );
			wm_sprintf ( Buff, " ed_SocketSetConfig: %d", sReturn);
			TRACE (( socket_TraceLevel, Buff ));
			sReturn=ed_SocketGetConfig ( ED_ID_TCPSOCKET_1, &Params );
			wm_sprintf ( Buff, " ed_SocketGetConfig: %d", sReturn);
			TRACE (( socket_TraceLevel, Buff ));
			wm_sprintf ( Buff, " TcpPort: %d", Params.TcpPort);
			TRACE (( socket_TraceLevel, Buff ));
			wm_sprintf ( Buff, " TcpServ: %s", Params.TcpServ);
			TRACE (( socket_TraceLevel, Buff ));
			wm_sprintf ( Buff, " TcpTxDelay: %d", Params.TcpTxDelay);
			TRACE (( socket_TraceLevel, Buff ));

			sReturn=ed_DialupGetIpInformations(&Infos);
			
			wm_sprintf ( Buff, "\r\nLocal IP : %s\r\n", ConvertIP_itoa ( Infos.LocalIP, locIP ));
			 TRACE (( socket_TraceLevel, Buff ));
			adl_atSendResponse(ADL_AT_UNS, Buff);
			 wm_sprintf ( Buff, "DistantIP: %s", ConvertIP_itoa ( Infos.DistantIP, distIP ));
			 TRACE (( socket_TraceLevel, Buff ));
			 wm_sprintf ( Buff, "Gateway: %s", ConvertIP_itoa ( Infos.Gateway, gway ));
			TRACE (( socket_TraceLevel, Buff ));
			
			 
			sReturn=ed_SocketTCPStart ( ED_ID_TCPSOCKET_1, Listen,tcp_pfResponseCbk, tcp_pfDataHnd, tcp_pfDataRequest);
			wm_sprintf ( Buff, "ed_SocketTCPStart: %d", sReturn);
			TRACE (( socket_TraceLevel, Buff ));

		break;

	case ED_OK_ON_HOOK :
		adl_atCmdCreate("at+cgatt=0",TRUE, (adl_atRspHandler_t) CGATT_0_Response_Handler,"OK",NULL );
		break;
	}
}



void Timer_Handler(u8 Id)
{
	s8  sReturn = ERROR;
	ascii Buff[50];
	adl_tmr_t *tt;
	u16 timeout_period=20;

	//Each 2 secondes we try to do an IP connection 
	TRACE (( socket_TraceLevel, "Timer" ));
	sReturn =ip_Connect ( IP_BEARER_GPRS, IP_MODE_CONNECT);
	wm_sprintf ( Buff, " ip_Connect: %d", sReturn);
	TRACE (( socket_TraceLevel, Buff ));
	if(sReturn!=0)
	{
		tt=(adl_tmr_t *)adl_tmrSubscribe(FALSE, timeout_period, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_Handler);			
	}
}

s16 CGATT_Response_Handler (adl_atResponse_t *paras)
{
	adl_tmr_t *tt;
	u16 timeout_period=20;
	
	TRACE (( socket_TraceLevel, "CGATT_Response_Handler"));
	switch ( paras->RspID )
    {
		case ADL_STR_OK:
			//GPRS is attached, we set a timer 
			TRACE (( socket_TraceLevel, "ADL_STR_OK" ));
			tt=(adl_tmr_t *)adl_tmrSubscribe(FALSE, timeout_period, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_Handler);
			break;
	}

	return FALSE;
}



//Pin Code CallBack
void SimHandler ( u8 Event )
{
	ascii Buff[50];

	wm_sprintf ( Buff, "SimHandler: %d\r\n",Event );
	TRACE (( socket_TraceLevel, Buff ));
	
	 switch ( Event )
    {
        case ADL_SIM_STATE_FULL_INIT :
			//Pin Code OK
			TRACE (( socket_TraceLevel, "ADL_SIM_STATE_FULL_INIT" ));
			//Gprs attach
			adl_atCmdCreate("at+cgatt=1",TRUE, (adl_atRspHandler_t) CGATT_Response_Handler,"OK",NULL );
			
			break;
	}
	
}


/***************************************************************************/
/*  Function   : Socket_start                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Port               | X |   |   | Start command port                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool Socket_start ( u8 Port )
{
    bool bReturn = TRUE;
	ascii Buff[50];
	ascii * PinCode=NULL;
	s8  sReturn = ERROR;
	adl_simState_e Sim_State;

	//Subscribe to IPConnect library
	sReturn =ip_Subscribe ( tcp_ConnectHandler );
	wm_sprintf ( Buff, " ip_Subscribe: %d", sReturn);
	TRACE (( socket_TraceLevel, Buff ));

	//Enter Pin Code
	Sim_State=adl_simGetState();
	if(Sim_State==ADL_SIM_EVENT_FULL_INIT)
		adl_atCmdCreate("at+cgatt=1",TRUE, (adl_atRspHandler_t) CGATT_Response_Handler,"OK",NULL );
	else	
		adl_simSubscribe(SimHandler,PinCode);

    // Update the "semaphore flag"
    ready_to_send = FALSE;
    get_request_received = FALSE;

    return bReturn;
}


/***************************************************************************/
/*  Function   : Socket_stop                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Stop Application Function                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Socket_stop ( void )
{
	s8  sReturn = ERROR;
	ascii Buff[50];
    
    // Unsubscribe from Socket service
	sReturn = ed_SocketLTCPStop ( ED_ID_TCPSOCKET_1, tcp_Stop_pfResponseCbk );
	wm_sprintf ( Buff, " ed_SocketLTCPStop: %d", sReturn);
	TRACE (( socket_TraceLevel, Buff ));
	sReturn =ip_Connect ( IP_BEARER_GPRS, IP_MODE_DISCONNECT);
	wm_sprintf ( Buff, " ip_Connect: %d", sReturn);
	TRACE (( socket_TraceLevel, Buff ));
	
    // Update the "semaphore flag"
    ready_to_send = FALSE;
    get_request_received = FALSE;

    
}


/***************************************************************************/
/*  Function   : Socket_init                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Application entry point                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code to use on SIM service subs.   */
/*--------------------+---+---+---+----------------------------------------*/
/*  ApplicationData   | X | X |   | Application data struct to fill        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Socket_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{

	socket_TraceLevel = ApplicationData->AppTrcID;

	TRACE (( socket_TraceLevel, "Socket sample init" ));
    TRACE (( socket_TraceLevel, __DATE__ ));
    TRACE (( socket_TraceLevel, __TIME__ ));

    // Fill application data structure
    ApplicationData->AppName = Socket_NameBuffer;
    ApplicationData->AppCmd = SOCKET_CMD_START;
    ApplicationData->AppStart = Socket_start;
    ApplicationData->AppStop = Socket_stop;
}


