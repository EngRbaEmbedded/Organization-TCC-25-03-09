/********************************************************************************************/
/*  adl_gps.h  -  Copyright Wavecom S.A. (c) 2004                                           */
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

/****************************************************************************/
/* File    :   adl_gps.h                                                    */
/*                                                                          */
/* Scope   :   GPS service definitions                                      */
/*                                                                          */
/*{{SHUT_OUT_HEAD_BEGIN<<adl_gps.c>>}}*/

/*       adl_gpsSubscribe ()                                                */
/*       adl_gpsUnsubscribe ()                                              */
/*       adl_gpsGetState ()                                                 */
/*       adl_gpsGetPosition ()                                              */
/*       adl_gpsGetSpeed ()                                                 */
/*       adl_gpsGetSatView ()                                               */

/*{{SHUT_OUT_HEAD_END<<adl_gps.c>>}}*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_gps.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_GPS_H__
#define __ADL_GPS_H__

/*************/
/* Constants */
/*************/

/* Specific GPS service error codes */
#define ADL_GPS_RET_ERR_NO_Q25_PRODUCT  ADL_RET_ERR_SPECIFIC_BASE

/* GPS max handles number */
#define ADL_GPS_HANDLE_MAX  0x7F

/* Structures Constants definitions */
#define _S_UTC_TIME     11
#define _S_DATE         7
#define _S_POSITION     12
#define _S_SAT          3
#define _S_ALTITUDE     7
#define _S_HDOP         8
#define _S_GEOID_SEP    8
#define _S_AGE_DIF_COR  8
#define _S_DIF_REF_ID   8
#define _S_COURSE       7
#define _S_SPEED        8
#define _S_INDICATOR    2
#define _NB_SAT_MAX     16

/*********/
/* Types */
/*********/

/* GPS service events */
typedef enum
{
    ADL_GPS_EVENT_RESETING_HARDWARE,    // Trying to reset product after have set the GPS internal mode
    ADL_GPS_EVENT_EXT_MODE,             // Reset refused : will be on internal mode on next product start-up
    ADL_GPS_EVENT_IDLE,                 // GPS driver in IDLE mode, ready to read data
    ADL_GPS_EVENT_POLLING_DATA          // Data read from GPS driver
} adl_gpsEvent_e;

/* GPS service states */
typedef enum
{
    ADL_GPS_STATE_INIT,                 // Service initialization state
    ADL_GPS_STATE_NO_Q25,               // Not a Q25 product
    ADL_GPS_STATE_RESETING_HARDWARE,    // Trying to reset product after have set the GPS internal mode
    ADL_GPS_STATE_EXT_MODE,             // Reset refused : will be on internal mode on next product start-up
    ADL_GPS_STATE_IDLE                  // GPS driver in IDLE mode, ready to read data
} adl_gpsState_e;

/* Position structure */
typedef struct
{
    ascii UTC_time [_S_UTC_TIME];           /* hhmmss.sss */ 
    ascii date [_S_DATE];                   /* ddmmyy */
    ascii latitude [_S_POSITION];           /* ddmm.mmmm */
    ascii latitude_Indicator[_S_INDICATOR]; /* N - S */
    ascii longitude [_S_POSITION];          /* dddmm.mmmm */
    ascii longitude_Indicator[_S_INDICATOR];/* E - W */
    ascii status[_S_INDICATOR];
    ascii P_Fix[_S_INDICATOR];
    ascii sat_used [_S_SAT];                /* Satellites used */
    ascii HDOP [_S_HDOP];                   /* Horizontal Dilution of Precision */
    ascii altitude [_S_ALTITUDE];           /* MSL Altitude */
    ascii altitude_Unit[_S_INDICATOR];
    ascii geoid_Sep [_S_GEOID_SEP];         /* geoid correction */
    ascii geoid_Sep_Unit[_S_INDICATOR];
    ascii Age_Dif_Cor [_S_AGE_DIF_COR];     /* Age of Differential correction */
    ascii Dif_Ref_ID [_S_DIF_REF_ID];       /* Diff Ref station ID */
    ascii magneticVariation[_S_COURSE];     /* magnetic variation : not available for sirf technology */
} adl_gpsPosition_t;

/* Speed structure (Speed refer on true north) */
typedef struct
{
    ascii course [_S_COURSE];           /* degrees */
    ascii speed_knots [_S_SPEED];
    ascii speed_km_p_hour [_S_SPEED];
} adl_gpsSpeed_t;

/* Satellite structure */
typedef struct
{
    u8 id;          /* range 1 to 32*/
    u8 elevation;   /* maximum 90 */
    u32 azimuth;    /* range 0 to 359 */
    s8 SNR ;        /* range 0 to 99, -1 when not tracking*/
} adl_gpsSatellite_t;

/* Satellite view structure */
typedef struct
{
    u8 NB_Msg ;                             /* Number of messages */
    u8 MSG_Number ;                         /* Message Number */
    u8 Sat_view ;                           /* Satellites in view */
    adl_gpsSatellite_t sat [_NB_SAT_MAX];   /* array for informations about differents satellites */
} adl_gpsSatView_t;

/* Full GPS data structure */
typedef struct
{
    adl_gpsPosition_t   Position;
    adl_gpsSpeed_t      Speed;
    adl_gpsSatView_t    SatView;
} adl_gpsData_t;

/* GPS handler type */
typedef bool ( * adl_gpsHdlr_f ) ( adl_gpsEvent_e Event, adl_gpsData_t * GpsData );

/**************/
/* Prototypes */
/**************/

/*{{SHUT_OUT_BODY_BEGIN<<adl_gps.c>>}}*/


/****************************************************************************/
/*  Function   : adl_gpsSubscribe                                           */
/*--------------------------------------------------------------------------*/
/*  Object : Subscribe to the GPS service                                   */
/*                                                                          */
/*  Return : >= 0 GPS handle on success                                     */
/*           ADL_RET_ERR_PARAM on parameter error                           */
/*           ADL_RET_ERR_NO_MORE_HANDLES if there is no more free handle    */
/*           ADL_GPS_RET_ERR_NO_Q25_PRODUCT if the current product is       */
/*           not a Q25 one                                                  */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* GpsHandler         | x |   |   | GPS service handler                     */
/*--------------------+---+---+---+-----------------------------------------*/
/* PollingTime        | x |   |   | Required polling time                   */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/

s8 adl_gpsSubscribe ( adl_gpsHdlr_f GpsHandler, u32 PollingTime );



/****************************************************************************/
/*  Function   : adl_gpsUnsubscribe                                         */
/*--------------------------------------------------------------------------*/
/*  Object : Unsubscribe from the GPS service                               */
/*                                                                          */
/*  Return : OK on success                                                  */
/*           ADL_RET_ERR_NOT_SUBSCRIBED if GPS service was not subscribed   */
/*           ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown      */
/*           ADL_RET_ERR_BAD_STATE if the service is in INIT state          */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* Handle             | x |   |   | GPS handle to unsubscribe from          */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/

s8 adl_gpsUnsubscribe ( u8 Handle );



/****************************************************************************/
/*  Function   : adl_gpsGetState                                            */
/*--------------------------------------------------------------------------*/
/*  Object : Returns the current service state                              */
/*                                                                          */
/*  Return : The current service start                                      */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/

adl_gpsState_e adl_gpsGetState ( void );



/****************************************************************************/
/*  Function   : adl_gpsGetPosition                                         */
/*--------------------------------------------------------------------------*/
/*  Object : Gets the current position read from GPS device                 */
/*                                                                          */
/*  Return : OK on success                                                  */
/*           ADL_RET_ERR_PARAM on parameter error                           */
/*           ADL_RET_ERR_NOT_SUBSCRIBED if GPS service was not subscribed   */
/*           ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown      */
/*           ADL_RET_ERR_BAD_STATE if the service is out of IDLE state      */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* Handle             | x |   |   | GPS service handle                      */
/*--------------------+---+---+---+-----------------------------------------*/
/* Position           |   | x |   | GPS position structure                  */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/

s8 adl_gpsGetPosition ( u8 Handle, adl_gpsPosition_t * Position );



/****************************************************************************/
/*  Function   : adl_gpsGetSpeed                                            */
/*--------------------------------------------------------------------------*/
/*  Object : Gets the current speed read from GPS device                    */
/*                                                                          */
/*  Return : OK on success                                                  */
/*           ADL_RET_ERR_PARAM on parameter error                           */
/*           ADL_RET_ERR_NOT_SUBSCRIBED if GPS service was not subscribed   */
/*           ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown      */
/*           ADL_RET_ERR_BAD_STATE if the service is out of IDLE state      */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* Handle             | x |   |   | GPS service handle                      */
/*--------------------+---+---+---+-----------------------------------------*/
/* Speed              |   | x |   | GPS speed structure                     */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/

s8 adl_gpsGetSpeed ( u8 Handle, adl_gpsSpeed_t * Speed );



/****************************************************************************/
/*  Function   : adl_gpsGetSatView                                          */
/*--------------------------------------------------------------------------*/
/*  Object : Gets the current satellite view read from GPS device           */
/*                                                                          */
/*  Return : OK on success                                                  */
/*           ADL_RET_ERR_PARAM on parameter error                           */
/*           ADL_RET_ERR_NOT_SUBSCRIBED if GPS service was not subscribed   */
/*           ADL_RET_ERR_UNKNOWN_HDL if the provided handle is unknown      */
/*           ADL_RET_ERR_BAD_STATE if the service is out of IDLE state      */
/*                                                                          */
/*--------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                            */
/*--------------------+---+---+---+-----------------------------------------*/
/* Handle             | x |   |   | GPS service handle                      */
/*--------------------+---+---+---+-----------------------------------------*/
/* SatView            |   | x |   | GPS satellite view structure            */
/*--------------------+---+---+---+-----------------------------------------*/
/****************************************************************************/

s8 adl_gpsGetSatView ( u8 Handle, adl_gpsSatView_t * SatView );





/*{{SHUT_OUT_BODY_END<<adl_gps.c>>}}*/

#endif // __ADL_GPS_H__
