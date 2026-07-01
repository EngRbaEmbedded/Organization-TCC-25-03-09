/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_gprs.h                                                     */
/*--------------------------------------------------------------------------*/
/*  Scope   : GPRS management API                                           */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 24.06.02 | SLR        |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
  $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\APP-ITF\wm_gprs.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  30.04.03 | dpo    | 1.2            | * Add a new line at end of file    
 * ----------+--------+----------------+-------------------------------------
 *  02.10.02 | slr    | 1.1            | OpeanAT under GPRS                 
 * ----------+--------+----------------+-------------------------------------
 *  02.10.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __GPRS_API__
#define __GPRS_API__

/****************************************************************************/
/*  Body structures assosiated to GPRS API                                  */
/****************************************************************************/

/****************************************************************************/
/*        GPRS management                                                   */
/****************************************************************************/

s32 wm_gprsAuthentification(u8 Cid, ascii *Login, ascii *Password);
/* set the authentification parameters login/password to use with a         */
/* Cid during a PDP activation   					    */
/* The Authentification parameters are not saved and are erased after an    */
/* activation           						    */
/* PARAMETERS                                                               */
/* Cid : a numeric parameters (1-4) wich specifies a particular PDP context */
/* definition								    */
/* Login and Password :  authentification parameters in ASCII character     */
/* terminated by a 0x00 character used to authenticate the user during a PDP*/
/* activation. The maximum length of each authentification strings is       */
/* limited to 25 characters (including the terminal 0x00 character).        */
/* The string is cut if more than 25 characters are entered.                */
/* RETURN                                                                   */
/* 0 if successful							    */
/* WM_GPRS_CID_NOT_DEFINED If the cid is not defined			    */
/* WM_NO_GPRS_SERVICE if the GPRS is not supported			    */


s32 wm_gprsIPCPInformations(u8 Cid, u32* DNS1, u32* DNS2, u32* Gateway);
/* get the current IPCP informations to use with a particular cid after a   */
/* PDP activation. These parameters are not saved in persistent memory and  */
/* are only available during the life of the PDP context.		    */
/* PARAMETERS                                                               */
/* Cid : a numeric parameters (1-4) wich specifies a particular PDP context */
/* definition								    */
/* Return values in native u32 format which are IPV4 address given by the   */
/* network. If the network don't give them, the values are equal to 0.	    */
/* RETURN                                                                   */
/* 0 if successful							    */
/* WM_GPRS_CID_NOT_DEFINED If the cid is not defined			    */
/* WM_NO_GPRS_SERVICE if the GPRS is not supported			    */

 
s32 wm_gprsOpen(u8 Cid);
/* set OpenAT as the user of the GPRS bearer associated with the param Cid  */
/* this interface must be used before activating the GPRS session and       */
/* opening the FCM flows 					            */
/* RETURN                                                                   */
/* 0 if successful							    */
/* WM_GPRS_CID_NOT_DEFINED If the cid is not defined			    */
/* WM_NO_GPRS_SERVICE if the GPRS is not supported			    */


s32 wm_gprsClose(u8 Cid);
/* Unset OpenAT as the user of the GPRS bearer associated with the param Cid*/
/* this interface must be used after closing the GPRS session and           */
/* closing the FCM flows 					            */
/* RETURN                                                                   */
/* 0 if successful							    */
/* WM_GPRS_CID_NOT_DEFINED If the cid is not defined			    */
/* WM_NO_GPRS_SERVICE if the GPRS is not supported			    */
 
#define WM_GPRS_CID_NOT_DEFINED -1
#define WM_NO_GPRS_SERVICE      -2


#endif
