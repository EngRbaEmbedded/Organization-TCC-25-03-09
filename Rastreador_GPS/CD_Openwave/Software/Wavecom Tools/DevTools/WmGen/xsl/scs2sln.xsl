<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform" version="1.0">
<xsl:output method="text" />

<xsl:template match="/">Microsoft Visual Studio Solution File, Format Version <xsl:value-of select='$SlnVers'/>
Project("{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}") = "<xsl:value-of select='//Name'/>_rte", "<xsl:value-of select='//Name'/>{Suffix}_rte.vcproj", "<xsl:value-of select='$PrjRteGUID'/>"
<xsl:if test="$SlnVers = '8.00'">
	ProjectSection(ProjectDependencies) = postProject
		<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">{<xsl:value-of select='.'/>_rteGUID} = {<xsl:value-of select='.'/>_rteGUID}
		</xsl:if></xsl:for-each>
	EndProjectSection
</xsl:if>
EndProject
Project("{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}") = "<xsl:value-of select='//Name'/>", "<xsl:value-of select='//Name'/>{Suffix}.vcproj", "<xsl:value-of select='$PrjGUID'/>"
<xsl:if test="$SlnVers = '8.00'">
	ProjectSection(ProjectDependencies) = postProject
		<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">{<xsl:value-of select='.'/>GUID} = {<xsl:value-of select='.'/>GUID}
		</xsl:if></xsl:for-each>
	EndProjectSection
</xsl:if>
EndProject
<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">
<xsl:variable name="FileName" select='.'/><xsl:variable name="FileRef" select='./@ref'/>
<xsl:for-each select="//LibraryPath/LibPath"><xsl:if test="./@ref = $FileRef">Project("{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}") = "<xsl:value-of select='$FileName'/>_rte", "<xsl:value-of select='.'/>\<xsl:value-of select='$FileName'/>{Suffix}_rte.vcproj", "{<xsl:value-of select='$FileName'/>_rteGUID}"
<xsl:if test="$SlnVers = '8.00'">
	ProjectSection(ProjectDependencies) = postProject
	EndProjectSection
</xsl:if>
EndProject
Project("{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}") = "<xsl:value-of select='$FileName'/>", "<xsl:value-of select='.'/>\<xsl:value-of select='$FileName'/>{Suffix}.vcproj", "{<xsl:value-of select='$FileName'/>GUID}"
<xsl:if test="$SlnVers = '8.00'">
	ProjectSection(ProjectDependencies) = postProject
	EndProjectSection
</xsl:if>
EndProject
</xsl:if></xsl:for-each></xsl:if></xsl:for-each>
Global
	GlobalSection(SolutionConfiguration) = preSolution
<xsl:if test="$SlnVers = '8.00'">
		Debug = Debug
		Release = Release
		Wismo Target = Wismo Target
</xsl:if>
<xsl:if test="$SlnVers = '7.00'">
		ConfigName.0 = Debug
		ConfigName.1 = Release
		ConfigName.2 = Wismo Target
	EndGlobalSection
	GlobalSection(ProjectDependencies) = postSolution
<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">
		<xsl:value-of select='$PrjRteGUID'/>.<xsl:value-of select="position() - 1"/> = {<xsl:value-of select='.'/>_rteGUID}
		<xsl:value-of select='$PrjGUID'/>.<xsl:value-of select="position() - 1"/> = {<xsl:value-of select='.'/>GUID}
</xsl:if></xsl:for-each>
</xsl:if>
	EndGlobalSection
	GlobalSection(ProjectConfiguration) = postSolution
		<xsl:value-of select='$PrjRteGUID'/>.Debug.ActiveCfg = Debug|Win32
		<xsl:value-of select='$PrjRteGUID'/>.Debug.Build.0 = Debug|Win32
		<xsl:value-of select='$PrjRteGUID'/>.Release.ActiveCfg = Release|Win32
		<xsl:value-of select='$PrjRteGUID'/>.Release.Build.0 = Release|Win32
		<xsl:value-of select='$PrjRteGUID'/>.Wismo Target.ActiveCfg = Release|Win32
		<xsl:value-of select='$PrjGUID'/>.Debug.ActiveCfg = Wismo Target|Win32
		<xsl:value-of select='$PrjGUID'/>.Release.ActiveCfg = Wismo Target|Win32
		<xsl:value-of select='$PrjGUID'/>.Wismo Target.ActiveCfg = Wismo Target|Win32
		<xsl:value-of select='$PrjGUID'/>.Wismo Target.Build.0 = Wismo Target|Win32
		<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">{<xsl:value-of select='.'/>GUID}.Debug.ActiveCfg = Wismo Target|Win32
		{<xsl:value-of select='.'/>GUID}.Release.ActiveCfg = Wismo Target|Win32
		{<xsl:value-of select='.'/>GUID}.Wismo Target.ActiveCfg = Wismo Target|Win32
		{<xsl:value-of select='.'/>GUID}.Wismo Target.Build.0 = Wismo Target|Win32
		{<xsl:value-of select='.'/>_rteGUID}.Debug.ActiveCfg = Debug|Win32
		{<xsl:value-of select='.'/>_rteGUID}.Debug.Build.0 = Debug|Win32
		{<xsl:value-of select='.'/>_rteGUID}.Release.ActiveCfg = Release|Win32
		{<xsl:value-of select='.'/>_rteGUID}.Release.Build.0 = Release|Win32
		{<xsl:value-of select='.'/>_rteGUID}.Wismo Target.ActiveCfg = Release|Win32
		</xsl:if></xsl:for-each>
	EndGlobalSection
	GlobalSection(ExtensibilityGlobals) = postSolution
	EndGlobalSection
	GlobalSection(ExtensibilityAddIns) = postSolution
	EndGlobalSection
EndGlobal
</xsl:template>

</xsl:stylesheet>
