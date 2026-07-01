# Microsoft Developer Studio Project File - Name="AVL" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) External Target" 0x0106

CFG=AVL - Win32 Wismo_Target
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "AVL.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "AVL.mak" CFG="AVL - Win32 Wismo_Target"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "AVL - Win32 Wismo_Target" (based on "Win32 (x86) External Target")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "arm/out"
# PROP BASE Intermediate_Dir "arm/out"
# PROP BASE Cmd_Line "NMAKE /f AVL.mak"
# PROP BASE Rebuild_Opt "/a"
# PROP BASE Target_File "AVL.exe"
# PROP BASE Bsc_Name "AVL.bsc"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "arm/out"
# PROP Intermediate_Dir "arm/out"
# PROP Cmd_Line "%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmmake AVL -n"
# PROP Rebuild_Opt "-c"
# PROP Target_File "AVL"
# PROP Bsc_Name ""
# PROP Target_Dir ""
# Begin Target

# Name "AVL - Win32 Wismo_Target"

!IF  "$(CFG)" == "AVL - Win32 Wismo_Target"

!ENDIF 

# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=./src/appli.c
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=./inc/ed_answer.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_common.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_dialup.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_dns.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_ftp.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_gprs.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_gprs_antigo.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_msgcodes.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_ping.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_pop3.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_ppp.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_smtp.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_socket.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_udpsocket.h
# End Source File
# Begin Source File

SOURCE=./inc/gps.h
# End Source File
# Begin Source File

SOURCE=./inc/ipconnect.h
# End Source File
# Begin Source File

SOURCE="..\..\..\OpenAT\Tools\GCC\arm-elf\include\math.h"
# End Source File
# Begin Source File

SOURCE="..\..\..\OpenAT\Tools\GCC\arm-elf\include\sys\reent.h"
# End Source File
# End Group
# Begin Group "Open-AT ADL Interface Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_ad.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_AppliInit.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_at.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_bus.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_call.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_CmdHandler.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_CmdStackHandler.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_error.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_fcm.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_flash.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_global.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_gpio.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_gprs.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_gps.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_memory.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_RspHandler.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_safe.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_sim.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_sms.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_str.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_TimerHandler.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_traces.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_UnSoHandler.h"
# End Source File
# Begin Source File

SOURCE="$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_wap.h"
# End Source File
# End Group
# Begin Source File

SOURCE=.\new_project.html
# End Source File
# End Target
# End Project
