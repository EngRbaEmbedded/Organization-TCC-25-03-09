/********************************************************************************************/
/*  Ping.c   -  Copyright Wavecom S.A. (c) 2002                                             */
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
/*  File       : Ping.c                                                    */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application : Ping under GPRS                    */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Ping_GPRS\src\ping.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.06.05 | DPO    | 1.5.1.1        | * Back porting from v3.10 report er
 *           |        |                | ror                                
 * ----------+--------+----------------+-------------------------------------
 *  10.06.05 | DPO    | 1.5.1.0        | *   Resolution for 28951: The Open-
 *           |        |                | AT Ping sample has to be more confi
 *           |        |                | gurable DUP #28933                 
 * ----------+--------+----------------+-------------------------------------
 *  04.04.05 | DPO    | 1.5            | * Increased call stack size        
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.4            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  10.06.03 | dpo    | 1.3            | * Process UNREG events             
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.2   Jun 04 2003 14:41:44   dpo
 * * Update to set APN parameters and destination IP address
*/


#include "adl_global.h"

#include "ping.h"
#include "ip_ping.h"

/***************************************************************************/
/*  Mandatory variables                                                    */
/*-------------------------------------------------------------------------*/
/*  wm_apmCustomStack                                                      */
/*  wm_apmCustomStackSize                                                  */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
u32 wm_apmCustomStack [ 512 ];
const u16 wm_apmCustomStackSize = sizeof ( wm_apmCustomStack );

// Flash objects ID
typedef enum
{
    PING_FLHID_APN,
    PING_FLHID_LOGIN,
    PING_FLHID_PASSWORD,
    PING_FLHID_IP,
    
    PING_FLHID_LAST
} ping_FlashIds_e;

// Flash objects handle
static const ascii * PING_FLH_HANDLE = "WmPING";

// Parameters of the GPRS account
adl_gprsSetupParams_t   SetupParams;
adl_gprsInfosCid_t      InfosCid;

s8 FCM_Handler = 0;

static u32  HostAddr;   //IP Host Addr from the PING response
static u8   Ping_Send, Ping_Rec, ping_Time = 10;
static u16  ping_PacketSize = 100, ping_LastPacketSize;
static adl_tmr_t*  Ping_Timer; 
static s32  ping_RequestMode;
static u32  ping_TotalSize = 400, ping_NbPackets;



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



/* Convert an IP address from ascii * to u32 */
u32 ConvertIP_atoi ( ascii * aIP )
{
    ascii   pTmp[4];
    u8      i,j,k;
    u8      pDest[4];
    u32     native;
  
    /* Convert Ascii PDP addr to Integer PDP addr */
    i=0;
    j=0;
    k=0;
   
    /* Octet 1 a N of the IP address */
    while(aIP[i] != 0)
    {
      while(aIP[i] != 0x2E && aIP[i] != 0)
      {     
         pTmp[j] = aIP[i];
         j++;
         i++;
      }
      pTmp[j] = 0;
      pDest[k]=(u8)wm_atoi((void*)pTmp);
      k++;
      if(aIP[i] == 0x2E)
      {
          i++;
      }
      j=0;
    }

    /* Convert into u32 */
    native = 0;

    native =  pDest[0] << 24;
    native |= pDest[1] << 16;
    native |= pDest[2] << 8;
    native |= pDest[3];
    
    return native;
}



// GPRS parameters flash update
void Ping_UpdateGSETParameter ( u8 id, ascii ** ParamStr, bool bWrite )
{
    // Check for mode
    if ( bWrite )
    {
        // Check for provided string
        if ( *ParamStr != NULL )
        {
            // Directly Write parameter
            adl_flhWrite ( PING_FLH_HANDLE, id, wm_strlen ( *ParamStr ) + 1, *ParamStr );
        }
        else
        {
            // Erase parameter (if any)
            adl_flhErase ( PING_FLH_HANDLE, id );
        }
    }
    else
    {
        // Read parameter
        s32 Length = adl_flhExist ( PING_FLH_HANDLE, id );
        
        // Check if the object exists
        if ( Length >= 0 )
        {
            // Check if the provided string was allocated
            if ( *ParamStr != NULL )
            {
                // Release the previous string
                adl_memRelease ( *ParamStr );
            }
            
            // Allocate memory for the parameter
            *ParamStr = adl_memGet ( Length );
            
            // Read from flash
            adl_flhRead ( PING_FLH_HANDLE, id, Length, *ParamStr );
        }
    }
}



/* Send a Ping packet on GPRS FCM flow */
void SendPingPacket ( void )
{
    u16 size, PayloadSize = ping_PacketSize - ip_get_header_size();
    u8 * PacketToSend;
    s32 sFcmReturn;
    
    // Update payload size, according to packet number
    if ( Ping_Send == ( ping_NbPackets - 1 ) )
    {
        PayloadSize = ping_LastPacketSize - ip_get_header_size();
    }
    
    /* Build packet */
    PacketToSend = ip_send_ping ( HostAddr, InfosCid.LocalIP, &size, PayloadSize );
    
    /* Send packet */
    sFcmReturn = adl_fcmSendData ( FCM_Handler, PacketToSend, size );
    if ( sFcmReturn < OK )
    {
        TRACE (( 1, "Problem to send the packet" ));    
        adl_atSendResponse ( ADL_AT_UNS, "\r\nCannot send the packet\r\n" );            
    }
    else
    {
        /* OK */
        ascii Rsp [ 40 ];
        TRACE (( 1, "Ping Sent [%d/%d]", Ping_Send + 1, ping_NbPackets ));
        wm_sprintf ( Rsp, "\r\nPing Sent [%d/%d]\r\n", Ping_Send + 1, ping_NbPackets );
        adl_atSendResponse ( ADL_AT_UNS, Rsp );
        
        if ( sFcmReturn == ADL_FCM_RET_OK_WAIT_RESUME )
        {
            // Wait for resume before going on...
        }
        else
        {
            /* Start Timer */
            Ping_Timer = adl_tmrSubscribe ( FALSE, ping_Time, ADL_TMR_TYPE_100MS, Ping_TimerHandler );
        }
    }

    // Release buffer
    adl_memRelease ( PacketToSend );
}



/***************************************************************************/
/*  Function   : Ping_TimerHandler                                         */
/*-------------------------------------------------------------------------*/
/*  Object     : Timer handler                                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  ID                |   |   |   | Timer ID                               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Ping_TimerHandler ( u8 ID )
{
    TRACE (( 1, "Embedded : Send next packet" ));
       
    Ping_Send++;
           
    if ( Ping_Send < ping_NbPackets )
    {
        /* One more Packet */
        SendPingPacket();
    }
    else
    {
        /* The End */
        ascii NewText [ 50 ];
        wm_sprintf ( NewText, "\r\nResult : Ping Sent %d , Resp Received %d\r\n", ping_NbPackets, Ping_Rec );
        adl_atSendResponse ( ADL_AT_UNS, NewText );
    }
}




/* AT+GSET command handler */
void Cmd_GSET_Handler ( adl_atCmdPreParser_t * paras )
{
    switch ( paras->Type )
    {
        case ADL_CMD_TYPE_TEST :
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\n+GSET: (100),(50),(50),(15)\r\n" );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            ascii Rsp [ 100 ];
            
            // Ready to display
            wm_sprintf ( Rsp, "\r\n+GSET: \"%s\",\"%s\",\"%s\",\"%s\"\r\n",
                SetupParams.APN ? SetupParams.APN : "",
                SetupParams.Login ? SetupParams.Login : "",
                SetupParams.Password ? SetupParams.Password : "",
                SetupParams.FixedIP ? SetupParams.FixedIP : "" );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Rsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;

        case ADL_CMD_TYPE_PARA :
        {
            /* Check parameters */
            ascii * Para;
            
            /* P0 : apn */
            Para = ADL_GET_PARAM ( paras, 0 );
            if ( !Para || !Para[ 0 ] )
            {
                TRACE (( 1, "Apn parameter is mandatory" ));
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\n+CME ERROR: 3\r\n" );
                break;
            }
            else
            {
                /* Set APN param */
                if ( SetupParams.APN )
                {
                    /* Release old parameter */
                    adl_memRelease ( SetupParams.APN );
                }
                
                /* Copy param */
                SetupParams.APN = adl_memGet ( ( u16 ) ( wm_strlen ( Para ) + 1 ) );
                wm_strcpy ( SetupParams.APN, Para );
                
                // Update flash
                Ping_UpdateGSETParameter ( PING_FLHID_APN, &SetupParams.APN, TRUE );
            }
            
            /* P1 : login */
            Para = ADL_GET_PARAM ( paras, 1 );
            if ( Para )
            {
                /* Set Login param */
                if ( SetupParams.Login )
                {
                    /* Release old parameter */
                    adl_memRelease ( SetupParams.Login );
                }
                
                /* Copy param */
                SetupParams.Login = adl_memGet ( ( u16 ) ( wm_strlen ( Para ) + 1 ) );
                wm_strcpy ( SetupParams.Login, Para );
                
                // Update flash
                Ping_UpdateGSETParameter ( PING_FLHID_LOGIN, &SetupParams.Login, TRUE );
            }
            
            /* P2 : password */
            Para = ADL_GET_PARAM ( paras, 2 );
            if ( Para )
            {
                /* Set Password param */
                if ( SetupParams.Password )
                {
                    /* Release old parameter */
                    adl_memRelease ( SetupParams.Password );
                }
                
                /* Copy param */
                SetupParams.Password = adl_memGet ( ( u16 ) ( wm_strlen ( Para ) + 1 ) );
                wm_strcpy ( SetupParams.Password, Para );
                
                // Update flash
                Ping_UpdateGSETParameter ( PING_FLHID_PASSWORD, &SetupParams.Password, TRUE );
            }
            
            /* P3 : fixed IP */
            Para = ADL_GET_PARAM ( paras, 3 );
            if ( Para )
            {
                /* Set FixedIP param */
                if ( SetupParams.FixedIP )
                {
                    /* Release old parameter */
                    adl_memRelease ( SetupParams.FixedIP );
                }
                
                /* Copy param */
                SetupParams.FixedIP = adl_memGet ( ( u16 ) ( wm_strlen ( Para ) + 1 ) );
                wm_strcpy ( SetupParams.FixedIP, Para );
                
                // Update flash
                Ping_UpdateGSETParameter ( PING_FLHID_IP, &SetupParams.FixedIP, TRUE );
            }
            
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        }    
        break;
    }
}




/***************************************************************************/
/*  Function   : adl_main                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application initialisation                       */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          |   |   |   |  Application start mode reason         */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void adl_main ( adl_InitType_e  InitType )
{   
    TRACE (( 1, "Embedded : Ping Appli Init" ));

    if ( adl_gprsSubscribe ( GPRS_Handler ) == OK )
    {
        adl_atSendResponse ( ADL_AT_UNS, "\r\nPing Appli is started\r\n" );
        TRACE (( 1, "Embedded : Ping Appli is started" ));    
        
        adl_atCmdSubscribe("at+ping", Cmd_PING_Handler, ADL_CMD_TYPE_TEST
                                                      | ADL_CMD_TYPE_PARA
                                                      | ADL_CMD_TYPE_READ
                                                      | 0x0051 );
        adl_atCmdSubscribe("at+gset", Cmd_GSET_Handler, ADL_CMD_TYPE_TEST
                                                      | ADL_CMD_TYPE_PARA
                                                      | ADL_CMD_TYPE_READ
                                                      | 0x0041 );
        
        // Subscribe to the GPRS settings flash object
        adl_flhSubscribe ( PING_FLH_HANDLE, PING_FLHID_LAST );
        
        // Read settings from flash (if possible)
        Ping_UpdateGSETParameter ( PING_FLHID_APN, &SetupParams.APN, FALSE );
        Ping_UpdateGSETParameter ( PING_FLHID_LOGIN, &SetupParams.Login, FALSE );
        Ping_UpdateGSETParameter ( PING_FLHID_PASSWORD, &SetupParams.Password, FALSE );
        Ping_UpdateGSETParameter ( PING_FLHID_IP, &SetupParams.FixedIP, FALSE );
    }
    else
    {
        adl_atSendResponse ( ADL_AT_UNS, "\r\nPing Appli init error\r\n" );
        TRACE (( 1, "Embedded : Ping Appli init error" ));
    }
}


/***************************************************************************/
/*  Function   : Cmd_START_Handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Ping Start Up Command Handler                             */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Cmd_PING_Handler(adl_atCmdPreParser_t *paras)
{
    switch(paras->Type)
    {
        case ADL_CMD_TYPE_TEST:
        {
            ascii Rsp [ 80 ];
            wm_sprintf ( Rsp, "\r\n+PING: (0-3),(15),(%d-u32),(%d-1500),(1-255)\r\n", ip_get_header_size(), ip_get_header_size() );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Rsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            ascii Rsp [ 80 ];
            ascii tmp [ 20 ];
            wm_sprintf ( Rsp, "\r\n+PING: %d,\"%s\",%d,%d,%d\r\n", Ping_Send, ConvertIP_itoa ( HostAddr, tmp ), ping_TotalSize, ping_PacketSize, ping_Time );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), Rsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;

        case ADL_CMD_TYPE_PARA:
            ping_RequestMode = ( u8 ) wm_atoi ( ADL_GET_PARAM ( paras, 0 ) );

            switch ( ping_RequestMode )
            {
                case 0 :
                    // Stop the application
                    Ping_Send = 0;
                    Ping_Rec = 0;
                    adl_gprsDeact ( 1 );
                    adl_fcmUnsubscribe(FCM_Handler);
                break;

                case 3 :
                case 2 :
                case 1 :
                    // Check parameters
                    if ( !SetupParams.APN )
                    {
                        TRACE (( 1, "Apn parameter not set" ));
                        adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\n+CME ERROR: 3\r\n" );
                        return;
                    }

                    // Update empty parameters if needed
                    if ( !SetupParams.Login )
                    {
                        SetupParams.Login = adl_memGet ( 1 );
                        SetupParams.Login[ 0 ] = 0;
                    }
                    if ( !SetupParams.Password )
                    {
                        SetupParams.Password = adl_memGet ( 1 );
                        SetupParams.Password[ 0 ] = 0;
                    }
                    if ( !SetupParams.FixedIP )
                    {
                        SetupParams.FixedIP = adl_memGet ( 1 );
                        SetupParams.FixedIP[ 0 ] = 0;
                    }
                    
                    // Get IP address
                    {
                        ascii * P1 = ADL_GET_PARAM ( paras, 1 );
                        if ( P1 && P1[0] )
                        {
                            // Convert IP address
                            HostAddr = ConvertIP_atoi ( P1 );
                        }
                    }
                    
                    // Get Total size
                    {
                        ascii * P2 = ADL_GET_PARAM ( paras, 2 );
                        ping_TotalSize = P2 ? wm_atoi ( P2 ) : ping_TotalSize;
                    }
                    
                    // Get Packet size
                    {
                        ascii * P3 = ADL_GET_PARAM ( paras, 3 );
                        ping_PacketSize = P3 ? wm_atoi ( P3 ) : ping_PacketSize;
                    }
                    
                    // Get "inter-packet" timer
                    {
                        ascii * P4 = ADL_GET_PARAM ( paras, 4 );
                        ping_Time = P4 ? wm_atoi ( P4 ) : ping_Time;
                    }
                    
                    // Start the application
                    Ping_Send = 0;
                    Ping_Rec = 0;
                    
                    // Reckon last packet size
                    ping_LastPacketSize = ping_TotalSize % ping_PacketSize;
                    
                    // Reckon packets number
                    ping_NbPackets = ping_TotalSize / ping_PacketSize + ( ping_LastPacketSize ? 1 : 0 );
                    
                    // Minimum : 1 data byte
                    if ( ping_LastPacketSize && ( ping_LastPacketSize < ( ip_get_header_size() + 1 ) ) )
                    {
                        // Update size
                        ping_LastPacketSize = ( ip_get_header_size() + 1 );
                    }
                    else if ( !ping_LastPacketSize )
                    {
                        // Check for the 0 case
                        ping_LastPacketSize = ping_PacketSize;
                    }
                    
                    // Some traces
                    TRACE (( 1, "Total size : %d", ping_TotalSize ));
                    TRACE (( 1, "Packet size : %d", ping_PacketSize ));
                    TRACE (( 1, "Packet number : %d", ping_NbPackets ));
                    TRACE (( 1, "Last Packet size : %d", ping_LastPacketSize ));
                    TRACE (( 1, "Time between packets : %d * 100 ms", ping_Time ));
                    
                    if ( ( ping_RequestMode == 1 )
                      || ( ping_RequestMode == 3 ) )
                    {
                        /* Setup */
                        s32 sReturn = adl_gprsSetup ( 1, SetupParams );
                        
                        TRACE (( 1, "GPRS Setup return : %d", sReturn ));
                    }
                    
                    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
                    
                    if ( ping_RequestMode == 2 )
                    {
                        /* Sending the First Ping */
                        SendPingPacket();
                    }
                break;

                default :
                    TRACE (( 1, "unknown mode" ));
                    adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\n+CME ERROR: 3\r\n" );
                    return;
                break;
            }
        break;
    }
}


/***************************************************************************/
/*  Function   : PING_Handler                                              */
/*-------------------------------------------------------------------------*/
/*  Objet      : GPRS Service Events Handler                               */
/*                                                                         */
/*  Return     : sReturn to or not to forward the Event                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from GPRS Service               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 GPRS_Handler ( u16 Event,u8 Cid )
{
    s8 sReturn;
    ascii buf [ 200 ];
    sReturn = ADL_GPRS_NO_FORWARD;       // by default - no forward events to ext app
    
    TRACE (( 1, "Embedded : Event receive %d", Event ));        
    switch ( Event )
    {
        case ADL_GPRS_EVENT_RING_GPRS :
            TRACE (( 1, "ADL_GPRS_EVENT_RING_GPRS" ));
        break;
        
        case ADL_GPRS_EVENT_NW_CONTEXT_DEACT :
            TRACE (( 1, "ADL_GPRS_EVENT_NW_CONTEXT_DEACT" ));
        break;
        
        case ADL_GPRS_EVENT_ME_CONTEXT_DEACT:
            TRACE (( 1, "ADL_GPRS_EVENT_ME_CONTEXT_DEACT" ));
        break;
        
        case ADL_GPRS_EVENT_NW_DETACH :
            TRACE (( 1, "ADL_GPRS_EVENT_NW_DETACH" ));
        break;
        
        case ADL_GPRS_EVENT_ME_DETACH :
            TRACE (( 1, "ADL_GPRS_EVENT_ME_DETACH" ));
        break;
        
        case ADL_GPRS_EVENT_NW_CLASS_B :
            TRACE (( 1, "ADL_GPRS_EVENT_NW_CLASS_B" ));
        break;
        
        case ADL_GPRS_EVENT_NW_CLASS_CG :
            TRACE (( 1, "ADL_GPRS_EVENT_NW_CLASS_CG" ));
        break;
        
        case ADL_GPRS_EVENT_NW_CLASS_CC :
            TRACE (( 1, "ADL_GPRS_EVENT_NW_CLASS_CC" ));
        break;
        
        case ADL_GPRS_EVENT_ME_CLASS_B :
            TRACE (( 1, "ADL_GPRS_EVENT_ME_CLASS_B" ));
        break;
        
        case ADL_GPRS_EVENT_ME_CLASS_CG :
            TRACE (( 1, "ADL_GPRS_EVENT_ME_CLASS_CG" ));
        break;
        
        case ADL_GPRS_EVENT_ME_CLASS_CC :
            TRACE (( 1, "ADL_GPRS_EVENT_ME_CLASS_CC" ));
        break;
        
        case ADL_GPRS_EVENT_NO_CARRIER :
            TRACE (( 1, "ADL_GPRS_EVENT_NO_CARRIER" ));
        break;
        
        case ADL_GPRS_EVENT_DEACTIVATE_OK :
            TRACE (( 1, "ADL_GPRS_EVENT_DEACTIVATE_OK" ));
            sReturn = ADL_GPRS_FORWARD;
        break;
        
        case ADL_GPRS_EVENT_DEACTIVATE_OK_FROM_EXT :
            TRACE (( 1, "ADL_GPRS_EVENT_DEACTIVATE_OK_FROM_EXT" ));
            sReturn = ADL_GPRS_FORWARD; 
        break;
        
        case ADL_GPRS_EVENT_ANSWER_OK :
            TRACE (( 1, "ADL_GPRS_EVENT_ANSWER_OK" ));
        break;
        
        case ADL_GPRS_EVENT_ANSWER_OK_FROM_EXT :
            TRACE (( 1, "ADL_GPRS_EVENT_ANSWER_OK_FROM_EXT" ));
            sReturn = ADL_GPRS_FORWARD; 
        break;
        
        case ADL_GPRS_EVENT_ACTIVATE_OK :
        {
            ascii localIP[ 20 ], DNS1 [ 20 ], DNS2 [ 20 ], Gateway [ 20 ];
            TRACE (( 1, "Embedded : PDP Ctxt %d Activation OK",Cid ));

            adl_gprsGetCidInformations ( 1, &InfosCid );
 
            TRACE (( 1, "Embedded  : IPCP Information DNS1 %u, DNS2 %u, Gateway %u", InfosCid.DNS1, InfosCid.DNS2, InfosCid.Gateway ));
            wm_sprintf ( buf, "\r\nIPCP Information :\r\nLocal IP %s\r\nDNS1 %s\r\nDNS2 %s\r\nGateway %s\r\n",
                              ConvertIP_itoa ( InfosCid.LocalIP, localIP ),
                              ConvertIP_itoa ( InfosCid.DNS1, DNS1 ),
                              ConvertIP_itoa ( InfosCid.DNS2, DNS2 ),
                              ConvertIP_itoa ( InfosCid.Gateway, Gateway ) );
            adl_atSendResponse ( ADL_AT_UNS, buf );

            /* Open FCM Flows */
            FCM_Handler = adl_fcmSubscribe ( ADL_FCM_FLOW_GPRS,
                                             FCM_ControlHandler,
                                             FCM_DataHandler );
        }
        break;

        case ADL_GPRS_EVENT_GPRS_DIAL_OK_FROM_EXT :
            TRACE (( 1, "ADL_GPRS_EVENT_GPRS_DIAL_OK_FROM_EXT" ));
            sReturn = ADL_GPRS_FORWARD;
        break;
        
        case ADL_GPRS_EVENT_ACTIVATE_OK_FROM_EXT :
            TRACE (( 1, "ADL_GPRS_EVENT_ACTIVATE_OK_FROM_EXT" ));
            adl_atSendResponse ( ADL_AT_UNS, "\r\nADL_GPRS_EVENT_ACTIVATE_OK_FROM_EXT\r\n" );
            sReturn = ADL_GPRS_FORWARD;
        break;
        
        case ADL_GPRS_EVENT_HANGUP_OK_FROM_EXT :
            TRACE (( 1, "ADL_GPRS_EVENT_HANGUP_OK_FROM_EXT" ));
            sReturn = ADL_GPRS_FORWARD; 
        break;
        
        case ADL_GPRS_EVENT_DEACTIVATE_KO :
            TRACE (( 1, "ADL_GPRS_EVENT_DEACTIVATE_KO" ));
        break;
        
        case ADL_GPRS_EVENT_DEACTIVATE_KO_FROM_EXT :
            TRACE (( 1, "ADL_GPRS_EVENT_DEACTIVATE_KO_FROM_EXT" ));
            sReturn = ADL_GPRS_FORWARD;
        break;
        
        case ADL_GPRS_EVENT_ACTIVATE_KO_FROM_EXT :
            TRACE (( 1, "ADL_GPRS_EVENT_ACTIVATE_KO_FROM_EXT" ));
            sReturn = ADL_GPRS_FORWARD;
        break;
        
        case ADL_GPRS_EVENT_ACTIVATE_KO :
            TRACE (( 1, "ADL_GPRS_EVENT_ACTIVATE_KO" ));
        break;
        
        case ADL_GPRS_EVENT_ANSWER_OK_AUTO :
            TRACE (( 1, "ADL_GPRS_EVENT_ANSWER_OK_AUTO" ));
        break;
    
        case ADL_GPRS_EVENT_SETUP_OK :
            TRACE (( 1, "PDP Ctxt Cid %d Setup is OK",Cid));

            /* Activate context */
            adl_gprsAct ( 1 );
        break;
        
        case ADL_GPRS_EVENT_SETUP_KO :
            TRACE (( 1, "ADL_GPRS_EVENT_SETUP_KO" ));    
        break;
        
        case ADL_GPRS_EVENT_ME_ATTACH :
            TRACE (( 1, "ADL_GPRS_EVENT_ME_ATTACH" ));    
        break;
        
        case ADL_GPRS_EVENT_ME_UNREG :
            TRACE (( 1, "ADL_GPRS_EVENT_ME_UNREG" ));    
        break;
        
        case ADL_GPRS_EVENT_ME_UNREG_SEARCHING :
            TRACE (( 1, "ADL_GPRS_EVENT_ME_UNREG_SEARCHING" ));    
        break;
        
        default :
            TRACE (( 1, "Embedded : GPRS_Handler Event not treated"));
        break;
    }

    return sReturn;
}



/***************************************************************************/
/*  Function   : FCM_ControlHandler                                        */
/*-------------------------------------------------------------------------*/
/*  Objet      : FCM Control Events Handler                                */
/*                                                                         */
/*  Return     : return value is not relevant                              */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from GPRS Service               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool FCM_ControlHandler( u8 Event)
{
    switch ( Event )
    {
        case ADL_FCM_RET_ERROR_GSM_GPRS_ALREADY_OPENNED :
            TRACE (( 1, "Flow GSM already Opened"));
        break;
        
        case ADL_RET_ERR_PARAM :
            TRACE (( 1, "Open Flow GPRS Parameters Error"));
        break;
        
        case ADL_RET_ERR_ALREADY_SUBSCRIBED :
            TRACE (( 1, "Flow GPRS already subscribed"));
        break;
        
        case ADL_FCM_EVENT_FLOW_OPENNED :
            TRACE (( 1, "ADL_FCM_EVENT_FLOW_OPENNED" ));
            
            // Check the request mode
            if ( ping_RequestMode == 1 )
            {
                /* Sending the First Ping */
                SendPingPacket();
            }
        break;
        
        case ADL_FCM_EVENT_FLOW_CLOSED :
            TRACE (( 1, "ADL_FCM_EVENT_FLOW_CLOSED" ));
        break;
        
        case ADL_FCM_EVENT_RESUME :
            TRACE (( 1, "ADL_FCM_EVENT_RESUME" ));
            
            /* Start Timer */
            Ping_Timer = adl_tmrSubscribe ( FALSE, ping_Time, ADL_TMR_TYPE_100MS, Ping_TimerHandler );
        break;
        
        case ADL_FCM_EVENT_MEM_RELEASE :
            TRACE (( 1, "ADL_FCM_EVENT_MEM_RELEASE" ));
        break;
        
        default :
            TRACE (( 1, "Embedded : FCM_ControlHandler Event not processed" ));
        break;
    }

    return TRUE;
}



/***************************************************************************/
/*  Function   : FCM_DataHandler                                           */
/*-------------------------------------------------------------------------*/
/*  Objet      : FCM Data Events Handler                                   */
/*                                                                         */
/*  Return     : return TRUE to release the credit, or FALSE if the credit */
/*                 must not be released                                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from GPRS Service               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool FCM_DataHandler ( u16 DataLen, u8 * Data )
{
    u8 result;

    TRACE (( 1, "\r\n<- Receive FCM Data Blocks \r\n"));
    DUMP ( 1, Data, DataLen );

    //Check the Ping response
    result = ip_check_ping ( Data );
        
    if ( result == 0 )
    {
        adl_atSendResponse ( ADL_AT_UNS,"\r\nPing Rsp OK\r\n");
    }
    else if ( result == 8 )
    {
        adl_atSendResponse ( ADL_AT_UNS,"\r\nPing Rsp KO : bad chksum\r\n");
    }
    else if ( result == 7 )
    {
        adl_atSendResponse ( ADL_AT_UNS,"\r\nEcho Reply OK\r\n");
    }

    // If we have really received an IP Packet
    if ( result == 0 || result == 8 || result == 7 )
    {
        // Count one more received packet
        Ping_Rec++;
    }
    
    return TRUE;
}
