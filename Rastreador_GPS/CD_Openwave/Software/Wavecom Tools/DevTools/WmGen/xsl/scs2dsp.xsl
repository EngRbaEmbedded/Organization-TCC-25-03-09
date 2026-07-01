<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform" version="1.0">
<xsl:output method="text" />

<xsl:template match="/"># Microsoft Developer Studio Project File - Name="<xsl:value-of select='//Name'/>" - Package Owner=&lt;4&gt;
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) External Target" 0x0106

CFG=<xsl:value-of select='//Name'/> - Win32 Wismo_Target
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "<xsl:value-of select='//Name'/>.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "<xsl:value-of select='//Name'/>.mak" CFG="<xsl:value-of select='//Name'/> - Win32 Wismo_Target"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "<xsl:value-of select='//Name'/> - Win32 Wismo_Target" (based on "Win32 (x86) External Target")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""

!IF  "$(CFG)" == "<xsl:value-of select='//Name'/> - Win32 Wismo_Target"

# PROP BASE Use_MFC
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "arm/out"
# PROP BASE Intermediate_Dir "arm/out"
# PROP BASE Cmd_Line "NMAKE /f <xsl:value-of select='//Name'/>.mak"
# PROP BASE Rebuild_Opt "/a"
# PROP BASE Target_File "<xsl:value-of select='//Name'/>.exe"
# PROP BASE Bsc_Name "<xsl:value-of select='//Name'/>.bsc"
# PROP BASE Target_Dir ""
# PROP Use_MFC
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "arm/out"
# PROP Intermediate_Dir "arm/out"
# PROP Cmd_Line "%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmmake <xsl:value-of select='//Name'/> -n"
# PROP Rebuild_Opt "-c"
# PROP Target_File "<xsl:value-of select='//Name'/>"
# PROP Bsc_Name ""
# PROP Target_Dir ""

!ENDIF 

# Begin Target

# Name "<xsl:value-of select='//Name'/> - Win32 Wismo_Target"

!IF  "$(CFG)" == "<xsl:value-of select='//Name'/> - Win32 Wismo_Target"

!ENDIF 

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
