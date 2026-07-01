# Microsoft Developer Studio Project File - Name="AVL_rte" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=AVL_rte - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "AVL_rte.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "AVL_rte.mak" CFG="AVL_rte - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "AVL_rte - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "AVL_rte - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "AVL_rte - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "rte/vc6/Release"
# PROP BASE Intermediate_Dir "rte/vc6/Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "rte/vc6/Release"
# PROP Intermediate_Dir "rte/vc6/Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_USRDLL" /YX /FD /c
# ADD CPP /nologo /Zp4 /MD /W3 /GX /O2 /I "./inc" /I "./itf" /I "C:OpenATToolsGCCarm-elflib" /I "$(WMLIBHOME)/TCPIP/v3.02/inc"  /I "$(WMATHOME_DOS)/TgtGen/WmHeader" /I "$(WMATHOME_DOS)/TgtGen/Adl/Headers" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_USRDLL" /D "_MBCS" /D "__REMOTETASKS__" /D "__OAT_API_VERSION__=302"  /FR /YX /FD /Zm200 /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /machine:I386
# ADD LINK32 rte_wmadl_302.b03.lib  $(WMLIBHOME)/TCPIP/v3.02/rte_eDLib_302.lib  /nologo /subsystem:windows /dll /machine:I386 /include:"_opecCustomerTaskInit" /libpath:"$(WMATHOME_DOS)\TgtGen\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Adl\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Rte_Lib" 
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmpostbuild.sh vc6/Release AVL_rte
# End Special Build Tool

!ELSEIF  "$(CFG)" == "AVL_rte - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "rte/vc6/Debug"
# PROP BASE Intermediate_Dir "rte/vc6/Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "rte/vc6/Debug"
# PROP Intermediate_Dir "rte/vc6/Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_USRDLL" /YX /FD /GZ /c
# ADD CPP /nologo /Zp4 /MDd /W3 /Gm /GX /ZI /Od /I "./inc" /I "./itf" /I "C:OpenATToolsGCCarm-elflib" /I "$(WMLIBHOME)/TCPIP/v3.02/inc"  /I "$(WMATHOME_DOS)/TgtGen/WmHeader" /I "$(WMATHOME_DOS)/TgtGen/Adl/Headers" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_USRDLL" /D "_MBCS" /D "__REMOTETASKS__" /D "__OAT_API_VERSION__=302"  /FR /YX /FD /Zm200 /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 rte_wmadl_302.b03.lib  $(WMLIBHOME)/TCPIP/v3.02/rte_eDLib_302.lib  /nologo /subsystem:windows /dll /incremental:no /debug /machine:I386 /include:"_opecCustomerTaskInit" /pdbtype:sept /libpath:"$(WMATHOME_DOS)\TgtGen\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Adl\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Rte_Lib" 
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmpostbuild.sh vc6/Debug AVL_rte
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "AVL_rte - Win32 Release"
# Name "AVL_rte - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=./src/appli.c
# End Source File

# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=./inc/ipconnect.h
# End Source File
# Begin Source File

SOURCE=./inc/gps.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_udpsocket.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_socket.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_smtp.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_ppp.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_pop3.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_ping.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_msgcodes.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_gprs_antigo.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_gprs.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_ftp.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_dns.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_dialup.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_common.h
# End Source File
# Begin Source File

SOURCE=./inc/ed_answer.h
# End Source File

# End Group

# Begin Group "Open-AT ADL Interface Files"


# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_AppliInit.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_CmdHandler.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_CmdStackHandler.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_RspHandler.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_TimerHandler.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_UnSoHandler.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_ad.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_at.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_bus.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_call.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_error.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_fcm.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_flash.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_global.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_gpio.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_gprs.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_gps.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_memory.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_safe.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_sim.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_sms.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_str.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_traces.h
# End Source File
# Begin Source File

SOURCE=$(WMATHOME_DOS)/TgtGen/Adl/Headers/adl_wap.h
# End Source File

# End Group

# Begin Source File
SOURCE=.\new_project.html
# End Source File

# End Target
# End Project

