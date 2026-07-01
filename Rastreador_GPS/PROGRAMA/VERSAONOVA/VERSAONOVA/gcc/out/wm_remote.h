/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2003
*/

/****************************************************************************/
/*  File    : wm_remote.h                                                   */
/*--------------------------------------------------------------------------*/
/*  Scope   : RTE definitions                                               */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*
  $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_remote.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  12.05.04 | DPO    | 1.3            | * Add flag for ADL definitions     
 * ----------+--------+----------------+-------------------------------------
 *  12.05.04 | DPO    | 1.2            | * Add definitions for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  28.11.03 | dpo    | 1.1            | * Add definitions for RTE          
 * ----------+--------+----------------+-------------------------------------
 *  26.11.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __WM_REMOTE_H__
#define __WM_REMOTE_H__

#ifdef __REMOTETASKS__

/****************************************************************************/
/*  Application & Data storage functions                                    */
/****************************************************************************/

#ifndef __ADL_DEFS__
#define wm_adAllocate       wm_adOatAllocate
#define wm_adRetrieve       wm_adOatRetrieve
#define wm_adFindInit       wm_adOatFindInit
#define wm_adFindNext       wm_adOatFindNext
#define wm_adWrite          wm_adOatWrite
#define wm_adFinalise       wm_adOatFinalise
#define wm_adResume         wm_adOatResume
#define wm_adInfo           wm_adOatInfo
#define wm_adDelete         wm_adOatDelete
#define wm_adStats          wm_adOatStats
#define wm_adSpaceState     wm_adOatSpaceState
#define wm_adFormat         wm_adOatFormat
#define wm_adRecompactInit  wm_adOatRecompactInit
#define wm_adRecompact      wm_adOatRecompact
#define wm_adInstall        wm_adOatInstall
#endif

#define wm_itoa	            wm_Oat_itoa
#define wm_stricmp          wm_Oat_stricmp
#define wm_strnicmp         wm_Oat_strnicmp
#define wm_isascii          wm_Oat_isascii

#ifndef __ADL_DEFS__
#define wm_fcmOpen          wm_fcmOatOpen
#define wm_fcmClose         wm_fcmOatClose
#define wm_fcmSubmitData    wm_fcmOatSubmitData
#define wm_fcmQuery         wm_fcmOatQuery
#endif

#endif // __REMOTETASKS__

#endif // __WM_REMOTE_H__
