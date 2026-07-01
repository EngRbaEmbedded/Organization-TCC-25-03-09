/********************************************************************************************/
/*  wm_gps.h   -  Copyright Wavecom S.A. (c) 2004											*/
/*																							*/
/*																							*/
/* DISCLAIMER OF WARRANTY																    */
/* ======================																    */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by Wavecom S.A. in relation to the Software of the uses to which it may be put by you,   */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. Wavecom S.A. shall furthermore be under no obligation      */
/* to provide support of any nature for the Software and the Documentation.				    */
/*																						    */
/* LIMIT OF LIABILITY																	    */
/* ==================																		*/
/* In no event shall Wavecom S.A. be liable for any loss or damages whatsoever or howsoever	*/
/* caused arising directly or indirectly in connection with this licence, the Software,		*/
/* its use or otherwise except to the extent that such liability may not be lawfully		*/
/* excluded. Notwithstanding the generality of the foregoing, Wavecom S.A. expressly		*/
/* excludes liability for indirect, special, incidental or consequential loss or damage		*/
/* which may arise in respect of the Software or its use, or in respect of other equipment	*/
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.	*/
/*																						    */
/********************************************************************************************/

/***************************************************************************/
/*  File       : wm_gps.h                                                  */
/*-------------------------------------------------------------------------*/
/*  Object     : structures for gps                                        */
/*                                                                         */
/*  contents   : header definition                                         */
/*                                                                         */
/*{{SHUT_OUT_HEAD_BEGIN<<opec_gps.c>>}}*/

/*       wm_gpsGetPosition ()                                               */
/*       wm_gpsGetSpeed ()                                                  */
/*       wm_gpsGetSatview ()                                                */

/*{{SHUT_OUT_HEAD_END<<opec_gps.c>>}}*/
/*                                                                         */
/*  Change     :                                                           */
/*-------------------------------------------------------------------------*/
/*   Date   | Author    | Modification                                     */
/*----------+-----------+--------------------------------------------------*/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_gps.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  11.05.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/
#ifndef __WM_GPS_H__
#define __WM_GPS_H__

/****************************************************************/
/* Structures Constants definitions */
/****************************************************************/

#define S_UTC_TIME      11
#define S_DATE          7
#define S_POSITION      12
#define S_SAT           3
#define S_ALTITUDE      7
#define S_HDOP          8
#define S_GEOID_SEP     8
#define S_AGE_DIF_COR   8
#define S_DIF_REF_ID    8
#define S_COURSE        7
#define S_SPEED         8
#define S_INDICATOR     2
#define NB_SAT_MAX      16



/****************************************************************/
/* data structures */
/****************************************************************/

// Position structure
typedef struct
{
	ascii UTC_time [S_UTC_TIME];		/* hhmmss.sss */ 
	ascii date [S_DATE];				/* ddmmyy */
	ascii latitude [S_POSITION]; 		/* ddmm.mmmm */
	ascii latitude_Indicator[S_INDICATOR];			/* N - S */
	ascii longitude [S_POSITION]; 		/* dddmm.mmmm */
	ascii longitude_Indicator[S_INDICATOR];			/* E - W */
	ascii status[S_INDICATOR];
	ascii P_Fix[S_INDICATOR]; 			
	ascii sat_used [S_SAT];						/* Satellites used */
	ascii HDOP [S_HDOP];					/* Horizontal Dilution of Precision */
	ascii altitude [S_ALTITUDE];			/* MSL Altitude */
	ascii altitude_Unit[S_INDICATOR];
	ascii geoid_Sep [S_GEOID_SEP];			/* geoid correction */
	ascii geoid_Sep_Unit[S_INDICATOR];
	ascii Age_Dif_Cor [S_AGE_DIF_COR];	/* Age of Differential correction */
	ascii Dif_Ref_ID [S_DIF_REF_ID];		/* Diff Ref station ID */
	ascii magneticVariation[S_COURSE];		/* magnetic variation : not available for sirf technology */
} wm_gpsPosition_t;



// Speed structure (Speed refer on true north)
typedef struct
{
	ascii course [S_COURSE];			/* degrees */
	ascii speed_knots [S_SPEED];
	ascii speed_km_p_hour [S_SPEED];
} wm_gpsSpeed_t;



// Satellite structure
typedef struct
{
	u8 id;						/* range 1 to 32*/
	u8 elevation;				/* maximum 90 */
	u32 azimuth;				/* range 0 to 359 */
	s8 SNR ;	/* range 0 to 99, -1 when not tracking*/
} wm_gpsSatellite_t;



// Satellite view structure
typedef struct
{
	u8 NB_Msg ;					/* Number of messages */
	u8 MSG_Number ;				/* Message Number */
	u8 Sat_view ;				/* Satellites in view */
	wm_gpsSatellite_t sat [NB_SAT_MAX];		/* array for informations about differents satellites*/
} wm_gpsSatView_t;



/********************************************************************************************/
/* Prototypes                                                                               */
/********************************************************************************************/

/*{{SHUT_OUT_BODY_BEGIN<<opec_gps.c>>}}*/


/***************************************************************************/
/*  Function   : wm_gpsGetPosition                                         */
/*-------------------------------------------------------------------------*/
/*  Objet      : Retrieve current position                                 */
/*                                                                         */
/*  Return     : OK if position retrieved                                  */
/*               ERROR if the module is not a Q25 one                      */
/*                  or if the GPS is not in internal mode                  */
/*                                                                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* in_ps_position     |   | X |   | Position structure pointer             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 wm_gpsGetPosition ( wm_gpsPosition_t * in_ps_position );



/***************************************************************************/
/*  Function   : wm_gpsGetSpeed                                            */
/*-------------------------------------------------------------------------*/
/*  Objet      : Retrieve current speed                                    */
/*                                                                         */
/*  Return     : OK if speed retrieved                                     */
/*               ERROR if the module is not a Q25 one                      */
/*                  or if the GPS is not in internal mode                  */
/*                                                                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* in_ps_speed        |   | X |   | Speed structure pointer                */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 wm_gpsGetSpeed ( wm_gpsSpeed_t * in_ps_speed );



/***************************************************************************/
/*  Function   : wm_gpsGetSatview                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : Retrieve current Satellite View                           */
/*                                                                         */
/*  Return     : OK if view retrieved                                      */
/*               ERROR if the module is not a Q25 one                      */
/*                  or if the GPS is not in internal mode                  */
/*                                                                         */
/*--------------------+---+---+---+----------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* in_ps_satview      |   | X |   | Satellite view structure pointer       */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/

s8 wm_gpsGetSatview ( wm_gpsSatView_t * in_ps_satview );





/*{{SHUT_OUT_BODY_END<<opec_gps.c>>}}*/

#endif
