/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2002
*/

/****************************************************************************/
/*  File    : wm_scmem.h                                                    */
/*--------------------------------------------------------------------------*/
/*  Scope   : Scratch memory API                                            */
/*                                                                          */
/*  Historical :                                                            */
/*
 * $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\APP-ITF\wm_scmem.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  23.09.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
 */
/****************************************************************************/

#ifndef __WM_SCMEM_H__
#define __WM_SCMEM_H__

/****************************************************************************/
/*                         Scratch Memory management                        */
/****************************************************************************/

/* Return values for scratch memory functions */
#define WM_SCRATCH_MEM_NOTAVAIL -1
#define WM_SCRATCH_MEM_OVERFLOW -2

/* Opening modes */
#define WM_SCRATCH_MEM_READ_MODE    0
#define WM_SCRATCH_MEM_WRITE_MODE   1


s32  wm_scmOpen ( u8 Mode );
/* Opens the scratch memory for read or write operations                    */
/* RETURNS:                                                                 */
/* - OK on success                                                          */
/* - <0 on error                                                            */


s32  wm_scmClose ( void );
/* Closes the scratch memory                                                */
/* RETURNS:                                                                 */
/* - OK on success                                                          */
/* - <0 on error                                                            */


s32  wm_scmRead ( u32 Size, void * Data );
/* Reads data from current position in scratch memory                       */
/* RETURNS:                                                                 */
/* - read length on success                                                 */
/* - <0 on error                                                            */


s32  wm_scmWrite ( u32 Size, void * Data );
/* Writes data in scratch memory at current position                        */
/* RETURNS:                                                                 */
/* - written length on success                                              */
/* - <0 on error                                                            */


s32  wm_scmSeek ( s32 Pos );
/* Moves current position relatively to Pos value (positive or negative)    */
/* RETURNS:                                                                 */
/* - OK on success                                                          */
/* - <0 on error                                                            */


s32  wm_scmInstall ( void );
/* Installs the scratch memory content                                      */
/* RETURNS:                                                                 */
/* - reset on success                                                       */
/* - <0 on error                                                            */


#endif  /* __WM_SCMEM_H__ */
