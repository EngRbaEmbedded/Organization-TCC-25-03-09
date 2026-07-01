/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_os.h                                                       */
/*--------------------------------------------------------------------------*/
/*  Scope   : OS API, methods for :                                         */
/*            - timer management                                            */
/*            - trace and error                                             */
/*            - flash data handler                                          */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 09.05.00 | J.Montes   |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_os.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  06.05.04 | DPO    | 1.19           | * New flash memory APIs (delete ran
 *           |        |                | ge ; get used size)                
 * ----------+--------+----------------+-------------------------------------
 *  10.02.04 | DPO    | 1.18           | * Maximum timers number increased t
 *           |        |                | o 32                               
 * ----------+--------+----------------+-------------------------------------
 *  27.10.03 | dpo    | 1.17           | * Comment updates                  
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | slr    | 1.16           | Re void wm_osSuspend( void) : Sus
 *           |        |                | pend all OpenAT tasks in the kernel
 *           |        |                |  : the tasks will not be choose by 
 *           |        |                | the scheduler                      
 * ----------+--------+----------------+-------------------------------------
 *  13.10.03 | dpo    | 1.14           | * Updates for message sending API  
 * ----------+--------+----------------+-------------------------------------
 *  15.09.03 | dpo    | 1.13           | * New wm_osGetTask API             
 * ----------+--------+----------------+-------------------------------------
 *  06.12.02 | dpo    | 1.12           | * Tick timers processing           
 * ----------+--------+----------------+-------------------------------------
 *  05.08.02 | dpo    | 1.11           | * Types update                     
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.10   Feb 21 2002 12:00:04   lho
 * api return s32
 * 
 *    Rev 1.9   Jan 14 2002 15:22:20   dpo
 * * New wm_osDeleteAllFlashData() API
 * 
 *    Rev 1.8   Aug 30 2001 11:24:04   lho
 * rename memory management functions and change declaration of wm_osGetLenFlashData
 * 
 *    Rev 1.7   Jun 22 2001 15:50:34   lho
 * add WM_OS_RELEASE_MEMORY, wm_osRelease_t
 * 
 *    Rev 1.6   Jan 31 2001 16:03:22   jmo
 * Add mas timer ID
 * 
 *    Rev 1.5   Jan 10 2001 17:26:00   lho
 * free number of arguments for trace and change remote task flag
 * 
 *    Rev 1.4   Dec 20 2000 19:52:36   lho
 * wm_osDebugFatalError can only trace a string 
 * 
 *    Rev 1.3   Dec 20 2000 11:49:52   lho
 * suppress wm_types.h include
 * 
 *    Rev 1.2   Dec 19 2000 16:07:22   jmo
 * Add $log tag for comments
*/
/****************************************************************************/

#ifndef __OS_API_HW__
#define __OS_API_HW__



#include "wm_bases.h"
#include <stdarg.h>

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
/*                                                                          */
/*    CUSTOMER to WAVECOM communication                                     */
/*                                                                          */
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/


/****************************************************************************/
/*                               TASK management                            */
/****************************************************************************/

/****************************************************************************/
/* Application tasks ID                                                     */
/****************************************************************************/
typedef enum
{
    WM_OS_TASK_1,   // Task 1
    WM_OS_TASK_2,   // Task 2
    WM_OS_TASK_3,   // Task 3

    WM_OS_TASK_MAX, // Task number
    
    WM_OS_TASK_WAVECOM = 0xFF   // For message coming from Wavecom Core Software
} wm_osTask_e;



u8 wm_osGetTask ( void );
/* Get current task ID                                                      */



s8 wm_osSendMsg ( wm_osTask_e Task, u8 MsgID, u16 MsgLength, u8 * MsgBody );
/* Sends a message to required task                                         */
/*  Parameters :                                                            */
/*   Task : destination task, where to send the message                     */
/*   MsgID : sent message ID                                                */
/*   MsgLength : sent message body data length                              */
/*   MsgBody : sent message body                                            */
/*  Return values :                                                         */
/*   OK on message send success                                             */
/*   ERROR on parameter error                                               */

void wm_osSuspend( void);
/* Suspend all OpenAT tasks in the kernel : the tasks will not be choose by the scheduler */


/****************************************************************************/
/*                               MEMORY management                          */
/****************************************************************************/

void *  wm_osGetHeapMemory     ( u16 MemorySize );
/* Allocate dynamic memory (bytes)                                          */
/* RETURNS:                                                                 */
/* - >0 returns a pointer on the allocated memory                           */
/* - =0  error                                                              */

s32      wm_osReleaseHeapMemory ( void * ptrData );
/* Releases the previously allocated heap memory                            */
/* RETURNS:                                                                 */
/* - >=0 the the memory is released                                         */
/* - <0  error                                                              */



/****************************************************************************/
/*                                TIMER management                          */
/****************************************************************************/

#define WM_S_TO_TICK(SecT) ((u32) ((SecT)*10))
#define WM_MN_TO_TICK(MnT) ((u32) ((MnT)*600))
#define   WM_OS_MAX_TIMER_ID  31

s32 wm_osStartTimer ( u8 TimerId, bool bCyclic, u32 TimerValue );
/* Start a timer, identified by TimerId.                                    */
/* The wm_osStartTimer function can be called with an already existing      */
/* TimerId, it rearms the existing timer associated to TimerId.             */
/* PARAMETERS :                                                             */
/* - TimerId : The range 0 .. 31 is admitted.                               */
/* - bCyclic :                                                              */
/*    TRUE if cyclic (automatically rearmed at expiry)                      */
/*    FALSE (only one expiry)                                               */
/* - TimerValue : is in 100ms steps                                         */
/* RETURNS:                                                                 */
/* - >=0 the timer is armed                                                 */
/* - <0  error                                                              */



s32 wm_osStartTickTimer ( u8 TimerId, bool bCyclic, u32 TimerValue );
/* Start a timer, identified by TimerId.                                    */
/* The wm_osStartTimer function can be called with an already existing      */
/* TimerId, it rearms the existing timer associated to TimerId.             */
/* PARAMETERS :                                                             */
/* - TimerId : The range 0 .. 31 is admitted.                               */
/* - bCyclic :                                                              */
/*    TRUE if cyclic (automatically rearmed at expiry)                      */
/*    FALSE (only one expiry)                                               */
/* - TimerValue : is in 18.5 ms ticks                                       */
/* RETURNS:                                                                 */
/* - >=0 the timer is armed                                                 */
/* - <0  error                                                              */



s32 wm_osStopTimer ( u8 TimerId );
/* Stop the timer identified by TimerId                                     */
/* PARAMETERS :                                                             */
/* - TimerId The range 0 .. OS_MAX_TIMER_ID is admitted for TimerId.        */
/* RETURNS:                                                                 */
/* - >=0 returns the remaining time in 100 ms steps                         */
/* - <0  error                                                              */



s32 wm_osStopTickTimer ( u8 TimerId );
/* Stop the timer identified by TimerId                                     */
/* PARAMETERS :                                                             */
/* - TimerId The range 0 .. OS_MAX_TIMER_ID is admitted for TimerId.        */
/* RETURNS:                                                                 */
/* - >=0 returns the remaining time in 18.5 ms ticks                        */
/* - <0  error                                                              */



/****************************************************************************/
/*                   TRACE AND ERROR DEBUG management                       */
/****************************************************************************/

s32 wm_osDebugTrace ( u8 Level, const ascii *Format, ... );
/* trace debug function.                                                    */
/* PARAMETERS :                                                             */
/* - Level is used to differentiate traces, 32 different levels are allowed */
/*   range from 1 to 32 	         										*/
/* - Format allows to specify a string and the formats for the data to trace*/
/* - The variable argument list contains the list of data to trace.         */
/*   The allowed type of argument are d, u, x and their number is 6 maximum.*/
/* RETURNS:                                                                 */
/* - >=0 the trace is sent                                                  */
/* - <0  error                                                              */


s32 wm_osDebugFatalError ( const ascii * ErrorFormat);
/* Error management function.                                               */
/* This fatal error function memorises the error code and performs a reboot.*/
/* PARAMETERS :                                                             */
/* - the parameter allows to specify a string to trace.                     */
/* RETURNS:                                                                 */
/* - <0  fatal error did not happed                                         */






/****************************************************************************/
/*                         FLASH DATA management                            */
/****************************************************************************/

/* In all the following functions, the Id parameter is a unique identifier  */
/* of the data.                                                             */

s32  wm_osWriteFlashData    (u16 Id, u16 DataLen, u8 * Data );
/* Write data in the flash memory, the Id is assigned to the stored data    */
/* PARAMETERS :                                                             */
/* - Id : Identifier assigned to the stored data                            */
/* - DataLen : Length of the data pointed by Data to store                  */
/* - *Data : Pointer to the data to store                                   */
/* RETURNS:                                                                 */
/* - >=0 data is stored                                                     */
/* - <0  error                                                              */


s32   wm_osReadFlashData     (u16 Id, u16 DataLen, u8 *Data );
/* Read data in the flash memory refered by Id                              */
/* PARAMETERS :                                                             */
/* - Id : Identifier assigned to the stored data                            */
/* - DataLen : Length of the data to read                                   */
/* - *Data : Pointer to the data to read                                    */
/* RETURNS:                                                                 */
/* - >=0 value of the length read and copied to *Data                       */
/* - <0  error                                                              */

s32   wm_osGetLenFlashData   (u16 Id );
/* Gives the length of the data stored in flash memory refered by Id        */
/* PARAMETERS :                                                             */
/* - Id : Identifier assigned to the stored data                            */
/* RETURNS:                                                                 */
/* - >=0 returns the length of the data                                    */
/* - <0  error                                                              */

s32  wm_osDeleteFlashData   (u16 Id );
/* Deletes the Data stored in flash memory refered by Id                    */
/* PARAMETERS :                                                             */
/* - Id : Identifier assigned to the stored data                            */
/* RETURNS:                                                                 */
/* - >=0 data is deleted                                                    */
/* - <0  error                                                              */

s32 wm_osDeleteAllFlashData (void);
/* Deletes all the Data stored in flash memory                              */
/* RETURNS:                                                                 */
/* - >=0 returns the number of objects deleted                              */
/* - <0  error                                                              */

s32 wm_osDeleteRangeFlashData ( u16 StartID, u16 EndID );
/* Deletes all the Data stored in flash memory between provided IDs         */
/* RETURNS:                                                                 */
/* - >=0 returns the number of objects deleted                              */
/* - <0  error                                                              */

s32 wm_osGetAllowedMemoryFlashData ( void );
/* Get the allowed flash memory                                             */
/* RETURNS:                                                                 */
/* - >=0 returns the total size of bytes of flash (used and free)           */
/* - <0  error                                                              */


s32 wm_osGetFreeMemoryFlashData ( void );
/* Get the free flash memory                                                */
/* RETURNS:                                                                 */
/* - >=0 returns the number of bytes of flash still available               */
/* - <0  error                                                              */

s32 wm_osGetUsedMemoryFlashData ( u16 StartID, u16 EndID );
/* Get the used flash memory size for provided ID range                     */
/* RETURNS:                                                                 */
/* - >=0 returns the number used flash space size                           */
/* - <0  error                                                              */

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
/*                                                                          */
/*    WAVECOM to CUSTOMER communication                                     */
/*                                                                          */
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/

/* ---------------------------- */
/*    OS API Message definition */
/* ---------------------------- */
enum
{
   WM_OS_TIMER = WM_OS_API_BASE,
   WM_OS_RELEASE_MEMORY             
};

/****************************************************************************/
/*  Body structures assosicated to AT features                              */
/*  see wm_apm.h too                                                        */
/****************************************************************************/
/* Body for WM_OS_TIMER message type : */
typedef struct
{
  u8        Ident;    /* Timer identifier */
} wm_osTimer_t;

/* Body for WM_OS_RELEASE_MEMORY message type :(not used) */
typedef struct
{
  void   *pMemoryBlock;    
} wm_osRelease_t;                 



#endif  /* __WM_OS_H__ */



























