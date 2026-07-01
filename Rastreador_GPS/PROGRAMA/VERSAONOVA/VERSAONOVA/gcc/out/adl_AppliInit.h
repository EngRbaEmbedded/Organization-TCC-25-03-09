/********************************************************************************************/
/*  adl_AppliInit.h   -  Copyright Wavecom S.A. (c) 2002                                    */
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
/* caused arising directly or indirectly in connection with this licence, the Software,	    */
/* its use or otherwise except to the extent that such liability may not be lawfully	    */
/* excluded. Notwithstanding the generality of the foregoing, Wavecom S.A. expressly	    */
/* excludes liability for indirect, special, incidental or consequential loss or damage	    */
/* which may arise in respect of the Software or its use, or in respect of other equipment  */
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.  */
/*                                                                                          */
/********************************************************************************************/

/***************************************************************************/
/*  File       : adl_AppliInit.h                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : ADL initialisation and setting up                         */
/*                                                                         */
/*
 * $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\adk\itf\adl_AppliInit.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.3            | * Add new initialisation types     
 * ----------+--------+----------------+-------------------------------------
 *  30.04.03 | dpo    | 1.2            | * Add new line at end of file      
 * ----------+--------+----------------+-------------------------------------
 *  08.08.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ADL_APPLIINIT_H__
#define __ADL_APPLIINIT_H__ 

// Initialisation type
typedef enum
{
    ADL_INIT_POWER_ON,              // Normal power on
    ADL_INIT_REBOOT_FROM_EXCEPTION, // Reboot after an embedded application exception
    ADL_INIT_DOWNLOAD_SUCCESS,      // Reboot after a successfull download process
    ADL_INIT_DOWNLOAD_ERROR         // Reboot after an error in download process
} adl_InitType_e;

void adl_main(adl_InitType_e adlInitType);

#endif
