/********************************************************************************************/
/*  sms_automaton.c   -  Copyright Wavecom S.A. (c) 2002                                    */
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
/*  File       : sms_automaton.c                                           */
/*-------------------------------------------------------------------------*/
/*  Object     : Customer application                                      */
/*                                                                         */
/*  contents   : ADL SMS Automaton Sample                                  */
/*                                                                         */
/*
    $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\SAMPLES\adl\Sms_Automaton\src\sms_automaton.c-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  03.03.04 | DPO    | 1.4            | * Multi-App process update         
 * ----------+--------+----------------+-------------------------------------
 *  08.12.03 | dpo    | 1.3            | * New Multi-App process            
 * ----------+--------+----------------+-------------------------------------
 *  13.11.03 | dpo    | 1.2            | * Multi-uart update                
 * ----------+--------+----------------+-------------------------------------
 *  16.12.02 | fdn    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/

/****************************************************************************/

/* includes */
#include "adl_global.h"
#include "multi_app.h"
#include "sms_automaton.h"

/* variables */
static s8 sms_automaton_Handle_txt;
static u8 AUTO_TRACE_LEVEL;

/* Constants */

// Application Name
static const ascii * smsauto_NameBuffer = "Wavecom SMS Automaton";

// Commands
static const ascii * SMS_AUTO_CMD_START = "at+AUTOSTART";



/***************************************************************************/
/*  Function   : smsauto_run                                               */
/*-------------------------------------------------------------------------*/
/*  Object     : Start Application Function                                */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool smsauto_run ( u8 Port )
{
    TRACE (( AUTO_TRACE_LEVEL, "Start SMS_Automaton application" ));
    
    // Subscribe to the SMS Service
    sms_automaton_Handle_txt = adl_smsSubscribe(SMS_AUTO_Handler, SMS_AUTO_ctrl_Handler, ADL_SMS_MODE_TEXT);
    
    return TRUE;
}



/***************************************************************************/
/*  Function   : smsauto_stop                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Stop Application Function                                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void smsauto_stop ( void )
{
    TRACE (( AUTO_TRACE_LEVEL, "Stop SMS_Automaton application" ));
    
    // Unsubscribe to the SMS Service
    adl_smsUnsubscribe ( sms_automaton_Handle_txt );
}



/***************************************************************************/
/*  Function   : smsauto_init                                              */
/*-------------------------------------------------------------------------*/
/*  Object     : Application entry point                                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  InitType          | X |   |   | Application Init state                 */
/*--------------------+---+---+---+----------------------------------------*/
/*  PinCode           | X |   |   | PIN code to use on SIM service subs.   */
/*--------------------+---+---+---+----------------------------------------*/
/*  ApplicationData   | X | X |   | Application data struct to fill        */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void smsauto_init ( adl_InitType_e InitType, ascii * PinCode, ma_Element_t * ApplicationData )
{
    /* Set trace level */
    AUTO_TRACE_LEVEL = ApplicationData->AppTrcID;
    
    TRACE (( AUTO_TRACE_LEVEL, "SMS Automaton sample init" ));
    TRACE (( AUTO_TRACE_LEVEL, __DATE__ ));
    TRACE (( AUTO_TRACE_LEVEL, __TIME__ ));
    
    // Fill application data structure
    ApplicationData->AppName = smsauto_NameBuffer;
    ApplicationData->AppCmd = SMS_AUTO_CMD_START;
    ApplicationData->AppStart = smsauto_run;
    ApplicationData->AppStop =  smsauto_stop;
}


/***************************************************************************/
/*  Function   : SMS_AUTO_ctrl_Handler                                     */
/*-------------------------------------------------------------------------*/
/*  Objet      : SMS Automaton SMS Service Event Handler                   */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  Event             |   |   |   |  Event from SMS Service                */
/*--------------------+---+---+---+----------------------------------------*/
/*  Nb                |   |   |   |  SMS location                          */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
void SMS_AUTO_ctrl_Handler(u8 Event, u16 Nb)
{
    // Does nothing
}


/***************************************************************************/
/*  Function   : SIM_AUTO_handler                                          */
/*-------------------------------------------------------------------------*/
/*  Objet      : SMS Automaton SMS Service Data Handler                    */
/*                                                                         */
/*  Return     : sms_tobe_fwd to or not to forward the SMS                 */
/*                                                                         */
/*-------------------------------------------------------------------------*/
/*  Variable Name     |IN |OUT|GLB|  Utilisation                           */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsTel            |   |   |   |  SMS Data                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsTimeOrLength   |   |   |   |  SMS Data                              */
/*--------------------+---+---+---+----------------------------------------*/
/*  SmsText           |   |   |   |  SMS Data                              */
/*--------------------+---+---+---+----------------------------------------*/
/***************************************************************************/
bool SMS_AUTO_Handler(ascii *SmsTel, ascii *SmsTimeOrLength, ascii *SmsText)
{
    ascii *tag_in, *tag_out, *text;
    ascii unso[50];
    u16 pos_sms = 0, pos, len;
    u16 match_tag_in, match_tag_out;
    bool sms_tobe_fwd = TRUE;

    while ( (SmsText[pos_sms] == '#') && (pos_sms < wm_strlen(SmsText)) )
    {
        TRACE (( AUTO_TRACE_LEVEL, "SMS AUTOMATON "));

        // Storing tag_in
        pos = pos_sms+1;
        while (SmsText[++pos_sms] != '#');
        len = pos_sms-pos;
        tag_in = (ascii *)adl_memGet((u16)(len+1));
        wm_strncpy( tag_in, SmsText+pos, len);
        tag_in[len] = 0;
        match_tag_in = wm_strSwitch(tag_in, "TEST", "VALUE", NULL);

        // Storing text
        pos = pos_sms+1;
        while (SmsText[++pos_sms] != '#');
        len = pos_sms-pos;
        text = (ascii *)adl_memGet((u16)(len+1));
        wm_strncpy( text, SmsText+pos, len);
        text[len] = 0;

        if (SmsText[++pos_sms] == '/')
        {
            // Storing tag_out
            pos = pos_sms+1;
            while (SmsText[++pos_sms] != '#');
            len = pos_sms-pos;
            tag_out = (ascii *)adl_memGet((u16)(len+1));
            wm_strncpy( tag_out, SmsText+pos, len);
            tag_out[len] = 0;
            match_tag_out = wm_strSwitch(tag_in, "TEST", "VALUE", NULL);

            if ( (match_tag_in > 0) && (match_tag_out > 0)
              && (match_tag_in == match_tag_out ) )
            {
                sms_tobe_fwd = FALSE;
                wm_strcpy(unso, "\r\n+WOST: \"");
                wm_strcat(unso, tag_out);
                wm_strcat(unso, "\",\"");
                wm_strcat(unso, text);
                wm_strcat(unso, "\"\r\n");
                adl_atSendResponse(ADL_AT_UNS, unso);
            }
            pos_sms++;
            while ( (SmsText[pos_sms] != '#') && (pos_sms < wm_strlen(SmsText)) )
                pos_sms++;
        }
        adl_memRelease(tag_in);
        adl_memRelease(text);
        adl_memRelease(tag_out);
    }

    return sms_tobe_fwd;
}
