/*
**  Important : This software is protected by Copyright and the information
**              contained herein is confidential. Distribution, reproduction
**              as well as exploitation and transmission of its contents is
**              not allowed except if expressly permitted. Infringments
**              result in damage claims.
**              Copyright Wavecom S.A. (c) 2000
*/

/****************************************************************************/
/*  File    : wm_types.h                                                    */
/*--------------------------------------------------------------------------*/
/*  Scope   : STANDARD TYPES DEFINITIONS,                                   */
/*            contains the types definitions                                */
/*                                                                          */
/*  Contents:                                                               */
/*                                                                          */
/*  Historical :                                                            */
/*--------------------------------------------------------------------------*/
/*   Date   | Author     | Err  |  Modification                             */
/*----------+------------+------+-------------------------------------------*/
/* 09.05.00 | J.Montes   |      |  Creation                                 */
/*----------+------------+------+-------------------------------------------*/
/*
   $Log:   G:/projet/mmi/pvcsarch/archives/OPEN-MMI/APP-ITF/Wm_types.h-arc  $
 * 
 *    Rev 1.3   Aug 30 2001 11:16:46   lho
 * for functions that return a s8, define OK and ERROR 
 * 
 *    Rev 1.2   Dec 19 2000 16:07:24   jmo
 * Add $log tag for comments
*/
/****************************************************************************/

#ifndef __WM_TYPES_H__
#define __WM_TYPES_H__                                                        



/* Types redefinition for Wavecom compatility (messages, structures...) */
/* PLEASE USE ONLY THOSE TYPES opposed to standard 'C' types            */

 
#ifndef __cplusplus

typedef unsigned char   bool;
typedef unsigned char   u8;
typedef signed   char   s8;
typedef          char   ascii;
typedef unsigned short  u16;
typedef          short  s16;
typedef unsigned int    u32;
typedef          int    s32;


#elif (defined __cplusplus)

typedef unsigned _int8          u8;
typedef unsigned _int16         u16;
typedef unsigned _int32         u32;
typedef unsigned _int64         u64;
typedef          char           ascii;
typedef _int8                   s8;
typedef _int16                  s16;
typedef _int32                  s32;
typedef _int64                  s64;
#define huge

#endif

/* Boolean values for 'bool' type */
#define FALSE    0
#define TRUE     1

/* standard returned values of function */
#define OK   0
#define ERROR -1

/* not ANSI */
#if defined(__STDC__) || defined(__BORLANDC__) || defined(__arm) || defined(REMOTETASKS)

#ifndef NULL
#define NULL                    ((void *) 0)
#endif
#define USE_PROTOTYPES
#define _PROTO(X)               X

#else  /* not ANSI */

#ifndef NULL
#define NULL                    ((char *) 0)
#endif
#define _PROTO(X)               ( )

#endif /* not ANSI */

#endif  /* __WM_TYPES_H__ */




























