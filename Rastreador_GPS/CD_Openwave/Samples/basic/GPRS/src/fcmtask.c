/********************************************************************************************/
/*  fcmtask.c   -  Copyright Wavecom S.A. (c) 2003                                          */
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
/*  File       : fcmtask.c                                                 */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : Customer main procedures                                  */
/*                                                                         */
/*  Change     :                                                           */
/***************************************************************************/
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\Open-AT\GPRS\src\fcmtask.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  08.06.05 | DPO    | 1.1            | * New send ping interface          
 * ----------+--------+----------------+-------------------------------------
 *  22.10.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

#include "wm_types.h"
#include "wm_apm.h"

#include "ip_ping.h"
#include "appligprs.h"
#include "at_send.h"



/***************************************************************************/
/*  Function   : fcmTaskInit                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : fcmTask init function                                     */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          |   |   |   |  Application start mode reason         */
/*-------------------------------------------------------------------------*/
/***************************************************************************/
s32 fcmTaskInit ( wm_apmInitType_e  InitType )
{
    wm_osDebugTrace ( 1, "FCM task is starting" );
    
    return OK;
}





/***************************************************************************/
/*  Function   : fcmTaskParser                                             */
/*-------------------------------------------------------------------------*/
/*  Objet      : FCM task body                                             */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Message           |   |   |   |  Message sent by real time kernel      */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
s32 fcmTaskParser ( wm_apmMsg_t * pMessage )
{
    wm_osDebugTrace ( 1, "Embedded  : fcmTaskParser()" );
  
    switch ( pMessage->MsgTyp )
    {
        case WM_OS_TIMER :
            /*===============*/
            FcmTimer ( pMessage->Body.OSTimer.Ident );
        break;
        
        case WM_FCM_OPEN_FLOW :
            /* =============== */
            /* Traces */
            wm_osDebugTrace ( 1, "<- Receive FCM Open response (FlowId : %d, DataMaxToSend : %d)", pMessage->Body.FCMOpenFlow.FlowId, pMessage->Body.FCMOpenFlow.DataMaxToSend );
            
            // Send the Packet
            SendPacket();
        break;

        case WM_FCM_CLOSE_FLOW :
            /* =============== */
            /* Traces */
            wm_osDebugTrace ( 1, "<- Receive FCM Close response (FlowId : %d)", pMessage->Body.FCMCloseFlow );
            
            // Detach
            SendAutomate ( AT_CMD_CGATT_DE_REQ );
        break;

        case WM_FCM_RECEIVE_BLOCK :
            /* =============== */
            {
                u8 result;
                /* Traces */
                wm_osDebugTrace ( 1, "<- Receive FCM Data Blocks (FlowId : %d)", pMessage->Body.FCMReceiveBlock.FlowId );
                wm_osDebugTrace ( 1,"Packet size %d",pMessage->Body.FCMReceiveBlock.DataLength);
                
                /* Release credit */
                wm_fcmCreditToRelease ( pMessage->Body.FCMReceiveBlock.FlowId, 1 );

                // Check the Ping response
                result = ip_check_ping ( pMessage->Body.FCMReceiveBlock.Data );
        
                if ( result == 0 )
                {
                    wm_osDebugTrace ( 1, "Ping OK" );
                    SND_RSP ( "Ping Rsp OK\r\n" );
                }
                else if(result == 8)
                {
                    wm_osDebugTrace ( 1, "Ping KO" );
                    SND_RSP ( "Ping Rsp KO : bad chksum\r\n" );
                }
                else if(result == 7)
                {
                    wm_osDebugTrace ( 1, "Type is not Echo Reply or Bad Id/Seq" );
                    SND_RSP ( "Type is not Echo Reply or Bad Id/Seq\r\n" );
                }
           
                // Close FCM Flows and GPRS connection
                if ( result == 0 || result == 8 || result == 7 )
                {
                    Ping_Rec++;
                    if ( Ping_Send < 4 )
                    {
                        // Send the Packet
                        SendPacket();
                    }
                    else
                    {
                        // End of PING
                        ascii NewText[50];
                        wm_osStopTimer ( TIMER_PING );
                        wm_sprintf ( NewText, "\r\nResult : Ping Sent 4 , Resp Received %d\r\n", Ping_Rec );
                        SND_RSP ( NewText );

                        SendAutomate ( AT_CMD_CGACT_DE_REQ );
                    }
                }
            }
        break;
        
        case WM_USER_MSG_BASE | MSG_OPEN_GPRS :
            // Open GPRS message from task 1 :
            // Reserve Cid 1 for OpenAT before openning FCM flows
            if ( wm_gprsOpen ( 1 ) == 0 )
            {
                if ( wm_gprsAuthentification ( 1, Login, Password ) == 0 )
                {
                    /* Context activation */
                    SendAutomate ( AT_CMD_CGACT_REQ );
                }   
                else  
                {   
                    wm_osDebugTrace ( 1, "Embedded : wm_gprsAuthentification KO");
                } 
            } 
            else
            { 
                wm_osDebugTrace ( 1, "Embedded  : wm_gprsOpen KO");  
            }
        break;
        
        case WM_USER_MSG_BASE | MSG_OPEN_FLOW :
        {
            // Open Flow message from task 1
            s32 result;
            wm_osDebugTrace ( 1, "Embedded  : CGPADDR OK, Send Ping " );
            result = wm_fcmOpen ( WM_FCM_GPRS, 0 );
            switch ( result )
            {
                case 0 : //successful
                    wm_osDebugTrace ( 1, "Embedded  : Open Flows OK" );
                break;
   
                case WM_FCM_ERR_NO_LINK : //the flow GPRS or GSM is already open
                    wm_osDebugTrace ( 1, "Embedded  : the flow GPRS or GSM is already open" );
                break;
  
                case WM_NO_GPRS_SERVICE : //the GPRS is not supported
                    wm_osDebugTrace ( 1, "Embedded  : the GPRS is not supported" );
                break;
  
                case WM_FCM_ERR_UNKNOWN_FLOW : //the opening of data flow has failed
                    wm_osDebugTrace ( 1, "Embedded  : the opening of data flow has failed");    
                break;
            }
        }
        break;
        
        case WM_USER_MSG_BASE | MSG_CLOSE_FLOW :
        {
            s32 result;
            wm_osDebugTrace ( 1, "Embedded  : CGACT DEACTIVE OK : wait Close Flows" );
            result = wm_fcmClose ( WM_FCM_GPRS );
            switch ( result )
            {
                case 0 : //successful
                    wm_osDebugTrace ( 1, "Embedded  : Close Flows OK" );
                    //Unreserved Cid 1 for OpenAT
                    if ( wm_gprsClose ( 1 ) != 0 )
                    {
                        wm_osDebugTrace ( 1, "Embedded  : wm_gprsClose KO");
                    }
                break;
     
                case WM_FCM_ERR_NO_LINK : //the flow GPRS or GSM is already open
                    wm_osDebugTrace ( 1, "Embedded  : the flow GPRS or GSM is already open" );
                break;
                
                case WM_NO_GPRS_SERVICE : //the GPRS is not supported
                    wm_osDebugTrace ( 1, "Embedded  : the GPRS is not supported" );
                break;
    
                case WM_FCM_KO : //if the closing of data flow has failed
                    wm_osDebugTrace ( 1, "Embedded  : the closing of data flow has failed");
                break;
            }
        }
        break;

        default :
            /*======*/
            wm_strcpy(strBuffer, "Unknown Message Type :");
            wm_itoa  ((u32)pMessage->Body.ATResponse.Type, strReceived);
            wm_strcat(strBuffer, strReceived);
            wm_osDebugTrace ( 1, strBuffer );
        break;
    } /* switch (pMessage->MsgTyp) */
  
    return OK;
}



/***************************************************************************/
/*  Function   : OsTimer                                                   */
/*-------------------------------------------------------------------------*/
/*  Objet      : Analyses Timer                                            */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  TimerId           | x |   |   |  Timer ID                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void FcmTimer ( u8 TimerId )
{
    wm_osDebugTrace ( 1, "Embedded  : Receive Timer %d", TimerId );
                
    switch ( TimerId )
    {
        /* Ping time-out */
        case TIMER_PING :
            wm_osDebugTrace ( 1, "Ping wait too long" );
            SND_RSP ( "Ping wait too long\r\n" );
            if ( Ping_Send < 4 )
            {
                // Send the Packet
                SendPacket();
            }
            else
            {
                // End of PING
                ascii NewText[50];
                wm_sprintf ( NewText, "\r\nResult : Ping Sent 4 , Resp Received %d\r\n", Ping_Rec );
                SND_RSP ( NewText );
        
                SendAutomate ( AT_CMD_CGACT_DE_REQ );
            }            
        break;
    }
}




/***************************************************************************/
/*  Function   : ConvertInNativeIpAddresse                                 */
/*-------------------------------------------------------------------------*/
/*  Objet      : Convert an IP 4*u8 addresse into native u32               */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  PdpAddr           | x |   |   |  the 4*u8 addr to convert              */
/*--------------------+---+---+---+----------------------------------------*/
/*                    |   | x |   |  the native u32                        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
u32 ConvertInNativeIpAddresse ( ascii * pSource )
{
    ascii   pTmp[4];
    u8      i,j,k;
    u8      pDest[4];
    u32     native;
  
    /* Convert Ascii PDP addr to Integer PDP addr */
    i=0;
    j=0;
    k=0;
   
    /* Octet 1 a N of the IP address */
    while(pSource[i] != 0)
    {
      while(pSource[i] != 0x2E && pSource[i] != 0)
      {     
         pTmp[j] = pSource[i];
         j++;
         i++;
      }
      pTmp[j] = 0;
      pDest[k]=(u8)wm_atoi((void*)pTmp);
      k++;
      if(pSource[i] == 0x2E)
      {
          i++;
      }
      j=0;
    }

    /* Convert into u32 */
    native = 0;

    native =  pDest[0] << 24;
    native |= pDest[1] << 16;
    native |= pDest[2] << 8;
    native |= pDest[3];
    
    return native;
}




/***************************************************************************/
/*  Function   : SendPacket                                                */
/*-------------------------------------------------------------------------*/
/*  Objet      : Send a Packet                                             */
/*                                                                         */
/*  Return     :                                                           */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void SendPacket ( void )
{    
    wm_fcmSendBlock_t * fcmBlock;
    u16                 size;
    u8 *                PacketToSend;

    // Start 1s timer
    wm_osStartTimer ( TIMER_PING, 0, 100 );
    wm_osDebugTrace ( 1, "Send Ping" );
    
    PacketToSend = ip_send_ping ( HostAddr, LocalIPAddr, &size, 60 );
    wm_osDebugTrace ( 1, "Packet size %d", size );
    
    // Allocate the FCM send block
    fcmBlock = ( wm_fcmSendBlock_t * ) wm_osGetHeapMemory ( ( u16 ) ( size + sizeof ( wm_fcmSendBlock_t ) ) );
    
    // Fill the FCM send block
    wm_memcpy ( ( ascii * ) fcmBlock->Data, ( ascii * ) PacketToSend, size);
    fcmBlock->DataLength = size;
    
    // Send the FCM block
    switch ( wm_fcmSubmitData ( WM_FCM_GPRS, fcmBlock ) )
    {
        case WM_FCM_OK :
        case WM_FCM_EOK_NO_CREDIT :
            wm_osDebugTrace ( 1, "Ping Sent" );
            SND_RSP ( "\r\nPing Sent\r\n" );
            Ping_Send++;          
        break;
                    
        default :
            wm_osDebugTrace ( 1, "Problem to send ping" );
            SND_RSP ( "\r\nPing not sent\r\n" );
            
            // Block not sent : release it !
            wm_osReleaseHeapMemory ( fcmBlock );
        break;
    }
    
    /* Release memory */
    wm_osReleaseHeapMemory ( PacketToSend );
}



