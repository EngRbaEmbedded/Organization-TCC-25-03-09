/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2003
*/

/****************************************************************************/
/*  File    : wm_snd.h                                                      */
/*--------------------------------------------------------------------------*/
/*  Scope   : sound interface API                                           */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*
  $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\APP-ITF\wm_snd.h-arc $
 * --------------------------------------------------------------------------
 *  Date     | Author | Revision       | Description
 * ----------+--------+----------------+-------------------------------------
 *  25.11.03 | dpo    | 1.1            | * Prototypes update                
 * ----------+--------+----------------+-------------------------------------
 *  10.10.03 | dpo    | 1.0            | Initial revision.                  
 * ----------+--------+----------------+-------------------------------------
*/
/****************************************************************************/

#ifndef __WM_SND_H__
#define __WM_SND_H__

/****************************************************************************/
/*  Structures assosiated to Sound API                                      */
/****************************************************************************/

// Sound destination type
typedef enum
{
    WM_SND_DEST_BUZZER,     // Not usable for DTMF tones
    WM_SND_DEST_SPEAKER,
    WM_SND_DEST_GSM         // Usable only for DTMF tones
} wm_snd_dest_e;

// Notes definition
#define WM_SND_C0   0x0100  // C0 
#define WM_SND_C0S  0x0200  // C0 #
#define WM_SND_D0   0x0300  // D0 
#define WM_SND_D0S  0x0400  // D0 #
#define WM_SND_E0   0x0500  // E0 
#define WM_SND_F0   0x0600  // F0 
#define WM_SND_F0S  0x0700  // F0 #
#define WM_SND_G0   0x0800  // G0 
#define WM_SND_G0S  0x0900  // G0 #
#define WM_SND_A0   0x0A00  // A0 
#define WM_SND_A0S  0x0B00  // A0 #
#define WM_SND_B0   0x0C00  // B0 
#define WM_SND_C1   0x0D00  // C1 
#define WM_SND_C1S  0x0E00  // C1 #
#define WM_SND_D1   0x0F00  // D1 
#define WM_SND_D1S  0x1000  // D1 #
#define WM_SND_E1   0x1100  // E1 
#define WM_SND_F1   0x1200  // F1 
#define WM_SND_F1S  0x1300  // F1 #
#define WM_SND_G1   0x1400  // G1 
#define WM_SND_G1S  0x1500  // G1 #
#define WM_SND_A1   0x1600  // A1 
#define WM_SND_A1S  0x1700  // A1 #
#define WM_SND_B1   0x1800  // B1 
#define WM_SND_C2   0x1900  // C2 
#define WM_SND_C2S  0x1A00  // C2 #
#define WM_SND_D2   0x1B00  // D2 
#define WM_SND_D2S  0x1C00  // D2 #
#define WM_SND_E2   0x1D00  // E2 
#define WM_SND_F2   0x1E00  // F2 
#define WM_SND_F2S  0x1F00  // F2 #
#define WM_SND_G2   0x2000  // G2 
#define WM_SND_G2S  0x2100  // G2 #
#define WM_SND_A2   0x2200  // A2 
#define WM_SND_A2S  0x2300  // A2 #
#define WM_SND_B2   0x2400  // B2 
#define WM_SND_C3   0x2500  // C3
#define WM_SND_C3S  0x2600  // C3 #
#define WM_SND_D3   0x2700  // D3 
#define WM_SND_D3S  0x2800  // D3 #
#define WM_SND_E3   0x2900  // E3
#define WM_SND_F3   0x2A00  // F3 
#define WM_SND_F3S  0x2B00  // F3 #
#define WM_SND_G3   0x2C00  // G3 
#define WM_SND_G3S  0x2D00  // G3 #
#define WM_SND_A3   0x2E00  // A3 
#define WM_SND_A3S  0x2F00  // A3 #
#define WM_SND_B3   0x3000  // B3 
#define WM_SND_C4   0x3100  // C4
#define WM_SND_C4S  0x3200  // C4 #
#define WM_SND_D4   0x3300  // D4 
#define WM_SND_D4S  0x3400  // D4 #
#define WM_SND_E4   0x3500  // E4
#define WM_SND_F4   0x3600  // F4 
#define WM_SND_F4S  0x3700  // F4 #
#define WM_SND_G4   0x3800  // G4 
#define WM_SND_G4S  0x3900  // G4 #
#define WM_SND_A4   0x3A00  // A4 
#define WM_SND_A4S  0x3B00  // A4 #
#define WM_SND_B4   0x3C00  // B4 
#define WM_SND_C5   0x3D00  // C5
#define WM_SND_C5S  0x3E00  // C5 #
#define WM_SND_D5   0x3F00  // D5 
#define WM_SND_D5S  0x4000  // D5 #
#define WM_SND_E5   0x4100  // E5
#define WM_SND_F5   0x4200  // F5 
#define WM_SND_F5S  0x4300  // F5 #
#define WM_SND_G5   0x4400  // G5 
#define WM_SND_G5S  0x4500  // G5 #
#define WM_SND_A5   0x4600  // A5 
#define WM_SND_A5S  0x4700  // A5 #
#define WM_SND_B5   0x4800  // B5 
#define WM_SND_C6   0x4900  // C6
#define WM_SND_C6S  0x4A00  // C6 #
#define WM_SND_D6   0x4B00  // D6 
#define WM_SND_D6S  0x4C00  // D6 #
#define WM_SND_E6   0x4D00  // E6
#define WM_SND_F6   0x4E00  // F6 
#define WM_SND_F6S  0x4F00  // F6 #
#define WM_SND_G6   0x5000  // G6 
#define WM_SND_G6S  0x5100  // G6 #
#define WM_SND_A6   0x5200  // A6 
#define WM_SND_A6S  0x5300  // A6 #
#define WM_SND_B6   0x5400  // B6 
#define WM_SND_C7   0x5500  // C7
#define WM_SND_C7S  0x5600  // C7 #
#define WM_SND_D7   0x5700  // D7 
#define WM_SND_D7S  0x5800  // D7 #
#define WM_SND_E7   0x5900  // E7
#define WM_SND_F7   0x5A00  // F7 
#define WM_SND_F7S  0x5B00  // F7 #
#define WM_SND_G7   0x5C00  // G7 
#define WM_SND_G7S  0x5D00  // G7 #
#define WM_SND_A7   0x5E00  // A7 
#define WM_SND_A7S  0x5F00  // A7 #
#define WM_SND_B7   0x6000  // B7
    
#define WM_SND_NO_SOUND 0xFF00


// Notes duration for melody
#define WM_SND_ROUND    0x10
#define WM_SND_MWHITEP  0x0C
#define WM_SND_MWHITE   0x08
#define WM_SND_MBLACKP  0x06
#define WM_SND_MBLACK   0x04
#define WM_SND_QUAVERP  0x03
#define WM_SND_QUAVER   0x02
#define WM_SND_MSHORT   0x01


/****************************************************************************/
/*  Sound functions                                                         */
/****************************************************************************/

s32 wm_sndTonePlay ( wm_snd_dest_e Destination, u16 Frequency, u8 Duration, u8 Gain );
/* Play a tone                                                              */
/* PARAMETERS                                                               */
/*  Destination : where to play the required tone                           */
/*  Frequency : tone frequency to play                                      */
/*  Duration : tone duration (steps of 20ms, 0 = infinite)                  */
/*  Gain : tone gain                                                        */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_sndToneStop ( wm_snd_dest_e Destination );
/* Stop a tone                                                              */
/* PARAMETERS                                                               */
/*  Destination : where to stop the required tone                           */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_sndDtmfPlay ( wm_snd_dest_e Destination, ascii Dtmf, u8 Duration, u8 Gain );
/* play a dtmf                                                              */
/* PARAMETERS                                                               */
/*  Destination : where to play the required DTMF tone                      */
/*  Dtmf : DTMF tone to play (values are '0' - '9', '*', '#', 'A' - 'D')    */
/*  Duration : tone duration (steps of 20ms, 0 = infinite)                  */
/*  Gain : tone gain                                                        */
/* RETURNS                                                                  */
/* Nb of written bytes on success                                           */
/* negative error value                                                     */


s32 wm_sndDtmfStop ( wm_snd_dest_e Destination );
/* stop a dtmf                                                              */
/* PARAMETERS                                                               */
/*  Destination : where to stop the required DTMF tone                      */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_sndMelodyPlay ( wm_snd_dest_e Destination, u16* Melody, u16 Tempo, u8 Cycle, u8 Gain );
/* play a melody                                                            */
/* PARAMETERS                                                               */
/*  Destination : where to play the required melody                         */
/*  Melody : Notes/Duration melody table, ended by 0                        */
/*  Tempo : melody tempo (1 = a black duration of 20ms)                     */
/*  Cycle : number of times the melody is plaid (0 = infinite)              */
/*  Gain : melody gain                                                      */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */


s32 wm_sndMelodyStop ( wm_snd_dest_e Destination );
/* stop a melody                                                            */
/* PARAMETERS                                                               */
/*  Destination : where to stop the required melody                         */
/* RETURNS                                                                  */
/* a positive or null value on success                                      */
/* negative error value                                                     */

#endif // __WM_SND_H__
