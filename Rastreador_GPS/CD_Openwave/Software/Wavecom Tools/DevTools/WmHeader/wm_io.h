/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_io.h                                                       */
/*--------------------------------------------------------------------------*/
/*  Scope   : input output interface API                                    */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 03.08.01 | LHO        |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
 * $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_io.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  25.08.04 | DPO    | 1.19           | * New WM_IO_UPDATE_INFO message    
 * ----------+--------+----------------+-------------------------------------
 *  23.04.04 | DPO    | 1.18           | * New Q2400 product Gpio constants 
 * ----------+--------+----------------+-------------------------------------
 *  07.04.04 | DPO    | 1.17           | * Q2501 product GPIO 2 added       
 * ----------+--------+----------------+-------------------------------------
 *  17.02.04 | DPO    | 1.16           | * Change for internal compilation  
 * ----------+--------+----------------+-------------------------------------
 *  09.02.04 | DPO    | 1.15           | * New Q2501 product                
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.14           | * New WM_IO_SERIAL_AT_OFFLINE seria
 *           |        |                | l state for "+++" event            
 * ----------+--------+----------------+-------------------------------------
 *  23.10.03 | dpo    | 1.13           | * Update IO constants for P5186 pro
 *           |        |                | duct                               
 * ----------+--------+----------------+-------------------------------------
 *  21.10.03 | dpo    | 1.12           | * New port definition structure    
 * ----------+--------+----------------+-------------------------------------
 *  25.04.03 | dpo    | 1.11           | * Update IO labels for Q31 and P51 
 *           |        |                | products                           
 * ----------+--------+----------------+-------------------------------------
 *  27.01.03 | dpo    | 1.10           | * Internal flag added              
 * ----------+--------+----------------+-------------------------------------
 *  26.11.02 | dpo    | 1.9            | * Gpio labels update for all produc
 *           |        |                | ts                                 
 * ----------+--------+----------------+-------------------------------------
 *  19.11.02 | dpo    | 1.8            | * Gpio update for Quik product     
 * ----------+--------+----------------+-------------------------------------
 *  02.07.02 | slr    | 1.7            | * Add API_IO_V24_GET_SIGNAL        
 * ----------+--------+----------------+-------------------------------------
 * 
 *    Rev 1.6   Mar 13 2002 15:55:04   dpo
 * * Pad State and Direction enums to u32
 * 
 *    Rev 1.5   Feb 28 2002 10:10:34   dpo
 * * Pad Quik_Label and Pac_Label enums to u32
 * 
 *    Rev 1.4   Feb 21 2002 15:49:28   dpo
 * * Direction mode for GPO
 * 
 *    Rev 1.3   Feb 19 2002 15:50:08   dpo
 * * Extension of IO API : gpio management
 * 
 *    Rev 1.2   Aug 30 2001 17:23:08   lho
 * syntax error
 * 
 *    Rev 1.1   Aug 30 2001 14:13:54   lho
 * add WM_IO_SERIAL_ATO to come back to data mode from +++
 * 
 *    Rev 1.0   Aug 30 2001 13:30:34   lho
 * Initial revision.
*/
/****************************************************************************/

#ifndef __IO_API__
#define __IO_API__

#include "wm_bases.h"

/****************************************************************************/
/*  Body structures assosiated to inputs outputs                            */
/****************************************************************************/

// Serial ports
typedef enum
{
    WM_IO_UART1,    // Uart 1 port
    WM_IO_UART2,    // Uart 2 port
#ifndef __WAVECOM_DEC__
    WM_IO_USB,      // USB port
    
    WM_IO_UART_MAX = WM_IO_USB
#else
    WM_IO_UART_MAX
#endif  // __WAVECOM_DEC__
} wm_ioPort_e;

// Serial states
typedef enum
{
    WM_IO_SERIAL_AT_MODE,       /* module computes incoming at commands                 */
    WM_IO_SERIAL_DATA_MODE,     /* module transmit all incoming datas to open at        */
    WM_IO_SERIAL_ATO,           /* back to online mode after a +++ from external device */
    
    // Not usable with the wm_ioSerialSwitchState API
    WM_IO_SERIAL_AT_OFFLINE     /* the serial port is switched to offline mode by a "+++" sequence */
}wm_ioSerialSwitchState_e;

typedef struct
{
#ifndef __REMOTETASKS__
  wm_ioSerialSwitchState_e SerialMode; /* serial mode requested */
#else
 u8 SerialMode; /* serial mode requested */
#endif
  s8 RequestReturn;                    /* a value < 0 means refused */
/* RequestReturn may take the values :                                     */
/* WM_IO_SWITCH_SERIAL_OK                                                  */
/* WM_IO_SWITCH_SERIAL_MODE_UNKNOWN                                        */
/* WM_IO_SWITCH_SERIAL_FLOW_CLOSED                                         */
#ifndef __REMOTETASKS__
  wm_ioPort_e Port; /* switched serial port */
#else
  u8 Port;          /* switched serial port */
#endif
}wm_ioSerialSwitchStateRsp_t;

// Request return values
#define WM_IO_SWITCH_SERIAL_OK           0
#define WM_IO_SWITCH_SERIAL_MODE_UNKNOWN -2 
#define WM_IO_SWITCH_SERIAL_FLOW_CLOSED  -3



// Update type for gpio update
typedef enum
{
    WM_IO_UPDATE_TYPE_ALLOCATION,
    WM_IO_UPDATE_TYPE_RELEASE
} wm_ioUpdateType_e;

// Message Body for WM_IO_UPDATE_INFO
typedef struct
{
#ifndef __REMOTETASKS__
    wm_ioUpdateType_e   UpdateType;         // Update type (allocation or release)
#else
    u8                  UpdateType;         // Update type (allocation or release)
#endif
    u8                  Pad [ 3 ];
    u32                 UpdatedGpioMask;    // Updated Gpio Mask
} wm_ioUpdateInfo_t;



// Serial signal names
typedef enum
{
    WM_IO_SERIAL_CTS,
    WM_IO_SERIAL_DSR
}wm_ioSerialGetSignal_e;



/***************************/
/* GPIO related structures */
/***************************/

/* GPIO labels for Wismo Quik Q24X0 product */
typedef enum
{

    WM_IO_Q24X0_GPI     = 0x00000001,
    
    WM_IO_Q24X0_GPO_0   = 0x00000002,
    WM_IO_Q24X0_GPO_1   = 0x00000004,
    WM_IO_Q24X0_GPO_2   = 0x00000008,
    WM_IO_Q24X0_GPO_3   = 0x00000010,
    
    WM_IO_Q24X0_GPIO_0  = 0x00000020,
    WM_IO_Q24X0_GPIO_4  = 0x00000200,
    WM_IO_Q24X0_GPIO_5  = 0x00000400,
    
    WM_IO_Q24X0_PAD     = 0x7FFFFFFF
    
} wm_ioLabel_Q24X0_e;

/* GPIO labels for Wismo Quik Q24X3 and Q23X3 products */
typedef enum
{

    WM_IO_Q24X3_GPI     = 0x00000001,
    
    WM_IO_Q24X3_GPO_1   = 0x00000004,
    WM_IO_Q24X3_GPO_2   = 0x00000008,

    WM_IO_Q24X3_GPIO_0  = 0x00000010,
    WM_IO_Q24X3_GPIO_4  = 0x00000100,
    WM_IO_Q24X3_GPIO_5  = 0x00000200,
    
    WM_IO_Q24X3_PAD     = 0x7FFFFFFF
    
} wm_ioLabel_Q24X3_e;


/* GPIO labels for Wismo Quik Q24X6 product */
typedef enum
{

    WM_IO_Q24X6_GPI     = 0x00000001,
    
    WM_IO_Q24X6_GPO_0   = 0x00000002,
    WM_IO_Q24X6_GPO_1   = 0x00000004,
    WM_IO_Q24X6_GPO_2   = 0x00000008,
    WM_IO_Q24X6_GPO_3   = 0x00000010,
    
    WM_IO_Q24X6_GPIO_0  = 0x00000020,
    WM_IO_Q24X6_GPIO_4  = 0x00000200,
    WM_IO_Q24X6_GPIO_5  = 0x00000400,
    
    WM_IO_Q24X6_PAD     = 0x7FFFFFFF
    
} wm_ioLabel_Q24X6_e;


/* GPIO labels for Wismo Pac P32X3 and P31X3 products */
typedef enum
{

    WM_IO_P32X3_GPI     = 0x00000001,

    WM_IO_P32X3_GPIO_0  = 0x00000008,
    WM_IO_P32X3_GPIO_2  = 0x00000020,
    WM_IO_P32X3_GPIO_3  = 0x00000040,
    WM_IO_P32X3_GPIO_4  = 0x00000080,
    WM_IO_P32X3_GPIO_5  = 0x00000100,
    
    WM_IO_P32X3_PAD     = 0x7FFFFFFF

} wm_ioLabel_P32X3_e;


/* GPIO labels for Wismo Pac P32X6 product */
typedef enum
{

    WM_IO_P32X6_GPI     = 0x00000001,
    
    WM_IO_P32X6_GPO_0   = 0x00000002,

    WM_IO_P32X6_GPIO_0  = 0x00000008,
    WM_IO_P32X6_GPIO_2  = 0x00000020,
    WM_IO_P32X6_GPIO_3  = 0x00000040,
    WM_IO_P32X6_GPIO_4  = 0x00000080,
    WM_IO_P32X6_GPIO_5  = 0x00000100,
    WM_IO_P32X6_GPIO_8  = 0x00000800,
    
    WM_IO_P32X6_PAD     = 0x7FFFFFFF

} wm_ioLabel_P32X6_e;


/* GPIO labels for Wismo Quik Q31X6 product */
typedef enum
{

    WM_IO_Q31X6_GPI     = 0x00000001,
    
    WM_IO_Q31X6_GPO_1   = 0x00000004,
    WM_IO_Q31X6_GPO_2   = 0x00000008,

    WM_IO_Q31X6_GPIO_3  = 0x00000080,
    WM_IO_Q31X6_GPIO_4  = 0x00000100,
    WM_IO_Q31X6_GPIO_5  = 0x00000200,
    WM_IO_Q31X6_GPIO_6  = 0x00000400,
    WM_IO_Q31X6_GPIO_7  = 0x00000800,
    
    WM_IO_Q31X6_PAD     = 0x7FFFFFFF

} wm_ioLabel_Q31X6_e;


/* GPIO labels for Wismo Pac P5186 product */
typedef enum
{

    WM_IO_P51X6_GPO_0   = 0x00000001,
    WM_IO_P51X6_GPO_1   = 0x00000002,

    WM_IO_P51X6_GPIO_0  = 0x00000080,
    WM_IO_P51X6_GPIO_4  = 0x00000800,
    WM_IO_P51X6_GPIO_5  = 0x00001000,
    WM_IO_P51X6_GPIO_8  = 0x00008000,
    WM_IO_P51X6_GPIO_9  = 0x00010000,
    WM_IO_P51X6_GPIO_10 = 0x00020000,
    WM_IO_P51X6_GPIO_11 = 0x00040000,
    WM_IO_P51X6_GPIO_12 = 0x00080000,
    
    WM_IO_P51X6_PAD     = 0x7FFFFFFF

} wm_ioLabel_P51X6_e;


/* GPIO labels for Wismo Quik Q25X1 product */
typedef enum
{

    WM_IO_Q25X1_GPI     = 0x00000001,

    WM_IO_Q25X1_GPO_0   = 0x00000002,
    WM_IO_Q25X1_GPO_1   = 0x00000004,
    WM_IO_Q25X1_GPO_2   = 0x00000008,
    WM_IO_Q25X1_GPO_3   = 0x00000010,

    WM_IO_Q25X1_GPIO_0  = 0x00000020,
    WM_IO_Q25X1_GPIO_1  = 0x00000040,
    WM_IO_Q25X1_GPIO_2  = 0x00000080,
    WM_IO_Q25X1_GPIO_3  = 0x00000100,
    WM_IO_Q25X1_GPIO_4  = 0x00000200,
    WM_IO_Q25X1_GPIO_5  = 0x00000400,
    
    WM_IO_Q25X1_PAD     = 0x7FFFFFFF

} wm_ioLabel_Q25X1_e;


/* GPIO labels union */
typedef union
{
    wm_ioLabel_Q24X0_e    Q24X0_Label;  /* GPIO labels for Wismo Quik Q24X0 Product */
    wm_ioLabel_Q24X3_e    Q24X3_Label;  /* GPIO labels for Wismo Quik Q2XX3 Product */
    wm_ioLabel_Q24X6_e    Q24X6_Label;  /* GPIO labels for Wismo Quik Q24X6 Product */
    wm_ioLabel_P32X3_e    P32X3_Label;  /* GPIO labels for Wismo Pac  P3XX3 Product */
    wm_ioLabel_P32X6_e    P32X6_Label;  /* GPIO labels for Wismo Pac  P32X6 Product */
    wm_ioLabel_Q31X6_e    Q31X6_Label;  /* GPIO labels for Wismo Quik Q31X6 Product */
    wm_ioLabel_P51X6_e    P51X6_Label;  /* GPIO labels for Wismo Pac  P5186 Product */
    wm_ioLabel_Q25X1_e    Q25X1_Label;  /* GPIO labels for Wismo Quik Q25X1 Product */
} wm_ioLabel_u;

#ifndef __WAVECOM_DEC__
/* GPIO direction type */
typedef enum
{
    WM_IO_OUTPUT,                   /* GPIO set as an output    */
    WM_IO_INPUT,                    /* GPIO set as an input     */
    WM_IO_NORMAL,                   /* to use for GPO only      */
    
    WM_IO_DIRECTION_PAD = 0x7FFFFFFF
} wm_ioDirection_e;


/* GPIO state type */
typedef enum
{
    WM_IO_LOW,                      /* GPIO Low state   */
    WM_IO_HIGH,                     /* GPIO High state  */
    
    WM_IO_STATE_PAD = 0x7FFFFFFF
} wm_ioState_e;


/* GPIO configuration structure */
typedef struct
{
    wm_ioLabel_u            eLabel;             // GPIO label
    u32                     Pad;                // Not used
    wm_ioDirection_e        eDirection;         // GPIO direction
    wm_ioState_e            eState;             // GPIO state
} wm_ioConfig_t;


/* GPIO change direction structure */
typedef struct
{
    wm_ioLabel_u            eLabel;             // GPIO label
    wm_ioDirection_e        eDirection;         // GPIO direction
} wm_ioSetDirection_t;
#endif /* ! __WAVECOM_DEC__ */


/* Return values */
#define WM_IO_PROC_DONE                                 0

#define WM_IO_UNKNOWN_TYPE                              -1
#define WM_IO_INPUT_CANT_BE_SET                         -2
#define WM_IO_OUTPUT_CANT_BE_READ                       -3
#define WM_IO_NO_MORE_HANDLES_LEFT                      -4
#define WM_IO_EXCEED_MAX_NUMBER                         -5
#define WM_IO_UNALLOCATED_HANDLE                        -6
#define WM_IO_INCOHERENCE_BETWEEN_HANDLE_AND_MASK       -7
#define WM_IO_INCOHERENCE_BETWEEN_DIRECTION_AND_MASK    -8
#define WM_IO_IO_ALREADY_USED                           -9
#define WM_IO_INCOHERENCE_BETWEEN_HANDLE_AND_IO_NUMBER  -18



/****************************************************************************/
/*                               inputs outputs functions                   */
/****************************************************************************/

void wm_ioSerialSwitchState ( wm_ioPort_e Port, wm_ioSerialSwitchState_e SerialState );
/* sets the mode of the requested serial interface                          */
/* This API is only available when serial link flow is                      */
/* redirected to customer application                                       */
/* PARAMETERS                                                               */
/* Port select the port to switch                                           */
/* SerialState select the mode of the serial interface                      */
/* RETURNS                                                                  */
/* a WM_IO_SERIAL_SWITCH_STATE_RSP message comfirms the request             */


#ifndef __WAVECOM_DEC__
s32 wm_ioAllocate ( u32 NbGpioToAllocate, wm_ioConfig_t * GpioCustomerConfig );
/* Before any use of a GPIO, the application must reserve it by this API    */
/* PARAMETERS                                                               */
/* NbGpioToAllocate is the size of GpioCustomerConfig array                 */
/* GpioCustomerConfig is the array of Gpio(s) to allocate                   */
/* RETURNS                                                                  */
/* a positive or null Handle is returned on successful completion           */
/* negative error value                                                     */


s32 wm_ioRelease ( s32 Handle, u32 NbGpioToRelease, wm_ioLabel_u * GpioCustomerLabel );
/* Releases one or more Gpio(s) reserved by the application                 */
/* PARAMETERS                                                               */
/* Handle is the one returned by the allocation function                    */
/* NbGpioToRelease is the size of GpioCustomerLabel array                   */
/* GpioCustomerLabel is the array of Gpio(s) to release                     */
/* RETURNS                                                                  */
/* 0 : successful completion                                                */
/* negative error value                                                     */

s32 wm_ioSetDirection ( s32 Handle, u32 NbGpioToGhangeDir, wm_ioSetDirection_t * GpioDirection );
/* Changes one or more Gpio(s) direction                                    */
/* PARAMETERS                                                               */
/* Handle is the one returned by the allocation function                    */
/* NbGpioToGhangeDir is the size of GpioDirection array                     */
/* GpioDirection is the array of Gpio(s) to change direction                */
/* RETURNS                                                                  */
/* 0 : successful completion                                                */
/* negative error value                                                     */
#endif /* !__WAVECOM_DEC__ */

s32 wm_ioRead ( s32 Handle, u32 Gpio, u32 * GpioState );
/* Reads one or more Gpio(s) state                                          */
/* PARAMETERS                                                               */
/* Handle is the one returned by the allocation function                    */
/* Gpio is a mask designating Gpio(s) to read                               */
/* GpioState is the returned Gpio states mask                               */
/* RETURNS                                                                  */
/* 0 : successful completion                                                */
/* negative error value                                                     */

s32 wm_ioSingleRead ( s32 Handle, u32 Gpio );
/* Reads one Gpio state                                                     */
/* PARAMETERS                                                               */
/* Handle is the one returned by the allocation function                    */
/* Gpio is the Gpio number to read                                          */
/* RETURNS                                                                  */
/* positive or null Gpio state                                              */
/* negative error value                                                     */

s32 wm_ioWrite ( s32 Handle, u32 Gpio, u32 GpioState );
/* Writes one or more Gpio(s) state                                         */
/* PARAMETERS                                                               */
/* Handle is the one returned by the allocation function                    */
/* Gpio is a mask designating Gpio(s) to write                              */
/* GpioState is a mask used to indicate the states to write                 */
/* RETURNS                                                                  */
/* 0 : successful completion                                                */
/* negative error value                                                     */

s32 wm_ioSingleWrite ( s32 Handle, u32 Gpio, u32 State );
/* Writes one Gpio state                                                    */
/* PARAMETERS                                                               */
/* Handle is the one returned by the allocation function                    */
/* Gpio is to Gpio number to write                                          */
/* State is the state to write                                              */
/* RETURNS                                                                  */
/* 0 : successful completion                                                */
/* negative error value                                                     */


s32 wm_ioSerialGetSignal(wm_ioSerialGetSignal_e SerialSignal);
/* Get the current value of a signal */
/* PARAMETERS                                                               */
/* SerialSignal select the signal to get                                    */
/* RETURNS                                                                  */
/* 1 : The signal is on (active)                                            */
/* 0 : The signal is off                                                    */
/* negative: error value                         			    */                         

/***************************************************************************/
/*  IO API Message definition                                              */
/***************************************************************************/

/* ------------------------------- */
/* Incoming IO Message definitions */
/* ------------------------------- */
enum
{
    WM_IO_SERIAL_SWITCH_STATE_RSP = WM_IO_API_BASE,
    WM_IO_UPDATE_INFO
};

#endif  /* __IO_API__ */
