/********************************************************************************************/
/*  drivers.h   -  Copyright Wavecom S.A. (c) 2002                                          */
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
/* File    :   drivers.h                                                    */
/*                                                                          */
/* Scope   :   Internal drivers definitions                                 */
/*                                                                          */
/*
    $LogWavecom: G:\projet\mmi\pvcsarch\archives\open-mmi\SAMPLES\adl\Libraries\Drivers\inc\drivers.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __DRIVERS_H__
#define __DRIVERS_H__


/* ------ */
/* macros */
/* ------ */

#define DRV_TABLE           drv_Table[ drv_Search ( THIS_DRV ) ]
#define Settings            ( DRV_TABLE.pSettings->THIS_DRV_STNGS )
#define DRV_WRITE(_X_)      drv_/**/_X_/**/_t * WriteBuffer = &( pWrite->_X_ )
#define DRV_STATE_EXT       DRV_TABLE.State
#define DRV_HANDLE          DRV_TABLE.BusHandle
#define DRV_HANDLE1         DRV_TABLE.GpioHandle


/* ----- */
/* types */
/* ----- */

// Drivers states
typedef enum
{
    DRV_ST_NOT_LOADED,
    DRV_ST_LOADED
} drv_State_t;

// Drivers table type
typedef struct
{
    drv_ID_t            ID;
    drv_State_t         State;
    drv_Settings_t *    pSettings;
    s8                  BusHandle;
    s8                  GpioHandle;
    void                ( * drvInit ) ( void );
    void                ( * drvClose ) ( void );
    void                ( * drvWrite ) ( drv_Write_t * );
    void                ( * drvRead ) ( drv_Read_t * );
} drv_Table_t;



/* ---------- */
/* prototypes */
/* ---------- */

u8  drv_Search  ( drv_ID_t ID );    // Search internal driver ID


#endif // __DRIVERS_H__

