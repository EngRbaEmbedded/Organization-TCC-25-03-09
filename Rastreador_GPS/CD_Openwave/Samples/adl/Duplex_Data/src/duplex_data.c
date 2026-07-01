/********************************************************************************************/
/*  duplex_data.c   -  Copyright Wavecom S.A. (c) 2002                                      */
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
/*  File       : duplex_data.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL Half/Full Duplex Data Sample                          */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Duplex_Data\src\duplex_data.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.08.04 | DPO    | 1.6            | * Update for serial link state swit
 *           |        |                | ch process                         
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.5            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.3            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  22.07.03 | dpo    | 1.2            | * Remove warnings for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  18.12.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "multi_app.h"
#include "duplex_data.h"

/* Constants */

// Application Name
static const ascii * dxdata_name = "Wavecom Half/Full Duplex Data";

// Commands strings
static const ascii * DXDATA_CMD_START = "at+DATASTART";

static const ascii * _DXDATA_CMD_DATA = "at+DATA";
#define DXDATA_CMD_DATA ( ascii * ) _DXDATA_CMD_DATA


/* variables */
#define NB_PACKET_MAX   256 
#define HALF_DATA         1
#define FULL_DATA         2
#define ALL_SENT          3

adl_tmr_t *tmr_duplex_data;
ascii phonenumber[20];
u16 data_counter = 0;
s8 V24handle, GSMhandle;
u8 AppliMode, nb_rang = 1, sample_version;
u8 common_timeout_period = 5;
u8 last_timeout_period   = 20;
u8 DATA_TRACE_LEVEL;
bool MasterSendAll, SlaveSendAll;

// Maximum Packet Nb
static u16 PacketMaxNb;


/***************************************************************************/
/*  Function   : dxdata_run                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool dxdata_run ( u8 Port )
{
    TRACE (( DATA_TRACE_LEVEL, "Start Duplex Data application" ));
    
    // Subscribe to DATA command
    adl_atCmdSubscribe ( DXDATA_CMD_DATA, Cmd_DATA_Handler, ADL_CMD_TYPE_TEST|ADL_CMD_TYPE_PARA|0x0032);
    
    // Subscribe to call service
    adl_callSubscribe ( CALL_DATA_Handler );
    
    return TRUE;
}



/***************************************************************************/
/*  Function   : dxdata_stop                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void dxdata_stop ( void )
{
    TRACE (( DATA_TRACE_LEVEL, "Stop Duplex Data application" ));
    
    // Unsubscribe from DATA command
    adl_atCmdUnSubscribe ( DXDATA_CMD_DATA, Cmd_DATA_Handler );
    
    // Unsubscribe from call service
    adl_callUnsubscribe ( CALL_DATA_Handler );
}



/***************************************************************************/
/*  Function   : dxdata_init                                               */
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
void dxdata_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    DATA_TRACE_LEVEL = ApplicationData->AppTrcID;

    TRACE (( DATA_TRACE_LEVEL, "Duplex Data sample init" ));
    TRACE (( DATA_TRACE_LEVEL, __DATE__ ));
    TRACE (( DATA_TRACE_LEVEL, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = dxdata_name;
    ApplicationData->AppCmd = DXDATA_CMD_START;
    ApplicationData->AppStart = dxdata_run;
    ApplicationData->AppStop  = dxdata_stop;
}




/***************************************************************************/
/*  Function   : Cmd_DATA_Handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex Data Command Handler                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Cmd_DATA_Handler(adl_atCmdPreParser_t *paras)
{
    ascii *param0, *P2;
    
    switch ( paras->Type )
    {
        case ADL_CMD_TYPE_TEST:
        {
            ascii StrRsp [ 50 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-1),(20),(1-256)\r\n", DXDATA_CMD_DATA + 2 );
            adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;

        case ADL_CMD_TYPE_PARA:
            // Reset global variable
            MasterSendAll = FALSE;
            SlaveSendAll  = FALSE;
            
            // Get Parameters
            param0 = ADL_GET_PARAM(paras, 0);
            sample_version = (u8)wm_atoi(param0)+1;
            wm_strcpy(phonenumber, ADL_GET_PARAM(paras, 1));
            P2 = ADL_GET_PARAM ( paras, 2 );
            
            // Set Packet number
            PacketMaxNb = P2 ? wm_atoi ( P2 ) : NB_PACKET_MAX;
            
            // Parameter Check
            if ( !wm_strlen(phonenumber)
              || ( wm_strlen(phonenumber) > 20 )
              || ( ( phonenumber[0] != '+' ) && !wm_isnumstring(phonenumber) )
              || ( ( phonenumber[0] == '+' ) && !wm_isnumstring(&phonenumber[1]) )
              || ( (sample_version != HALF_DATA) && (sample_version != FULL_DATA) ) )
            {
                // Param error
                adl_atSendResponse(ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), "\r\nWRONG PARAMETERS\r\n");
                return;
            }

            // This Application is the Master Application
            AppliMode = APP_MODE_MASTER;
                
            // Open V24 and GSM Data Flows for Master
            GSMhandle = adl_fcmSubscribe(ADL_FCM_FLOW_GSM_DATA,
                                         FCM_GSM_ctrl_Handler, FCM_GSM_data_Handler);
            V24handle = adl_fcmSubscribe(ADL_FCM_FLOW_V24_MASTER,
                                         FCM_V24_ctrl_Handler, FCM_V24_data_Handler);
        break;
    }
}

/***************************************************************************/
/*  Function   : CALL_DATA_Handler                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex Data Call Service Events Handler       */
/*                                                                         */
/*  Return     : sReturn to or not to forward the Event                    */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from Call Service               */
/*--------------------+---+---+---+----------------------------------------*/
/*  Call_ID           |   |   |   |  Call ID                               */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s8 CALL_DATA_Handler(u16 Event, u32 Call_ID)
{
    s8 sReturn = ADL_CALL_FORWARD;       // by default - forwarding all answer to ext app
    
    switch (Event)
    {
        case ADL_CALL_EVENT_RING_DATA:
            TRACE (( DATA_TRACE_LEVEL, "ring %d", nb_rang));
            nb_rang++;
            if (nb_rang > 4)
            {
                // This Application is the slave Application
                AppliMode = APP_MODE_SLAVE;

                // Open V24 and GSM Data Flows for Slave
                GSMhandle = adl_fcmSubscribe(ADL_FCM_FLOW_GSM_DATA,
                                             FCM_GSM_ctrl_Handler, FCM_GSM_data_Handler);
                V24handle = adl_fcmSubscribe(ADL_FCM_FLOW_V24_MASTER,
                                             FCM_V24_ctrl_Handler, FCM_V24_data_Handler);
                sReturn = ADL_CALL_NO_FORWARD_ATA;
                TRACE (( DATA_TRACE_LEVEL, "4 rings received, answering ..."));
                nb_rang = 1;
            }
        break;

        case ADL_CALL_EVENT_SETUP_OK:
            // Make sure this is our phone call
            if ( AppliMode == APP_MODE_MASTER )
            {
                TRACE (( DATA_TRACE_LEVEL, "Sending Switch AT -> DATA ..."));
                adl_fcmSwitchV24State(V24handle, ADL_FCM_V24_STATE_DATA);
            }
        break;

        case ADL_CALL_EVENT_NO_CARRIER:
            // Communication problem, Close everything
        case ADL_CALL_EVENT_HANGUP_OK:
            // Switch back V24 to AT mode
            TRACE (( DATA_TRACE_LEVEL, "Sending Switch DATA -> AT ..."));
            adl_fcmSwitchV24State(V24handle, ADL_FCM_V24_STATE_AT);
            
            // Close GSM Data Flow
            TRACE (( DATA_TRACE_LEVEL, "Unsubscribing GSM Flow ..."));
            adl_fcmUnsubscribe(GSMhandle);
            sReturn = ADL_CALL_NO_FORWARD;
        break;
    }

    return sReturn;
}

/***************************************************************************/
/*  Function   : FCM_V24_data_Handler                                      */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex V24 Data Handler                       */
/*                                                                         */
/*  Return     : TRUE                                                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  datalength        |   |   |   |  length of the data                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  data              |   |   |   |  string of the data                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool FCM_V24_data_Handler(u16 datalength, u8 *data)
{
    TRACE (( DATA_TRACE_LEVEL, "V24 Data Event Handler : %d", datalength ));
    return TRUE;
}

/***************************************************************************/
/*  Function   : FCM_V24_ctrl_Handler                                      */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex V24 Control Handler                    */
/*                                                                         */
/*  Return     : TRUE                                                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  event             |   |   |   |  FCM event                             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool FCM_V24_ctrl_Handler(u8 event)
{
    TRACE (( DATA_TRACE_LEVEL, "V24 Control Event Handler : %d", event ));
    switch (event)
    {
        case ADL_FCM_EVENT_FLOW_OPENNED:
            TRACE (( DATA_TRACE_LEVEL, "V24 Flow Openned" ));
            
            // Slave switch
            if ( AppliMode != APP_MODE_MASTER )
            {
                TRACE (( DATA_TRACE_LEVEL, "Sending Switch AT -> DATA ..."));
                adl_fcmSwitchV24State(V24handle, ADL_FCM_V24_STATE_DATA);
            }
        break;
        
        case ADL_FCM_EVENT_V24_DATA_MODE :
        {
            TRACE (( DATA_TRACE_LEVEL, "Switched to data mode" ));
            if ( AppliMode == APP_MODE_MASTER )
            {
                u8 smallbuf[3];
                // Master sends the type of duplex data transfer (HALF or FULL) to Slave
                wm_sprintf(smallbuf, "%d", sample_version);
                adl_fcmSendData(GSMhandle, (u8 *)smallbuf, (u16)(wm_strlen(smallbuf)));
            }
        }
        break;
            
        case ADL_FCM_EVENT_V24_AT_MODE :
            TRACE (( DATA_TRACE_LEVEL, "Switched to at mode" ));
            
            // Unsubscribe V24 flow
            adl_fcmUnsubscribe(V24handle);
        break;

       	case ADL_FCM_EVENT_FLOW_CLOSED:
            TRACE (( DATA_TRACE_LEVEL, "V24 Flow Closed" ));
        break;
    }
    return TRUE;
}

/***************************************************************************/
/*  Function   : FCM_GSM_data_Handler                                      */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex GSM Data Handler                       */
/*                                                                         */
/*  Return     : TRUE                                                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  datalength        |   |   |   |  length of the data                    */
/*--------------------+---+---+---+----------------------------------------*/
/*  data              |   |   |   |  string of the data                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool FCM_GSM_data_Handler(u16 datalength, u8 *data)
{
    ascii *str_received;
	u8 data_received;
    bool special_guest = FALSE;
    
    TRACE (( DATA_TRACE_LEVEL, "GSM Data Event Handler, length : %d ", datalength ));
    
	if (datalength == 1)
	{
        str_received = adl_memGet(datalength);
        wm_strcpy(str_received, data);
	    data_received = wm_atoi(str_received);

        if ( AppliMode == APP_MODE_MASTER )    
        {
            if ( (data_received == HALF_DATA) || (data_received == FULL_DATA) )
            {
                if ( sample_version & data_received )
                {
                    TRACE (( DATA_TRACE_LEVEL, "Master starts sending packets" ));
                    // get the Master to send packets
                    data_Send();
                }
                else
                {
                    TRACE (( DATA_TRACE_LEVEL, "!!! M %.2x - S %.2x", sample_version, data_received));
                }
            }
            else if (data_received == ALL_SENT)
            {
                TRACE (( DATA_TRACE_LEVEL, "Slave says to Master ALL_SENT" ));
                // now the Master knows the Slave has sent all his packets
                SlaveSendAll = TRUE;
                if (MasterSendAll)
                {
                    // It is all done ...
                    // Master Hang up call
                    adl_callHangup();
                }
            }
            else
            {
                // Thought it was the right one but it wasn't
                special_guest = TRUE;
            }
        }
        else
        {
            if ( data_received == FULL_DATA )
            {
                TRACE (( DATA_TRACE_LEVEL, "Master says to Slave FULL_DATA" ));
                // sent back info to Master
                adl_fcmSendData(GSMhandle, (u8 *)str_received, (u16)(wm_strlen(str_received)));
                // Start timer to send data
                tmr_duplex_data = adl_tmrSubscribe(FALSE, common_timeout_period, ADL_TMR_TYPE_100MS, Tmr_DATA_Handler);
            }
            else if ( data_received == HALF_DATA )
            {
                TRACE (( DATA_TRACE_LEVEL, "Master says to Slave HALF_DATA" ));
                // sent back info to Master
                adl_fcmSendData(GSMhandle, (u8 *)str_received, (u16)(wm_strlen(str_received)));
            }
            else
            {
                // Thought it was the right one but it wasn't
                special_guest = TRUE;
            }   
        }
        adl_memRelease(str_received);
    }
    if ( (datalength != 1) || special_guest )
    {
        ascii buffer[50];
        wm_strcpy(buffer, "Rec {");
        wm_strncat(buffer, data, datalength);
        buffer[datalength+5]=0;
        wm_strcat(buffer, "}\r\n");
#ifndef __REMOTETASKS__
        adl_fcmSendData(V24handle, (u8 *)buffer, (u16)(wm_strlen(buffer)));
#else
        adl_atSendResponse(ADL_AT_RSP, buffer);
#endif
        special_guest = FALSE;
    }
    return TRUE;
}

/***************************************************************************/
/*  Function   : FCM_GSM_ctrl_Handler                                      */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex GSM Control Handler                    */
/*                                                                         */
/*  Return     : TRUE                                                      */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  event             |   |   |   |  FCM event                             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool FCM_GSM_ctrl_Handler(u8 event)
{
    TRACE (( DATA_TRACE_LEVEL, "GSM Control Event Handler : %d", event ));
    switch (event)
    {
       	case ADL_FCM_EVENT_FLOW_OPENNED:
            TRACE (( DATA_TRACE_LEVEL, "GSM Flow Openned" ));            
            if ( AppliMode == APP_MODE_MASTER )
            {
                TRACE (( DATA_TRACE_LEVEL, "Calling Slave..." ));
                // Call the Slave
                adl_callSetup ( phonenumber, ADL_CALL_MODE_DATA );
            }
        break;
        
       	case ADL_FCM_EVENT_FLOW_CLOSED:
            TRACE (( DATA_TRACE_LEVEL, "GSM Flow Closed" ));
        break;
    }
    return TRUE;
}

/***************************************************************************/
/*  Function   : data_Send                                                 */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex Data Send                              */
/*                                                                         */
/***************************************************************************/
void data_Send()
{
    ascii buf[50];
    u8 timeout_period = (data_counter == PacketMaxNb) ? last_timeout_period : common_timeout_period;

    // Building buffer        
    if (AppliMode == APP_MODE_MASTER)
    {
        wm_sprintf(buf, "Sent from Master [%.3d]", data_counter++);
        TRACE (( DATA_TRACE_LEVEL, "M" ));
    }
    else
    {
        wm_sprintf(buf, "Sent from Slave [%.3d]", data_counter++);
    }
    
    // Sending Data
    if ( !adl_fcmSendData(GSMhandle, (u8 *)buf, (u16)(wm_strlen(buf))) )
    {
        // Start timer to send further data
        tmr_duplex_data = adl_tmrSubscribe(FALSE, timeout_period, ADL_TMR_TYPE_100MS, Tmr_DATA_Handler);
    }
    else
    {
        TRACE (( DATA_TRACE_LEVEL, "ERROR Sending Data %d ...", data_counter));
    }
}

/***************************************************************************/
/*  Function   : Tmr_DATA_Handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Full / Half Duplex Data transfer Timer Handler            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  timer_id          |   |   |   |  timer id                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void Tmr_DATA_Handler(u8 timer_id)
{
    if (data_counter == PacketMaxNb)
    {
        // reset counter
        data_counter = 0;
        
        if (AppliMode == APP_MODE_MASTER)
        {
            // Master has sent all his packets
            MasterSendAll = TRUE;
            TRACE (( DATA_TRACE_LEVEL, "Master has sent all his packets" ));
    
            if ( SlaveSendAll || (sample_version == HALF_DATA) )
            {
                // Either half data duplex transfer 
                // Or full data duplex transfer and both Slave and Master have sent all their packets
                
                // Master Hang up call
                adl_callHangup();
            }
        }
        else
        {
            u8 smallbuf[3];
            // Full data duplex transfer, let the Master know that the Slave has sent all his packets.
            wm_sprintf(smallbuf, "%d", ALL_SENT);
            adl_fcmSendData(GSMhandle, (u8 *)smallbuf, (u16)(wm_strlen(smallbuf)));
        }
    }
    else
    {
        // keep sending data
        TRACE (( DATA_TRACE_LEVEL, "keep sending packets" ));
        data_Send();
    }
}
