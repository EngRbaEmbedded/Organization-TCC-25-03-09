/********************************************************************************************/
/*  multi_app.c   -  Copyright Wavecom S.A. (c) 2003                                        */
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
/*  File       : multi_app.c                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Multi-Application process                                 */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\MultiApp\src\multi_app.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  24.09.04 | DPO    | 1.1            | * New ma_SetupPinCode interface    
 * ----------+--------+----------------+-------------------------------------
 *  09.06.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.1            | * Check application start callback 
 *           |        |                | return                             
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

/* -------- */
/* Includes */
/* -------- */

#include "adl_global.h"
#include "multi_app.h"


/* --------- */
/* Variables */
/* --------- */

// List holding the loaded sample's name
static wm_lst_t ma_SampleList = NULL;

// (prototype for list table)
s16 ma_ListCompare ( void * elem1, void * elem2 );

// Sample list table
static wm_lstTable_t ma_SampleListTable =
{
    ma_ListCompare,
    ( void * ) NULL
};

// Next app Trc ID
static u16 ma_NextAppID = 2;

// PIN Code
static ascii * ma_PinCode = NULL;




/* --------- */
/* Functions */
/* --------- */

/***************************************************************************/
/*  Function   : ma_ListCompare                                            */
/*-------------------------------------------------------------------------*/
/*  Object     : Sample List compare function                              */
/*                                                                         */
/*  Return     : 0 on successful comparison                                */
/*               ERROR otherwise                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/* elem1              | x |   |   | First element to compare               */
/*--------------------+---+---+---+----------------------------------------*/
/* elem2              | x |   |   | Second element to compare              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s16 ma_ListCompare ( void * elem1, void * elem2 )
{
    ma_Element_t * Elem1 = ( ma_Element_t * ) elem1,
                 * Elem2 = ( ma_Element_t * ) elem2;
    s16            sReturn = ERROR;
    
    /* Application cmd search */
    if ( ( Elem1->AppCmd )
      && ( Elem2->AppCmd )
      && ( !wm_strnicmp ( Elem1->AppCmd, Elem2->AppCmd, wm_strlen ( Elem2->AppCmd ) ) ) )
    {
        // Match
        sReturn = OK;
    }
    
    return sReturn;
}



/***************************************************************************/
/*  Function   : ma_IsApplicationRunning                                   */
/*-------------------------------------------------------------------------*/
/*  Object     : Check if provided application is running                  */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Element           | X |   |   | Application to check                   */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static bool ma_IsApplicationRunning ( ma_Element_t * Element )
{
    return adl_flhExist ( Element->AppName, MA_START_OBJ_ID ) > 0 ? TRUE : FALSE;
}



/***************************************************************************/
/*  Function   : ma_StartApplication                                       */
/*-------------------------------------------------------------------------*/
/*  Object     : Start provided application                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Element           | X |   |   | Application to start                   */
/*--------------------+---+---+---+----------------------------------------*/
/*  Port              | X |   |   | Port for start command                 */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static bool ma_StartApplication ( ma_Element_t * Element, u8 Port )
{
    bool bReturn = TRUE;
    
    if ( Element->AppStart )
    {
        // Call application start callback
        bReturn = Element->AppStart ( Port );
    }
    
    if ( bReturn && !ma_IsApplicationRunning ( Element ) )
    {
        // Write object
        adl_flhWrite ( Element->AppName, MA_START_OBJ_ID, 1, "\x01" );
    }
    
    return bReturn;
}



/***************************************************************************/
/*  Function   : ma_StopApplication                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Stop provided application                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Element           | X |   |   | Application to stop                    */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void ma_StopApplication ( ma_Element_t * Element )
{
    if ( Element->AppStop )
    {
        // Call application stop callback
        Element->AppStop();
    }
    
    // Erase object
    adl_flhErase ( Element->AppName, MA_START_OBJ_ID );
}



/***************************************************************************/
/*  Function   : ma_CmdHandler                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Start command handler                                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  param             | X |   |   | Received command parameters            */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void ma_CmdHandler ( adl_atCmdPreParser_t * param )
{
    // Search cmd in list
    ma_Element_t Elem, *FoundElem;
    Elem.AppCmd = param->StrData;
    FoundElem = wm_lstGetItem ( ma_SampleList, wm_lstFindItem ( ma_SampleList, &Elem ) );
    
    TRACE (( 1, "Multi-App start command handler :" ));
    TRACE (( 1, FoundElem->AppCmd ));
    
    if ( FoundElem )
    {
        /* Switch on command type */
        switch ( param->Type )
        {
            case ADL_CMD_TYPE_PARA :
            {   
                /* Get parameter 0 */
                u8 iP0 = wm_atoi ( ADL_GET_PARAM ( param, 0 ) );
                
                /* Get Start info */
                if ( iP0 < 2 )
                {
                    bool IsRunning = ma_IsApplicationRunning ( FoundElem );
                    if ( !IsRunning && iP0 )
                    {
                        /* Run Application */
                        if ( !ma_StartApplication ( FoundElem, param->Port ) )
                        {
                            // Init failed
                            adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                            break;
                    }
                    }
                    else if ( IsRunning && !iP0 )
                    {
                        /* Stop Application */
                        ma_StopApplication ( FoundElem );
                    }
                    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_OK );
                }
                else
                {
                    /* Param error */
                    adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
                }
            }
            break;
            
            case ADL_CMD_TYPE_READ :
            {
                /* Read command */
                ascii StrRsp [ 50 ];
                wm_sprintf ( StrRsp, "\r\n%s: %d\r\n", FoundElem->AppCmd + 2, ma_IsApplicationRunning ( FoundElem ) );
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), StrRsp );
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_OK );
            }
            break;
            
            case ADL_CMD_TYPE_TEST :
            {
                /* Test command */
                ascii StrRsp [ 50 ];
                wm_sprintf ( StrRsp, "\r\n%s: (0-1)\r\n", FoundElem->AppCmd + 2 );
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), StrRsp );
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( param->Port, ADL_AT_RSP ), ADL_STR_OK );;
            }
            break;
        }
    }
    else
    {
        // Unknown
        TRACE (( 1, "Unknown start command :" ));
        TRACE (( 1, param->StrData ));
    }
}



/***************************************************************************/
/*  Function   : ma_CmdWHOHandler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : 'at+who' Command Handler                                  */
/*               'at+who' prints the name of the loaded samples.           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  paras             |   |   |   |  holding command parameter             */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
static void ma_CmdWHOHandler ( adl_atCmdPreParser_t * paras )
{
    s16 indice;
    u16 ListCount = wm_lstGetCount ( ma_SampleList );
    
    // Browse sample list
    for ( indice = 0 ; indice < ListCount ; indice++ )
    {
        ascii buffer [ 100 ];
        
        // Get Item
        ma_Element_t * sample_element = wm_lstGetItem ( ma_SampleList, indice );
        
        // Build string
        wm_sprintf ( buffer, "\r\n%s%s",
                     sample_element->AppName,
                     ma_IsApplicationRunning ( sample_element ) ? " - running" : "" );
        adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_INT ), buffer );
    }
    
    adl_atSendResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_INT ), "\r\n" );
    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( paras->Port, ADL_AT_RSP ), ADL_STR_OK );
}



/***************************************************************************/
/*  Function   : ma_LoadApplication                                        */
/*-------------------------------------------------------------------------*/
/*  Object     : Application Load                                          */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitProc          | X |   |   | Application init proc                  */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ma_LoadApplication ( adl_InitType_e InitType, ma_ApplicationHandler_f InitProc )
{
    ma_Element_t * who_element = adl_memGet ( sizeof ( ma_Element_t ) );

    // Build list if needed
    if ( !ma_SampleList )
    {
        ma_SampleList = wm_lstCreate ( WM_LIST_NONE, &ma_SampleListTable );
        
        // Subscribing to the 'at+who' command
        adl_atCmdSubscribe ( "at+who", ma_CmdWHOHandler, ADL_CMD_TYPE_ACT );
    }
    
    // Next ID
    who_element->AppTrcID = ma_NextAppID++;
    
    // Object Range
    who_element->ObjRange = 0;
    
    // Load sample
    InitProc ( InitType, ma_PinCode, who_element );
    
    // Add 1 to Object Range : object 0 is always Start/Stop object
    who_element->ObjRange++;
    
    // Add sample to list
    wm_lstAddItem ( ma_SampleList, ( void * ) ( who_element ) );
    
    // Subscribe to start/stop command
    adl_atCmdSubscribe ( who_element->AppCmd, ma_CmdHandler, ADL_CMD_TYPE_PARA | 0x0011 | ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ );
    
    // Subscribe to flash handle
    adl_flhSubscribe ( who_element->AppName, who_element->ObjRange );
    
    // Check for application start object
    if ( ma_IsApplicationRunning ( who_element ) )
    {
        /* Run application */
         ma_StartApplication ( who_element, 0 );
    }
}



/***************************************************************************/
/*  Function   : ma_SetupPinCode                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Setup the PIN code to send to all applications            */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code string                        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void ma_SetupPinCode ( ascii * PinCode )
{
    // Check provided PIN code
    if ( PinCode )
    {
        // Release the old one if any
        if ( ma_PinCode )
        {
            adl_memRelease ( ma_PinCode );
        }
        
        // Get memory for the new one
        ma_PinCode = adl_memGet ( wm_strlen ( PinCode ) + 1 );
        
        // Copy provided PIN code
        wm_strcpy ( ma_PinCode, PinCode );
    }
}
