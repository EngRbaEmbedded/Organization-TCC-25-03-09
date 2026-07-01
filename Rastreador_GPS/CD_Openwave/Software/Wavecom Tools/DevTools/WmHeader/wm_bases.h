/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_bases.h                                                    */
/*--------------------------------------------------------------------------*/
/*  Scope   : bases of the messages received                                */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 14.07.01 | LHO        |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
   $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_bases.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  21.10.03 | lbv    | 1.2            | WAP open-at                        
 * ----------+--------+----------------+-------------------------------------
 *  13.10.03 | dpo    | 1.1            | * Updates for message sending API  
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.0   Aug 30 2001 14:03:06   lho
 * Initial revision.
*/
/****************************************************************************/

#ifndef __WM_BASES_H__
#define __WM_BASES_H__                                                        

#define WM_OS_API_BASE       (u16) (0x0000)
#define WM_AT_API_BASE       (u16) (0x0020)
#define WM_FCM_API_BASE      (u16) (0x0040)
#define WM_IO_API_BASE       (u16) (0x0060)
#define WM_WAP_API_BASE      (u16) (0x0070)
#define WM_USER_MSG_BASE     (u16) (0x0080)

#endif  /* __WM_BASES_H__ */
