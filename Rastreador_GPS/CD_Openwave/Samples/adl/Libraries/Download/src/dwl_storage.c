/********************************************************************************************/
/*  dwl_storage.c   -  Copyright Wavecom S.A. (c) 2004                                      */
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
/*  File       : dwl_storage.c                                             */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Downloader Data Storage processing file                   */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Download\src\dwl_storage.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  12.05.05 | DPO    | 1.3            | *   Resolution for 28438: Automatic
 *           |        |                |  downloaded application install mod
 *           |        |                | e does not work (dup #28436)       
 * ----------+--------+----------------+-------------------------------------
 *  30.07.04 | DPO    | 1.2            | * Unsubscribe from Cell            
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.1            | * FTP & XModem enhancement         
 * ----------+--------+----------------+-------------------------------------
 *  04.05.04 | DPO    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

/* includes */
#include "adl_global.h"
#include "dwl_int.h"

// File global variables
static bool dwlint_bADSubscribed;

// Init Flash storage API
bool dwl_StorageInit ( u32 CellID )
{
    bool bReturn = FALSE;
    
    if ( !dwlint_bADSubscribed )
    {
        // Subscribe to A&D cell
        dwl_CellID = CellID;
        dwl_AppCellHandle = adl_adSubscribe ( dwl_CellID, ADL_AD_SIZE_UNDEF );
        TRACE (( dwl_TraceLevel, "Subscribe to A&&D cell %.8X : %d", dwl_CellID, dwl_AppCellHandle ));

        // Test result
        if ( dwl_AppCellHandle >= OK )
        {
            // All is OK
            bReturn = dwlint_bADSubscribed = TRUE;
        }
    }
    
    return bReturn;
}

// Close Flash storage API
void dwl_StorageClose ( bool bInstall )
{
    if ( dwlint_bADSubscribed )
    {
        /* Finalise cell */
        s32 sReturn = adl_adFinalise ( dwl_AppCellHandle );
        TRACE (( dwl_TraceLevel, "Finalise cell : %d", sReturn ));
        
        // Check for the install flag
        if ( bInstall )
        {
            // Install the cell content
            sReturn = adl_adInstall ( dwl_AppCellHandle );
            TRACE (( dwl_TraceLevel, "Install Cell Handle %d", sReturn ));
        }
        
        // Unsubscribe from cell
        sReturn = adl_adUnsubscribe ( dwl_AppCellHandle );
        TRACE (( dwl_TraceLevel, "Unsubscribe from cell : %d", sReturn ));
        
        // All is OK
        dwlint_bADSubscribed = FALSE;
    }
}

/* Write data got from download */
void dwl_Write ( u16 DataLength, u8 * pData )
{
    /* Switch on download type */
    switch ( dwl_Type )
    {
        case DWL_TYPE_RAM :
            /* Update Data buffer */
            if ( dwl_CurrPos < dwl_DnLength )
            {
                /* Update Download Buffer */
                wm_memcpy ( (  ascii * ) ( dwl_DnBuffer + dwl_CurrPos ), ( ascii * ) pData, DataLength );
            }
        break;
        
        case DWL_TYPE_APPLI :
        {   
            /* Download in cell */
            s32 sReturn = adl_adWrite ( dwl_AppCellHandle, DataLength, ( void * ) pData );
            TRACE (( dwl_TraceLevel, "Write cell %d", sReturn ));
        }
        break;
    }
    
    /* Update current pos */
    dwl_CurrPos += DataLength;
}

/* Read data for upload */
bool dwl_Read ( u16 * DataLength, u8 * pData )
{
    bool TheEnd = FALSE;
    
    switch ( dwl_Type )
    {
        case DWL_TYPE_RAM :
            // Check for End
            if ( ( dwl_UpLength - dwl_CurrPos ) < *DataLength )
            {
                // Update Length
                *DataLength = ( dwl_UpLength - dwl_CurrPos );
                TheEnd = TRUE;
            }
            
            // Copy buffer
            wm_memcpy ( ( ascii * ) pData,
                        ( ascii * ) ( dwl_UpBuffer + dwl_CurrPos ),
                        *DataLength );
        break;
        
        case DWL_TYPE_APPLI :
        {
            // Get info from current cell
            adl_adInfo_t Info;
            s32 sReturn = adl_adInfo ( dwl_AppCellHandle, &Info );
            TRACE (( dwl_TraceLevel, "Get cell info : %d", sReturn ));
            
            // Check for End
            if ( ( dwl_UpLength - dwl_CurrPos ) < *DataLength )
            {
                // Update Length
                *DataLength = ( dwl_UpLength - dwl_CurrPos );
                TheEnd = TRUE;
            }
            
            // Copy buffer
            wm_memcpy ( ( ascii * ) pData,
                        ( ascii * ) ( ( ( ascii * ) ( Info.data ) ) + dwl_CurrPos ),
                        *DataLength );
        }
        break;
    }
    
    return TheEnd;
}

