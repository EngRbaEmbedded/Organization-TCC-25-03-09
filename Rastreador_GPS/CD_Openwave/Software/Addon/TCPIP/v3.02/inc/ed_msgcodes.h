/********************************************************************************************/
/* $Filename: P:\Wavecom\Projects\eDWav-300+\ed_msgcodes.h $ $Revision: 1.2 $                                                                    */
/* $Date: jeudi 9 juin 2005 17:58:54 $ $Author: Olivier Jullien $                                                                          */
/*                                                                                          */
/*  ed_msgcodes.h   -  Copyright eDevice (c) 2003                                           */
/*                                                                                          */
/*                                                                                          */
/* DISCLAIMER OF WARRANTY                                                                   */
/* ======================                                                                   */
/* This Software is provided free of charge on an 'as is' basis. No warranty is given       */
/* by eDevice in relation to the Software of the uses to which it may be put by you,        */
/* the user, or its merchantability, fitness or suitability for any particular purpose      */
/* or conditions; and/or that the use of the Software and all documentation relating        */
/* thereto by the Licensee will not infringe any third party copyright or other             */
/* intellectual property rights. eDevice shall furthermore be under no obligation           */
/* to provide support of any nature for the Software and the Documentation.                 */
/*                                                                                          */
/* LIMIT OF LIABILITY                                                                       */
/* ==================                                                                       */
/* In no event shall eDevice be liable for any loss or damages whatsoever or howsoever      */
/* caused arising directly or indirectly in connection with this licence, the Software,     */
/* its use or otherwise except to the extent that such liability may not be lawfully        */
/* excluded. Notwithstanding the generality of the foregoing, eDevice expressly             */
/* excludes liability for indirect, special, incidental or consequential loss or damage     */
/* which may arise in respect of the Software or its use, or in respect of other equipment  */
/* or property, or for loss of profit, business, revenue, goodwill or anticipated savings.  */
/*                                                                                          */
/********************************************************************************************/
/****************************************************************************************/
/*                                                                                      */
/*                         e d _ m s g c o d e s . h                                    */
/*                                                                                      */
/*  eDLib common error and reply codes interface.                                       */
/*                                                                                      */
/*                                                            Created CB Apr/29/2003    */
/*                                                                                      */
/* Copyright  2003 eDevice, Inc.  PROPRIETARY & CONFIDENTIAL. ALL RIGHTS RESERVED.      */
/****************************************************************************************/

/* --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *           |        |                | 
 * ----------+--------+----------------+-------------------------------------
 *  Apr.29.03| CB     | 00.01          | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
 *  Jul.02.03| OJ     | 00.02          | Set different values for No Answer 
 *           |        |                | and Busy
 *           |        |                | Set new code ED_ERR_CLI_INVALID
 * ----------+--------+----------------+-------------------------------------
 *  Aug.28.03| OJ     | 00.03          | New code ED_ERR_PARAM_BAD_MAILIDX
 * ----------+--------+----------------+-------------------------------------
 *  May.09.05| OJ     | 00.04          | Updated for eDlib V3.02
 *           |        |                | Replace ED_ERR_NO_TCPIP with 
 *           |        |                |      ED_ERR_NO_HIGH_LEVEL_INTERNET
 *           |        |                | Added ED_ENTRY_LEVEL_TCPIP and
 *           |        |                |     ED_HIGH_LEVEL_INTERNET define
 * ----------+--------+----------------+-------------------------------------
*/

#ifndef __ED_MSGCODES_H__
#define __ED_MSGCODES_H__



/*************/
/* Constants */
/*************/


// #define ED_ERR_NO_TCPIP                   -1
#define ED_ERR_NO_HIGH_LEVEL_INTERNET     -1
#define ED_ERR_TCPIP_ALREADYUSED          -2
#define ED_ERR_PARAM_WRITE_E2P            -3
#define ED_ERR_PARAM_READ_E2P             -4
#define ED_ERR_PARAM_BAD_VALUE            -5
#define ED_ERR_PARAM_TOO_LONG             -6
#define ED_ERR_INVALID_ARG                -7
#define ED_ERR_MODEM_RUNNING              -8
#define ED_ERR_INVALID_RING_TYPE          -9
#define ED_ERR_PIN_NOT_ENTERED            -10
#define ED_ERR_PHY_NOT_ACTIVATED          -11
#define ED_ERR_STACK_BAD_CONFIG           -12
#define ED_ERR_STACK_BUSY                 -13
#define ED_ERR_NETWORK_KO                 -14
#define ED_ERR_SIM_REMOVED                -15
#define ED_ERR_ON_HOOK                    -16
#define ED_ERR_BUSY                       -17
#define ED_ERR_NO_CARRIER                 -18
#define ED_ERR_PPP_ERROR                  -19
#define ED_ERR_PPP_TIMEOUT                -20
#define ED_ERR_INVALID_EVENT              -21
#define ED_ERR_PHY_TIMEOUT                -22

#define ED_ERR_GPRS_ABORTED               -23
#define ED_ERR_WM_UNABLE_SUBS_EVENT       -24
#define ED_ERR_WM_FLOW_OPEN               -25
#define ED_ERR_WM_FLOW_CLOSE              -26
#define ED_ERR_WM_PARSER_FLOW             -27
#define ED_ERR_WM_GPRS_OPEN               -28
#define ED_ERR_WM_GPRS_AUTH               -29
#define ED_ERR_WM_GPRS_IPCP               -30
#define ED_ERR_STACK_INTERNAL             -31
#define ED_ERR_DISTANT_DNS                -32
#define ED_ERR_DISTANT_NO_RESP            -33
#define ED_ERR_DISTANT_OPEN               -34
#define ED_ERR_DISTANT_CLOSE              -35
#define ED_ERR_DISTANT_CCREC_ADDR         -36
#define ED_ERR_DISTANT_REC_ADDR           -37
#define ED_ERR_DISTANT_SENDER_ADDR        -38
#define ED_ERR_DISTANT_BODY               -39
#define ED_ERR_DISTANT_SEND               -40
#define ED_ERR_DISTANT_TCP_CLOSED         -41
#define ED_ERR_DISTANT_TCP_CLOSED_BY_PEER -42
#define ED_ERR_DISTANT_USERNAME           -43
#define ED_ERR_DISTANT_PASSWORD           -44
#define ED_ERR_DISTANT_DATA_RETR          -45
#define ED_ERR_DISTANT_EMAIL_RETR         -46
#define ED_ERR_DISTANT_EMAIL_HDR_RETR     -47
#define ED_ERR_DISTANT_DEL                -48
#define ED_ERR_DISTANT_CD                 -49
#define ED_ERR_INVALID_SIZE               -50
#define ED_ERR_INVALID_CALL               -51
#define ED_ERR_NOT_INIT                   -52
#define ED_ERR_LISTEN_STOP	              -53
#define ED_ERR_NO_LISTEN	                -54
#define ED_ERR_NO_GPRS                    -55
#define ED_ERR_NO_ANSWER                  -56
#define ED_ERR_CLI_INVALID                -57
#define ED_ERR_NO_REPLY                   -58

#define ED_ERR_PARAM_BAD_MAILIDX          -59

#define ED_ERR_GPRS_SESSION_LOST          -60

#define ED_ERR_SERVICE_ALREADY_RUNNING    -61

#define ED_ERR_INVALID_ID                 -62
#define ED_ERR_ID_INACTIVE                -63
#define ED_ERR_MEMALLOC_FAILED            -64
#define ED_ERR_SOCKET_CREATION_BUSY       -65


#define ED_INFO_CONNECT                   100
/*
#define ED_INFO_CONNECT_300               100
#define ED_INFO_CONNECT_1200              101
#define ED_INFO_CONNECT_1200_75           102
#define ED_INFO_CONNECT_2400              103
#define ED_INFO_CONNECT_4800              104
#define ED_INFO_CONNECT_9600              105
#define ED_INFO_CONNECT_14400             106
*/
#define ED_INFO_WAITING_FOR_DATA          107
#define ED_INFO_MAIL                      108
#define ED_INFO_NOMAIL                    109
#define ED_INFO_DATA_BEGIN                110
#define ED_INFO_LISTEN_SET                111
#define ED_INFO_ECHO_REQUEST              112

#define ED_OK_PPP                         1
#define ED_OK_GPRS_SESSION_SET            2
#define ED_OK_ON_HOOK                     3
#define ED_OK_MAIL_SENT                   4
#define ED_OK_TCP_CLOSED                  5
#define ED_OK_POP3                        6
#define ED_OK_FILE_TRANSFERED             7
#define ED_OK_UDP_CLOSED                  8
#define ED_OK_ECHO_REPLY                  9


// Value returned by ed_Init function if succeed
#define ED_ENTRY_LEVEL_TCP_IP             0
#define ED_HIGH_LEVEL_INTERNET            1

/**************/
/* Types      */
/**************/




/**************/
/* Prototypes */
/**************/


#endif // __ED_MSGCODES_H__

//*** END OF FILE *************************************************************