/********************************************************************************************/
/*  uploader.c   -  Copyright Wavecom S.A. (c) 2002                                         */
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
/*  File       : uploader.c                                                */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Upload API implementation                                 */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Download\src\uploader.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  12.05.05 | DPO    | 1.6            | *   Resolution for 28438: Automatic
 *           |        |                |  downloaded application install mod
 *           |        |                | e does not work (dup #28436)       
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.5            | * FTP & XModem enhancement         
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.4            | * A&D service support              
 * ----------+--------+----------------+-------------------------------------
 *  30.10.03 | dpo    | 1.3            | * Constant renamed                 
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

/* XMODEM Block build & send */
void dwl_BlockBuild ( u32 Pos )
{
    u8  *Block;
    u16 i;
    s8  fcmReturn;
    
    TRACE (( dwl_TraceLevel, "Build Block at pos %d/%d", Pos, dwl_UpLength ));
    
    if ( Pos < dwl_UpLength )
    {
        u16  DataLen = DATA_SIZE ( SOH_1K );
        bool TheEnd;
        
        /* Build block */
        Block = adl_memGet ( ( u16 ) ( BLOCK_SIZE ( SOH_1K ) + ( bIsCRCMode ? 1 : 0 ) ) );
        Block[ 0 ] = SOH_1K;
        Block[ 1 ] = dwl_BlockID;
        Block[ 2 ] = ~dwl_BlockID;
        
        /* Read data for Download */
        TheEnd = dwl_Read ( &DataLen, ( u8 * ) ( Block + DATA_OFFSET ) );
        
        /* Pad datas if block is incomplete */
        if ( TheEnd )
        {
            wm_memset ( ( ascii * ) ( Block + DATA_OFFSET + dwl_UpLength - Pos ),
                        XEOF,
                        DATA_SIZE ( SOH_1K ) - ( dwl_UpLength - Pos ) );
        }

        /* Get Checksum */
        if ( !bIsCRCMode )
        {
            /* Simple CheckSum */
            u8  CheckSum = 0;
            for ( i = 0 ; i < DATA_SIZE ( SOH_1K ) ; i++ )
            {
                CheckSum = ( u8 ) ( CheckSum + Block[ DATA_OFFSET + i ] );
            }
            TRACE (( dwl_TraceLevel, "Simple checksum : %.2X", CheckSum ));
            Block[ DATA_OFFSET + DATA_SIZE ( SOH_1K ) ] = CheckSum;
        }
        else
        {
            /* CRC */
            u16 CheckCRC = dwl_GetCRC ( Block + DATA_OFFSET, DATA_SIZE ( SOH_1K ) );
            Block [ DATA_OFFSET + DATA_SIZE ( SOH_1K ) ]     = CheckCRC >> 8;
            Block [ DATA_OFFSET + DATA_SIZE ( SOH_1K ) + 1 ] = CheckCRC & 0x00FF;
            TRACE (( dwl_TraceLevel, "CRC : %.4X", CheckCRC ));
        }
        
        /* Send Block */
        fcmReturn = adl_fcmSendData ( dwl_FCMHandle, Block, ( u16 ) ( BLOCK_SIZE ( SOH_1K ) + ( bIsCRCMode ? 1 : 0 ) ) );
        if ( fcmReturn == ADL_FCM_RET_OK_WAIT_RESUME )
        {
            /* We must wait for resume message for next sending */
            bWaitForResume = TRUE;
        }
        
        adl_memRelease ( Block );
    }
    else
    {
        /* End of Upload */
        u8 Blk = EOT;
        adl_fcmSendData ( dwl_FCMHandle, &Blk, 1 );
    }
}

/* Uploader Main Proc */
void dwl_UpProc ( u16 Length, u8 * Data )
{
    if ( !Length && !Data )
    {
        /* Init proc, just wait and send "." */
        adl_fcmSendData ( dwl_FCMHandle, ".", 1 );
    }
    else
    {
        // Start time counter if needed
        if ( !dwl_TimeCounter )
        {
            dwl_StartTimer();
        }
        
        /* Test for CRC from receiver */
        if ( ( Length == 1 )
          && ( Data[ 0 ] == CRC ) )
        {
            /* Requested CRC mode from receiver */
            TRACE (( dwl_TraceLevel, "CRC Mode" ));
            bIsCRCMode = TRUE;
        }
        /* Test for NACK from receiver */
        else if ( ( Length == 1 )
          && ( Data[ 0 ] == NACK ) )
        {
            /* Send again last block */
            TRACE (( dwl_TraceLevel, "NACK !!!" ));
            bReceivedAckOrNack = TRUE;
        }
        /* Test for ACK from receiver */
        else if ( ( Length == 1 )
               && ( Data[ 0 ] == ACK ) )
        {
            TRACE (( dwl_TraceLevel, "ACK !!!" ));
            
            if ( dwl_CurrPos < dwl_UpLength )
            {
                /* Send Next Block */
                dwl_CurrPos += DATA_SIZE ( SOH_1K );
                dwl_BlockID++;
            }
            else
            {
                /* ACK to End Of Transmission */
                TRACE (( dwl_TraceLevel, "EOT" ));
                dwl_SwitchOff();
                bWaitForResume = TRUE;
            }
            bReceivedAckOrNack = TRUE;
        }
        else
        {
            /* Unknown receiver response */
            bEnd = bError = bWaitForResume = TRUE;
        }
        
        if ( !bWaitForResume )
        {
            /* Build and send block */
            dwl_BlockBuild ( dwl_CurrPos );
            bReceivedAckOrNack = FALSE;
        }
    }
}

/* Uploader Start Proc */
s8 dwl_Upload   ( u8 DwlType, u32 Length, u8 * pData, u8 FlowID, ascii * FileName, ascii * FilePath )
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
    
    /* Check parameter */
    if ( DwlType > DWL_TYPE_APPLI )
    {
        /* Bad Download Type */
        TRACE (( dwl_TraceLevel, "Bad Upload type requested : %d", DwlType ));
        return sReturn;
    }
    
    /* Check parameters */
    if ( ( DwlType == DWL_TYPE_RAM ) && ( !Length || !pData ) )
    {
        TRACE (( dwl_TraceLevel, "RAM upload parameters error" ));
        return sReturn;
    }
    
    /* Check parameters */
    if ( ( dwl_Protocol == DWL_PROTOCOL_FTP )
      && ( !FileName || !FilePath ) )
    {
        TRACE (( dwl_TraceLevel, "FTP file parameters error" ));
        return sReturn;
    }
    
    /* Open scratch memory */
    if ( DwlType == DWL_TYPE_APPLI )
    {
        /* Check for downloaded application */
        if ( !dwl_IsAnAppliDownloaded( ( u32 ) pData ) )
        {
            return sReturn;
        }
        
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
    
    /* Open scratch memory if needed */
    switch ( DwlType )
    {
        case DWL_TYPE_APPLI :
        {
            // Get application size
            adl_adInfo_t Info;
            adl_adInfo ( dwl_AppCellHandle, &Info );
            
            dwl_UpBuffer = NULL;
            dwl_UpLength = Info.size;
        }
        break;
        
        case DWL_TYPE_RAM :
            dwl_UpBuffer = pData;
            dwl_UpLength = Length;
        break;
    }
    
    /* Check bearer */
    if ( dwl_Protocol == DWL_PROTOCOL_FTP )
    {
        /* Set File Parameters */
        wm_strcpy ( dwl_FileName, FileName );
        wm_strcpy ( dwl_FilePath, FilePath );
    }
    
    /* Start upload */
    TRACE (( dwl_TraceLevel, "Start upload in mode %d", DwlType ));
    dwl_Mode = DWL_MODE_UPLOAD;
    dwl_Type = DwlType;
    dwl_CurrPos = 0;
    dwl_BlockID = 1;
    
    sReturn = OK;
    
    return sReturn;
}
