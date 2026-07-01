<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform" version="1.0">
<xsl:output method="text" />

<xsl:template match="/"># Microsoft Developer Studio Project File - Name="<xsl:value-of select='//Name'/>_rte" - Package Owner=&lt;4&gt;
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

<xsl:if test="//Project/@Type ='bin'"># TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102</xsl:if>
<xsl:if test="//Project/@Type ='lib'"># TARGTYPE "Win32 (x86) Static Library" 0x0104</xsl:if>

CFG=<xsl:value-of select='//Name'/>_rte - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "<xsl:value-of select='//Name'/>_rte.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "<xsl:value-of select='//Name'/>_rte.mak" CFG="<xsl:value-of select='//Name'/>_rte - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "<xsl:value-of select='//Name'/>_rte - Win32 Release" (based on "Win32 (x86) <xsl:if test="//Project/@Type ='bin'">Application</xsl:if><xsl:if test="//Project/@Type ='lib'">Static Library</xsl:if>")
!MESSAGE "<xsl:value-of select='//Name'/>_rte - Win32 Debug" (based on "Win32 (x86) <xsl:if test="//Project/@Type ='bin'">Application</xsl:if><xsl:if test="//Project/@Type ='lib'">Static Library</xsl:if>")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe<xsl:if test="//Project/@Type ='bin'">
MTL=midl.exe</xsl:if>
RSC=rc.exe

!IF  "$(CFG)" == "<xsl:value-of select='//Name'/>_rte - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "rte/vc6/Release"
# PROP BASE Intermediate_Dir "rte/vc6/Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "rte/vc6/Release"
# PROP Intermediate_Dir "rte/vc6/Release"<xsl:if test="//Project/@Type ='bin'">
# PROP Ignore_Export_Lib 0</xsl:if>
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" <xsl:if test="//Project/@Type ='bin'">/D "_WINDOWS" /D "_USRDLL"</xsl:if><xsl:if test="//Project/@Type ='lib'">/D "_MBCS" /D "_LIB"</xsl:if> /YX /FD /c
# ADD CPP /nologo /Zp4 /MD /W3 /GX /O2 <xsl:for-each select="//IncludePath/IncPath">/I "<xsl:value-of select='.'/>" </xsl:for-each> <xsl:for-each select="//Addons/UseAddon">/I "$(WMLIBHOME)/<xsl:value-of select='.'/>/inc" </xsl:for-each> /I "$(WMATHOME_DOS)/TgtGen/WmHeader" /I "$(WMATHOME_DOS)/TgtGen/Adl/Headers" /D "WIN32" /D "NDEBUG" <xsl:if test="//Project/@Type ='bin'">/D "_WINDOWS" /D "_USRDLL"</xsl:if><xsl:if test="//Project/@Type ='lib'">/D "_LIB"</xsl:if> /D "_MBCS" /D "__REMOTETASKS__" <xsl:for-each select="//Flags/Flag">/D "<xsl:value-of select='.'/>" </xsl:for-each> /FR /YX /FD /Zm200 /c<xsl:if test="//Project/@Type ='bin'">
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32</xsl:if>
# ADD BASE RSC /l 0x40c /d "NDEBUG"
# ADD RSC /l 0x40c /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
<xsl:if test="//Project/@Type ='bin'">LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /machine:I386
# ADD LINK32 {LibList} {ADDONLIB} <xsl:for-each select="//Objects/ObjFile"><xsl:if test="./@type = 'prefixed'"> rte_<xsl:value-of select='.'/>.obj</xsl:if></xsl:for-each> <xsl:if test="//Project/@OldTaskInterface ='ON'">rte_oldtaskitf.obj</xsl:if> /nologo /subsystem:windows /dll /machine:I386 /include:"_opecCustomerTaskInit" /libpath:"$(WMATHOME_DOS)\TgtGen\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Adl\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Rte_Lib" <xsl:for-each select="//ObjectPath/ObjPath"><xsl:if test="./@type = 'absolute'"> /libpath:"<xsl:value-of select='.'/>"</xsl:if></xsl:for-each>
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmpostbuild.sh vc6/Release <xsl:value-of select='//Name'/>_rte
# End Special Build Tool</xsl:if>
<xsl:if test="//Project/@Type ='lib'">LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo</xsl:if>

!ELSEIF  "$(CFG)" == "<xsl:value-of select='//Name'/>_rte - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "rte/vc6/Debug"
# PROP BASE Intermediate_Dir "rte/vc6/Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "rte/vc6/Debug"
# PROP Intermediate_Dir "rte/vc6/Debug"<xsl:if test="//Project/@Type ='bin'">
# PROP Ignore_Export_Lib 0</xsl:if>
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" <xsl:if test="//Project/@Type ='bin'">/D "_WINDOWS" /D "_USRDLL"</xsl:if><xsl:if test="//Project/@Type ='lib'">/D "_MBCS" /D "_LIB"</xsl:if> /YX /FD /GZ /c
# ADD CPP /nologo /Zp4 /MDd /W3 /Gm /GX /ZI /Od <xsl:for-each select="//IncludePath/IncPath">/I "<xsl:value-of select='.'/>" </xsl:for-each> <xsl:for-each select="//Addons/UseAddon">/I "$(WMLIBHOME)/<xsl:value-of select='.'/>/inc" </xsl:for-each> /I "$(WMATHOME_DOS)/TgtGen/WmHeader" /I "$(WMATHOME_DOS)/TgtGen/Adl/Headers" /D "WIN32" /D "_DEBUG" <xsl:if test="//Project/@Type ='bin'">/D "_WINDOWS" /D "_USRDLL"</xsl:if><xsl:if test="//Project/@Type ='lib'">/D "_LIB"</xsl:if> /D "_MBCS" /D "__REMOTETASKS__" <xsl:for-each select="//Flags/Flag">/D "<xsl:value-of select='.'/>" </xsl:for-each> /FR /YX /FD /Zm200 /GZ /c<xsl:if test="//Project/@Type ='bin'">
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32</xsl:if>
# ADD BASE RSC /l 0x40c /d "_DEBUG"
# ADD RSC /l 0x40c /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
<xsl:if test="//Project/@Type ='bin'">LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /dll /debug /machine:I386 /pdbtype:sept
# ADD LINK32 {LibList} {ADDONLIB} <xsl:for-each select="//Objects/ObjFile"><xsl:if test="./@type = 'prefixed'"> rte_<xsl:value-of select='.'/>.obj</xsl:if></xsl:for-each> <xsl:if test="//Project/@OldTaskInterface ='ON'">rte_oldtaskitf.obj</xsl:if> /nologo /subsystem:windows /dll /incremental:no /debug /machine:I386 /include:"_opecCustomerTaskInit" /pdbtype:sept /libpath:"$(WMATHOME_DOS)\TgtGen\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Adl\Library" /libpath:"$(WMATHOME_DOS)\TgtGen\Rte_Lib" <xsl:for-each select="//ObjectPath/ObjPath"><xsl:if test="./@type = 'absolute'"> /libpath:"<xsl:value-of select='.'/>"</xsl:if></xsl:for-each>
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmpostbuild.sh vc6/Debug <xsl:value-of select='//Name'/>_rte
# End Special Build Tool</xsl:if>
<xsl:if test="//Project/@Type ='lib'">LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo</xsl:if>

!ENDIF 

# Begin Target

# Name "<xsl:value-of select='//Name'/>_rte - Win32 Release"
# Name "<xsl:value-of select='//Name'/>_rte - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
<xsl:for-each select="//Sources/SrcFile"># Begin Source File
<xsl:variable name="FileName" select='.'/><xsl:variable name="FileRef" select='./@ref'/>
SOURCE=<xsl:for-each select="//SourcePath/SrcPath"><xsl:if test="./@ref = $FileRef"><xsl:value-of select='.'/>/<xsl:value-of select='$FileName'/></xsl:if></xsl:for-each>
# End Source File
</xsl:for-each>
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
<xsl:for-each select="//Headers/IncFile"># Begin Source File
<xsl:variable name="FileName" select='.'/><xsl:variable name="FileRef" select='./@ref'/>
SOURCE=<xsl:for-each select="//IncludePath/IncPath"><xsl:if test="./@ref = $FileRef"><xsl:value-of select='.'/>/<xsl:value-of select='$FileName'/></xsl:if></xsl:for-each>
# End Source File
</xsl:for-each>
# End Group
<xsl:if test="//Project/@API = 'OAT'">
# Begin Group "Open-AT Basic Interface Files"
</xsl:if>
<xsl:if test="//Project/@API = 'ADL'">
# Begin Group "Open-AT ADL Interface Files"
</xsl:if>

# PROP Default_Filter "h;hpp;hxx;hm;inl"
<xsl:for-each select="//Interface/ItfFile"># Begin Source File

SOURCE=<xsl:value-of select='.'/>
# End Source File
</xsl:for-each>
# End Group
<xsl:if test="not($HelpFile = '')">
# Begin Source File
SOURCE=.\<xsl:value-of select='$HelpFile'/>
# End Source File
</xsl:if>
# End Target
# End Project

</xsl:template>

</xsl:stylesheet>
