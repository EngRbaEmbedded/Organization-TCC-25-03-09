===============================================================================
                                W A V E C O M
===============================================================================

OPEN AT V1.10
Updated : April 22th, 2002

===============================================================================

(To print this file : use Notepad and remove all margins and default header.)

                       ---------------------------------
                              Content of this file
                       ---------------------------------

Sample application Get V24 Signal description

I.      Changes
II.     Application description




   
I - Changes
===========

* 02/07/03  -   V1.00
  Initial revision.



II - Application description
============================

 This application provides unsolicited indications in order to inform the
external application of the current states of CTS and DSR signals of the serial line.
Every second, the application call wm_ioSerialGetSignal() to know if CTS or DSR signals
have changed and send an unsolicited indication if necessary.
