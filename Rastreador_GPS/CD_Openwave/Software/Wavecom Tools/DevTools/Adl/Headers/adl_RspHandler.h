/********************************************************************************************/
/*  adl_ResHandler.h   -  Copyright Wavecom S.A. (c) 2002                                   */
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
/*  File       : adl_ResHandler.h                                          */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL functions dealing with responses                      */
/*                                                                         */
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\adl\itf\adl_RspHandler.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.4            | * New macro to include destination 
 *           |        |                | port in "send response" functions  
 * ----------+--------+----------------+-------------------------------------
 *  25.08.03 | dpo    | 1.3            | * New Send Standard Responses APIs 
 * ----------+--------+----------------+-------------------------------------
 *  30.04.03 | dpo    | 1.2            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_RESPONSE_H__
#define __ADL_RESPONSE_H__

/* Response Types */
#define     ADL_AT_RSP	0x01
#define     ADL_AT_UNS	0x02
#define     ADL_AT_INT	0x04

typedef bool (*adl_atRspHandler_t)(adl_atResponse_t *);

// Macro to specify Response destination port and type
#define ADL_AT_PORT_TYPE(_port_,_type_) ( u16 ) ( _port_ << 8 | _type_ )

// Send an unsollicited / intermediate / response to the external application
void adl_atSendResponse ( u16 Type, ascii * Text );

// Send a standard defined response to the external application
void adl_atSendStdResponse ( u16 Type, adl_strID_e RspID );

// Send a standard defined response (with argument) to the external application
void adl_atSendStdResponseExt ( u16 Type, adl_strID_e RspID, u32 arg );

#endif
