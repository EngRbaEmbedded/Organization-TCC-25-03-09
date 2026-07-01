/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2003
*/

/****************************************************************************/
/*  File    : wm_ad.h                                                       */
/*--------------------------------------------------------------------------*/
/*  Scope   : Application & Data storage interface API                      */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*
  $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_ad.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  26.11.03 | dpo    | 1.1            | * Add remote task mode definitions 
 * ----------+--------+----------------+-------------------------------------
 *  28.10.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __WM_AD_H__
#define __WM_AD_H__

// Definitions for remote task mode
#include "wm_remote.h"

// Return values
#define WM_AD_OK             0         
#define WM_AD_UNDEFINED      0xFFFFFFFF
#define WM_AD_BAD_ARGS       0xFFFFFFFE  /* Bad arguments (null pointer, etc...) */
#define WM_AD_BAD_FUNCTION   0xFFFFFFFD  /* Invalid function call */
#define WM_AD_FORBIDDEN      0xFFFFFFFC  /* Access denied or illegal operation attempt */
#define WM_AD_OVERFLOW       0xFFFFFFF9  /* Overflow (memory exhausted,...) */
#define WM_AD_REACHED_END    0xFFFFFFF6  /* No more elements to enumerate */
#define WM_AD_NOT_AVAILABLE  0xFFFFFFF5  /* Function not available (no initialisation done or operation not supported) */
#define WM_AD_CLEANING_REQD  0xFFFFFFF3  /* A cleaning operation is required to perform the requested command */

// Application & Data storage cell handle type
typedef struct
{
    u32 hidden[4];  // Fields of Cell handle have not to be modified by the application
} wm_adHandle_t;

// Application & Data storage cell search browse info type
typedef struct
{
    u32 hidden[4];  // Fields of Cell browse info have not to be modified by the application
} wm_adBrowse_t;

// Application & Data storage cell information type
typedef struct
{
    u32   identifier;   // identifier
    u32   size;         // entry size
    void  *data;        // pointer to stored data
    u32   remaining;    // remaining writable space unless finalised
    bool  finalised;    // TRUE if entry is finalised
} wm_adInfo_t;

// Application & Data storage global space informations type
typedef struct
{
    u32 freemem;        // Space free memory size
    u32 deletedmem;     // Deleted memory size
    u32 totalmem;       // Total memory
    u16 numobjects;     // Number of allocated objects
    u16 numdeleted;     // Number of deleted objects
    bool need_recovery; // TRUE if the space needs a recompaction process
} wm_adStats_t;

// Application & Data storage space state
typedef enum
{
    WM_AD_ERROR,    // Error, volume does not exist
    WM_AD_READY,    // Volume is usable
    WM_AD_NOTAVAIL, // Volume not available
    WM_AD_REPAIR    // Volume under compaction or needing compaction recovery
} wm_adSpaceState_e;

/****************************************************************************/
/*  Application & Data storage functions                                    */
/****************************************************************************/

s32 wm_adAllocate ( u32 CellId, u32 Size, wm_adHandle_t * Handle );
/* Allocate a new storage cell                                              */
/* PARAMETERS                                                               */
/*  CellID : cell identifier                                                */
/*  Size : cell size                                                        */
/*  Handle : returned handle on the requested cell                          */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adRetrieve ( u32 CellId, wm_adHandle_t * Handle );
/* Initialise a handle on an already allocated cell                         */
/* PARAMETERS                                                               */
/*  CellID : cell identifier                                                */
/*  Handle : returned handle on the requested cell                          */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adFindInit ( u32 MinCellId, u32 MaxCellId, wm_adBrowse_t * BrowseInfo );
/* Initialise a cell search                                                 */
/* PARAMETERS                                                               */
/*  MinCellId : min value of the wanted cell identifiers                    */
/*  MaxCellId : max value of the wanted cell identifiers                    */
/*  BrowseInfo : returned browse information, to use with wm_adFindNext()   */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adFindNext ( wm_adBrowse_t * BrowseInfo, wm_adHandle_t * Handle );
/* Get next cell handle from initialised search                             */
/* PARAMETERS                                                               */
/*  BrowseInfo : browse info returned by wm_adFindInit() function           */
/*  Handle : returned handle on the found cell                              */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value or WM_AD_REACHED_END at end of search               */


s32 wm_adWrite ( wm_adHandle_t * Handle, u32 Size, void * Data );
/* Write data in the requested cell                                         */
/* PARAMETERS                                                               */
/*  Handle : cell handle, provided by allocate or resume function           */
/*  Size : Data size to write                                               */
/*  Data : Data to write                                                    */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adFinalise ( wm_adHandle_t * Handle );
/* Finalize the requested cell (the cell is then only readable)             */
/* PARAMETERS                                                               */
/*  Handle : cell handle to finalize                                        */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adResume ( wm_adHandle_t * Handle );
/* Allow to resume write operations on the requested non finalised cell     */
/* PARAMETERS                                                               */
/*  Handle : cell handle to resume                                          */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adInfo ( wm_adHandle_t * Handle, wm_adInfo_t * Info );
/* Provide informations on requested cell handle                            */
/* PARAMETERS                                                               */
/*  Handle : cell handle to get information from                            */
/*  Info : informations returned by the function                            */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adDelete ( wm_adHandle_t * Handle );
/* Delete the requested cell. Allocated space will be available after next  */
/* recompaction process                                                     */
/* PARAMETERS                                                               */
/*  Handle : cell handle to delete                                          */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adStats ( wm_adStats_t * Info );
/* Provide informations on the Application & Data storage space             */
/* PARAMETERS                                                               */
/*  Info : informations structure returned by the function                  */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


wm_adSpaceState_e wm_adSpaceState ( void );
/* Return the Application & Data storage space state                        */
/* RETURNS                                                                  */
/* Application & Data storage space state                                   */


s32 wm_adFormat ( void );
/* Destroy the whole Application & Data storage space                       */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adRecompactInit ( void );
/* Start the recompaction process. Steps are done by wm_adRecompact function*/
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_adRecompact ( void );
/* Perform a new recompaction step                                          */
/* RETURNS                                                                  */
/* Completed percentage on success (has to be called until 100%)            */
/* negative error value                                                     */


s32 wm_adInstall ( wm_adHandle_t * Handle );
/* Install the provided cell content, if it is a 'dwl' file                 */
/* PARAMETERS                                                               */
/*  Handle : cell handle to install                                         */
/* RETURNS                                                                  */
/* Product reset on success                                                 */
/* negative error value                                                     */


#endif // __WM_AD_H__
