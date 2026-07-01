/********************************************************************************************/
/*  downloader.h   -  Copyright Wavecom S.A. (c) 2002                                       */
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
/*  File       : downloader.h                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application header                               */
/*                                                                         */
/*  contents   : Download functions definition                             */
/*               Library interface header file                             */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Libraries\Download\itf\downloader.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  18.05.04 | DPO    | 1.5            | * FTP & XModem enhancement         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.4            | * New Flash API                    
 * ----------+--------+----------------+-------------------------------------
 *  18.11.03 | dpo    | 1.3            | * A&D service support              
 * ----------+--------+----------------+-------------------------------------
 *  04.09.03 | dpo    | 1.2            | * FTP support                      
 * ----------+--------+----------------+-------------------------------------
 *  24.12.02 | dpo    | 1.1            | * Use external variable for trace l
 *           |        |                | evel and object ID                 
 * ----------+--------+----------------+-------------------------------------
 *  17.12.02 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/***************************************************************************/

#ifndef __DWL_MAIN_H__
#define __DWL_MAIN_H__


/***************/
/* Trace Level */
/***************/

extern u8   dwl_TraceLevel;

/***********************/
/* (Down/Up)load state */
/***********************/

#define DWL_ERROR   1
#define DWL_OK      2

/**********************/
/* (Down/Up)load type */
/**********************/

#define DWL_TYPE_RAM    0
#define DWL_TYPE_APPLI  1
#define DWL_TYPE_MASK   0x01

/**************************/
/* (Down/Up)load protocol */
/**************************/

#define DWL_PROTOCOL_XMODEM 0x00
#define DWL_PROTOCOL_FTP    0x02

/*************/
/* DWL modes */
/*************/
#define DWL_MODE_DOWNLOAD   1
#define DWL_MODE_UPLOAD     2

/******************************/
/* Constants for install mode */
/******************************/

#define DWL_APPLI_KEEP_MEM  0x00
#define DWL_APPLI_INSTALL   0x10

/************************************/
/* Constants for authorization mode */
/************************************/

#define DWL_AUTH_TYPE_NORMAL    0x00
#define DWL_AUTH_TYPE_PASSWORD  0x08

/*************************************/
/* Constants for download error type */
/*************************************/

#define DWL_ERR_TYPE_XMODEM 0x00
#define DWL_ERR_TYPE_IP     0x01
#define DWL_ERR_TYPE_FTP    0x02



/*********/
/* Types */
/*********/

/* Download Callback */
typedef void ( * dwl_Callback_f ) ( u8 Event, s32 Length, u8 Flow, u8 Type, u8 Mode, u32 Time );



/*************/
/* Functions */
/*************/

/* Subscribe to Download Library */
s16 dwl_Subscribe ( dwl_Callback_f dwlCallback, bool UseIPLibrary );

/* Unsubscribe from Download Library */
void dwl_Unsubscribe ( void );

/* Downloader start procedure */
s8 dwl_Download ( u8 DwlType, u32 Length, u8 * pData, u8 FlowID, ascii * FileName, ascii * FilePath );

/* Uploader start procedure */
s8 dwl_Upload   ( u8 DwlType, u32 Length, u8 * pData, u8 FlowID, ascii * FileName, ascii * FilePath );

/* Return TRUE if something is downloaded in the requested cell */
bool dwl_IsAnAppliDownloaded ( u32 CellID );

/* Change download password, return TRUE on ERROR */
bool dwl_ChangePassword ( ascii * OldPassword, ascii * NewPassword );



#endif // __DWL_MAIN_H__

