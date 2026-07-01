/********************************************************************************************/
/*  downloader.c   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/*  File       : downloader.c                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Download API implementation                               */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Download\src\downloader.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  12.05.05 | DPO    | 1.6            | *   Resolution for 28438: Automatic
 *           |        |                |  downloaded application install mod
 *           |        |                | e does not work (dup #28436)       
 * ----------+--------+----------------+-------------------------------------
 *  30.07.04 | DPO    | 1.5            | * Cell finalized in dwl_storage API
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.4            | * FTP & XModem enhancement         
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.3            | * A&D service support              
 * ----------+--------+----------------+-------------------------------------
 *  04.09.03 | dpo    | 1.2            | * FTP support                      
 * ----------+--------+----------------+-------------------------------------
 *  11.02.03 | dpo    | 1.1            | * Remove warnings in remote mode   
 * ----------+--------+----------------+-------------------------------------
 *  17.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

/* includes */
#include "adl_global.h"
#include "dwl_int.h"

/* XMODEM Block check */
void dwl_BlockCheck ( u8 * Block )
{
    /* Check Data */
    u16 i;
    u8  CheckSum = 0;
    for ( i = DATA_OFFSET ; i < DATA_SIZE ( Block [ 0 ] ) + DATA_OFFSET ; i++ )
    {
        CheckSum = ( u8 ) ( CheckSum + Block[ i ] );
    }
    
    TRACE (( dwl_TraceLevel, "Checksum calculated : %.2X", CheckSum ));
    
    /* Check block */
    if ( ( ( Block[ 0 ] == SOH ) || ( Block[ 0 ] == SOH_1K ) )
      && ( Block[ 1 ] + Block[ 2 ] == 0xFF )
      && ( Block[ DATA_SIZE ( Block [ 0 ] ) + DATA_OFFSET ] == CheckSum ) )
    {
        /* Write downloaded data */
        dwl_Write ( DATA_SIZE ( Block [ 0 ] ), ( u8 * ) ( Block + DATA_OFFSET ) );
        
        /* Send ACK */
        {
            u8 Buffer = ACK;
            adl_fcmSendData ( dwl_FCMHandle, &Buffer, 1 );
        }
    }
    else
    {
        /* Send NACK */
        u8 Buffer = NACK;
        adl_fcmSendData ( dwl_FCMHandle, &Buffer, 1 );
    }
}

/* Download main function */
void dwl_DownProc ( u16 Length, u8 * Data )
{
    static u8 * CurrentBlock = NULL;
    static u16  CurrentPos = 0;
    static u8   CurrentType;
    
    if ( !Length && !Data )
    {
        /* Init proc, just wait and send nack */
        u8 Buffer = NACK;
        adl_fcmSendData ( dwl_FCMHandle, &Buffer, 1 );
    }
    else
    {
        /* Data block received */
        
        // Start time counter if needed
        if ( !dwl_TimeCounter )
        {
            dwl_StartTimer();
        }
        
        /* Check if there is a current block */
        if ( ( Data[ 0 ] == SOH )
          || ( Data[ 0 ] == SOH_1K )
          || CurrentBlock )
        {
            u16 Offset;
            
            TRACE (( dwl_TraceLevel, "DWL block" ));
            
            /* Transmission : new or existing block */
            if ( !CurrentBlock )
            {
                /* Set type XMODEM or 1K XMODEM */
                CurrentType = Data[ 0 ];
                
                /* New block */
                CurrentBlock = adl_memGet ( ( u16 ) ( BLOCK_SIZE ( CurrentType ) ) );
                
                TRACE (( dwl_TraceLevel, "First datas" ));
            }
            
            /* Set Offset */
            Offset = BLOCK_SIZE ( CurrentType ) - CurrentPos;
            
            /* Update current block */
            wm_memcpy ( ( ascii * ) ( CurrentBlock + CurrentPos ),
                        ( ascii * ) Data,
                        ( Length > Offset ) ? Offset : Length );
            
            TRACE (( dwl_TraceLevel, "New length %d", Length + CurrentPos ));
            
            /* Check Length */
            if ( Length + CurrentPos >= BLOCK_SIZE ( CurrentType ) )
            {
                /* Block complete */
                dwl_BlockCheck ( CurrentBlock );
                
                /* Release Block */
                adl_memRelease ( CurrentBlock );
                CurrentPos = 0;
                
                /* Proceed next block if needed */
                /*if ( Length > Offset )
                {
                    dwl_DownProc ( Length - Offset, Data + Offset );
                }*/
            }
            else
            {
                /* Just update current pos */
                CurrentPos += Length;
            }
        }
        else if ( Data[ 0 ] == EOT )
        {
            /* Send ACK */
            u8 Buffer = ACK;
            adl_fcmSendData ( dwl_FCMHandle, &Buffer, 1 );
            
            /* End of download operations */
            switch ( dwl_Type )
            {
                case DWL_TYPE_RAM :
                {
                    /* Filter \x1a at the end of the buffer */
                    while ( dwl_DnBuffer [ dwl_CurrPos - 1 ] == 0x1A )
                    {
                        dwl_CurrPos--;
                    }
                }
                break;
            }
            
            /* End of transmission */
            bEnd = TRUE;
        }
        else
        {
            /* Error */
            bEnd = TRUE;
            bError = TRUE;
            
            TRACE (( dwl_TraceLevel, "Error in received data" ));
        }
    }
}

/* Application download end timer proc */
void dwl_AppDwlEndTimer ( u8 Id )
{
    static bool bIsHangUpDone = FALSE;
    
    if ( !bIsHangUpDone && ( dwl_FlowId == ADL_FCM_FLOW_GSM_DATA ) )
    {
        /* Hang-up call */
        bIsHangUpDone = TRUE;
        adl_tmrSubscribe ( FALSE, 5, ADL_TMR_TYPE_100MS, dwl_AppDwlEndTimer );
        adl_callHangup();
    }
    else
    {
        /* Finalise & install the cell */
        dwl_StorageClose ( TRUE );
        
        /* Error if we are here */
        bError = TRUE;
        dwl_SwitchOff();
    }
}

/* Downloader Start Proc */
s8 dwl_Download ( u8 DwlType, u32 Length, u8 * pData, u8 FlowID, ascii * FileName, ascii * FilePath )
{
    s8  sReturn = ERROR;
    
    /* Authentification mode */
    dwl_AuthMode = DwlType & DWL_AUTH_TYPE_PASSWORD;
    
    /* Install mode for application download */
    dwl_InstallMode = DwlType & DWL_APPLI_INSTALL;
    
    /* Protocol used for application download */
    dwl_Protocol = DwlType & DWL_PROTOCOL_FTP;
    
    /* Mask for download type */
    DwlType &= DWL_TYPE_MASK;
    
    /* Check parameters */
    if ( DwlType > DWL_TYPE_APPLI )
    {
        /* Bad Download Type */
        TRACE (( dwl_TraceLevel, "Bad Download type requested : %d", DwlType ));
        return sReturn;
    }
    
    /* Check parameters */
    if ( ( DwlType == DWL_TYPE_RAM ) && ( !Length || !pData ) )
    {
        TRACE (( dwl_TraceLevel, "RAM dwl parameters error" ));
        return sReturn;
    }
    
    /* Check parameters */
    if ( ( dwl_Protocol == DWL_PROTOCOL_FTP )
      && ( !FileName || !FilePath ) )
    {
        TRACE (( dwl_TraceLevel, "FTP file parameters error" ));
        return sReturn;
    }
    
    /* Subscribe to A&D cell */
    if ( DwlType == DWL_TYPE_APPLI )
    {
        /* Check open result */
        if ( !dwl_StorageInit ( ( u32 ) pData ) )
        {
            TRACE (( dwl_TraceLevel, "Cell subscription error" ));
            return sReturn;
        }
    }
    
    /* Init Downloader */
    if ( !dwl_Init ( FlowID ) )
    {
        /* Unsubscribe from cell */
        if ( DwlType == DWL_TYPE_APPLI )
        {
            dwl_StorageClose ( FALSE );
        }
        return sReturn;
    }
    
    /* Switch on type */
    switch ( DwlType )
    {
        case DWL_TYPE_RAM :
            /* Set parameters */
            dwl_DnLength = Length;
            dwl_DnBuffer = pData;
        break;
        
        case DWL_TYPE_APPLI :
        {
            /* Set parameters */
            dwl_DnLength = ( u32 ) -1;
            dwl_DnBuffer = NULL;
        }
        break;
    }
    
    /* Check bearer */
    if ( dwl_Protocol == DWL_PROTOCOL_FTP )
    {
        /* Set File Parameters */
        wm_strcpy ( dwl_FileName, FileName );
        wm_strcpy ( dwl_FilePath, FilePath );
    }
        
    /* Start download */
    TRACE (( dwl_TraceLevel, "Start download in mode %d", DwlType ));
    dwl_Mode = DWL_MODE_DOWNLOAD;
    dwl_Type = DwlType;
    dwl_CurrPos = 0;
    
    sReturn = OK;
    
    return sReturn;
}
