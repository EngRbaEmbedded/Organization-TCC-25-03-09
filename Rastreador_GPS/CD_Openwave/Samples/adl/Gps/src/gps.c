/********************************************************************************************/
/*  gps.c   -  Copyright Wavecom S.A. (c) 2004                                              */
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
/*  File       : gps.c                                                     */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Gps\src\gps.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.08.04 | DPO    | 1.1            | * FIX on AT+GPSGET command in actio
 *           |        |                | n mode                             
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/


/* -------- */
/* Includes */
/* -------- */

#include "adl_global.h"
#include "multi_app.h"


/* --------- */
/* Constants */
/* --------- */

// Application name
static const ascii * gps_NameBuffer = "Wavecom GPS";

// Commands strings
static const ascii * GPS_CMD_START  = "at+GPSSTART";
static const ascii * GPS_CMD_GPSCFG = "at+GPSCFG";
static const ascii * GPS_CMD_GPSGET = "at+GPSGET";

// GPS application objects
enum
{
    GPS_OBJ_GPSAUTOSTART = 1,   // GPS Auto Start parameter (GPS handler returned value)
    GPS_OBJ_POLLINGTIMER,       // Polling timer for subscription
    
    GPS_OBJ_NB
};


/* --------- */
/* Variables */
/* --------- */
static u8   gps_TraceLevel; // Trace Level defined on entry point

static s8   gps_GpsHandle;      // GPS service handle
static bool gps_GpsAutoStart;   // GPS autostart parameter (to allow or not hardware reset)
static u8   gps_PollingTimer;   // Polling Time for GPS service subscription


/****************************************************************************/
/*  Function   : gps_GpsHandler                                             */
/*--------------------------------------------------------------------------*/
/*  Object : Gps events handler                                             */
/*                                                                          */
/*  Return : According to GpsAutoStart parameter                            */
/*                                                                          */
/*--------------------+---+---+---+-----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* Event              | X |   |   | Notified event                          */
/*--------------------+---+---+---+-----------------------------------------*/
/* GPSData            | X |   |   | Polling GPS Data                        */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
bool gps_GpsHandler ( adl_gpsEvent_e Event, adl_gpsData_t * GPSData )
{
    TRACE (( gps_TraceLevel, "GPS Event Handler : %d", Event ));
    
    // Switch on event
    switch ( Event )
    {
        case ADL_GPS_EVENT_POLLING_DATA :
        {
            // Received data from GPS
            ascii RspStr [ 80 ];
            
            // Build string
            wm_sprintf ( RspStr, "\r\n+GPSTIME: %s,%s\r\n", GPSData->Position.UTC_time, GPSData->Position.date );
            adl_atSendResponse ( ADL_AT_UNS, RspStr );
        }
        break;
    }
    
    return gps_GpsAutoStart;
}


/****************************************************************************/
/*  Function   : gps_CmdGPSCFGHandler                                       */
/*--------------------------------------------------------------------------*/
/*  Object : +GPSCFG command handler                                        */
/*                                                                          */
/*--------------------+---+---+---+-----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* Command            | X |   |   | Received command data                   */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
void gps_CmdGPSCFGHandler ( adl_atCmdPreParser_t * Command )
{
    TRACE (( gps_TraceLevel, "+GPSCFG command" ));
    
    // Switch on command type
    switch ( Command->Type )
    {
        case ADL_CMD_TYPE_TEST :
        {
            ascii StrRsp [ 30 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-1),(0-255)\r\n", GPS_CMD_GPSCFG + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), StrRsp );
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            ascii StrRsp [ 30 ];
            wm_sprintf ( StrRsp, "\r\n%s: %d,%d,%d\r\n", GPS_CMD_GPSCFG + 2, gps_GpsAutoStart, gps_PollingTimer, adl_gpsGetState() );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), StrRsp );
        }
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            ascii * P0 = ADL_GET_PARAM ( Command, 0 ),
                  * P1 = ADL_GET_PARAM ( Command, 1 );
            u8 iP0 = ( P0 && P0[0] ) ? ( wm_atoi ( P0 ) ? 1 : 0 ) : gps_GpsAutoStart,
               iP1 = ( P1 && P1[0] ) ? wm_atoi ( P1 ) : gps_PollingTimer;
            
            // Update Autostart
            if ( iP0 != gps_GpsAutoStart )
            {
                // Update in RAM
                gps_GpsAutoStart = iP0;
                
                // Update in flash
                adl_flhWrite ( gps_NameBuffer, GPS_OBJ_GPSAUTOSTART, 1, &gps_GpsAutoStart );
            }
            
            // Update PollingTimer
            if ( iP1 != gps_PollingTimer )
            {
                // Update in RAM
                gps_PollingTimer = iP1;
                
                // Update in flash
                adl_flhWrite ( gps_NameBuffer, GPS_OBJ_POLLINGTIMER, 1, &gps_PollingTimer );
                
                // Unsubscribe and re-subscribe with new polling time
                adl_gpsUnsubscribe ( gps_GpsHandle );
                gps_GpsHandle = adl_gpsSubscribe ( gps_GpsHandler, gps_PollingTimer );
            }
        }
        break;
    }
    
    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_OK );
}


/****************************************************************************/
/*  Function   : gps_CmdGPSGETHandler                                       */
/*--------------------------------------------------------------------------*/
/*  Object : +GPSGET command handler                                        */
/*                                                                          */
/*--------------------+---+---+---+-----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* Command            | X |   |   | Received command data                   */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/
void gps_CmdGPSGETHandler ( adl_atCmdPreParser_t * Command )
{
    TRACE (( gps_TraceLevel, "+GPSGET command" ));
    
    // Switch on command type
    switch ( Command->Type )
    {
        case ADL_CMD_TYPE_TEST :
        {
            ascii StrRsp [ 30 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-2)\r\n", GPS_CMD_GPSGET + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_ACT :
            // Behave as "=0"
        case ADL_CMD_TYPE_PARA :
        {
            ascii * P0 = Command->ParaList ? ADL_GET_PARAM ( Command, 0 ) : NULL;
            u8 iP0 = ( P0 && P0[0] ) ? wm_atoi ( P0 ) : 0;
            
            // Check parameter
            if ( iP0 > 2 )
            {
                // Out of range
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
            else
            {
                ascii RspStr [ 80 ];
                adl_gpsPosition_t Position;
                adl_gpsSpeed_t    Speed;
                adl_gpsSatView_t  SatView;
                
                // Build response string
                wm_sprintf ( RspStr, "\r\n%s: ", GPS_CMD_GPSGET + 2 );
                
                // Switch on mode
                switch ( iP0 )
                {
                    case 0 :
                        // Get position
                        adl_gpsGetPosition ( gps_GpsHandle, &Position );
                        wm_sprintf ( RspStr + wm_strlen ( RspStr ), "%s,%s,%s,%s\r\n",
                                     Position.latitude,
                                     Position.latitude_Indicator,
                                     Position.longitude,
                                     Position.longitude_Indicator );
                    break;
                    
                    case 1 :
                        // Get speed
                        adl_gpsGetSpeed ( gps_GpsHandle, &Speed );
                        wm_sprintf ( RspStr + wm_strlen ( RspStr ), "%s,%s\r\n",
                                     Speed.course,
                                     Speed.speed_km_p_hour );
                    break;
                    
                    case 2 :
                        // Get satellite view
                        adl_gpsGetSatView ( gps_GpsHandle, &SatView );
                        wm_sprintf ( RspStr + wm_strlen ( RspStr ), "%d\r\n",
                                     SatView.Sat_view );
                    break;
                }
                
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), RspStr );
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_OK );
            }
        }
        break;
    }
}


/***************************************************************************/
/*  Function   : gps_run                                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* Port               | X |   |   | Start command port                     */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool gps_run ( u8 Port )
{
    bool bReturn = TRUE;
    
    TRACE (( gps_TraceLevel, "Start GPS application" ));
    
    // Init Parameters
    
    // GPS Auto Start
    if ( adl_flhExist ( gps_NameBuffer, GPS_OBJ_GPSAUTOSTART ) > 0 )
    {
        // Read from flash
        adl_flhRead ( gps_NameBuffer, GPS_OBJ_GPSAUTOSTART, 1, &gps_GpsAutoStart );
    }
    else
    {
        // Default value
        gps_GpsAutoStart = FALSE;
    }
    TRACE (( gps_TraceLevel, "GpsAutoStart : %d", gps_GpsAutoStart ));
    
    // Polling Time
    if ( adl_flhExist ( gps_NameBuffer, GPS_OBJ_POLLINGTIMER ) > 0 )
    {
        // Read from flash
        adl_flhRead ( gps_NameBuffer, GPS_OBJ_POLLINGTIMER, 1, &gps_PollingTimer );
    }
    else
    {
        // Default value
        gps_PollingTimer = 3;
    }
    TRACE (( gps_TraceLevel, "PollingTimer : %d", gps_PollingTimer ));
    
    // Subscribe to GPS service
    gps_GpsHandle = adl_gpsSubscribe ( gps_GpsHandler, gps_PollingTimer );
    
    // Check if GPS is available
    if ( gps_GpsHandle == ADL_GPS_RET_ERR_NO_Q25_PRODUCT )
    {
        // Notify
        adl_atSendResponse ( ADL_AT_PORT_TYPE ( Port, ADL_AT_INT ), "\r\n[GPS sample] not a Q25 product...\r\n" );
        bReturn = FALSE;
    }
    else
    {
        // Subscribe to AT commands
        adl_atCmdSubscribe ( GPS_CMD_GPSCFG, gps_CmdGPSCFGHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x21 );
        adl_atCmdSubscribe ( GPS_CMD_GPSGET, gps_CmdGPSGETHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_ACT  | ADL_CMD_TYPE_PARA | 0x11 );
    }
    
    return bReturn;
}


/***************************************************************************/
/*  Function   : gps_stop                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : Stop Application Function                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void gps_stop ( void )
{
    TRACE (( gps_TraceLevel, "Stop GPS application" ));
    
    // Unsubscribe from GPS service
    adl_gpsUnsubscribe ( gps_GpsHandle );
    
    // Unsubscribe from AT commands
    adl_atCmdUnSubscribe ( GPS_CMD_GPSCFG, gps_CmdGPSCFGHandler );
    adl_atCmdUnSubscribe ( GPS_CMD_GPSGET, gps_CmdGPSGETHandler );
}


/***************************************************************************/
/*  Function   : gps_init                                                  */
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
void gps_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    gps_TraceLevel = ApplicationData->AppTrcID;
    
    TRACE (( gps_TraceLevel, "GPS sample init" ));
    TRACE (( gps_TraceLevel, __DATE__ ));
    TRACE (( gps_TraceLevel, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = gps_NameBuffer;
    ApplicationData->AppCmd = GPS_CMD_START;
    ApplicationData->AppStart = gps_run;
    ApplicationData->AppStop = gps_stop;
    
    // Object nb required
    ApplicationData->ObjRange = GPS_OBJ_NB - 1;
}
