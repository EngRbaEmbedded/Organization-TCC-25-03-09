<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
                version="1.0">
<xsl:output method="xml" indent="yes" />

<xsl:template match="/">
<xsl:element name="VisualStudioProject">
	<xsl:attribute name="ProjectType">Visual C++</xsl:attribute>
	<xsl:attribute name="Version">{Version}</xsl:attribute>
	<xsl:attribute name="Name"><xsl:value-of select='//Name'/></xsl:attribute>
	<xsl:attribute name="ProjectGUID"><xsl:value-of select="$PrjGUID"/></xsl:attribute>
	<xsl:attribute name="RootNamespace"><xsl:value-of select='//Name'/></xsl:attribute>
	<xsl:attribute name="Keyword">MakeFileProj</xsl:attribute>
	<Platforms>
		<Platform
			Name="Win32"/>
	</Platforms>
	<Configurations>
		<Configuration
			Name="Wismo Target|Win32"
			OutputDirectory="arm\out"
			IntermediateDirectory="arm\out"
			ConfigurationType="0">
			<xsl:element name="Tool">
				<xsl:attribute name="Name">VCNMakeTool</xsl:attribute>
				<xsl:attribute name="BuildCommandLine">%WMATHOME_DOS%/TgtGen/WmGen/wmlauncher.bat wmmake <xsl:value-of select='//Name'/> -n</xsl:attribute>
				<xsl:attribute name="ReBuildCommandLine">%WMATHOME_DOS%/TgtGen/WmGen/wmlauncher.bat wmmake <xsl:value-of select='//Name'/> -c -n</xsl:attribute>
				<xsl:attribute name="CleanCommandLine">%WMATHOME_DOS%/TgtGen/WmGen/wmlauncher.bat wmmake <xsl:value-of select='//Name'/> all_clean</xsl:attribute>
				<xsl:attribute name="Output"><xsl:value-of select='//Name'/></xsl:attribute>
			</xsl:element>
		</Configuration>
	</Configurations>
	<References>
	</References>
	<Files>
		<xsl:element name="Filter">
			<xsl:attribute name="Name">Source Files</xsl:attribute>
			<xsl:attribute name="Filter">cpp;c;cxx;def;odl;idl;hpj;bat;asm;asmx</xsl:attribute>
			<xsl:attribute name="UniqueIdentifier">{4FC737F1-C7A5-4376-A066-2A32D752A2FF}</xsl:attribute>
			<xsl:for-each select="//Sources/SrcFile">
				<xsl:variable name="FileName" select='.'/>
				<xsl:variable name="FileRef" select='./@ref'/>
				<xsl:element name="File">
					<xsl:attribute name="RelativePath"><xsl:for-each select="//SourcePath/SrcPath"><xsl:if test="./@ref = $FileRef"><xsl:value-of select='.'/>\<xsl:value-of select='$FileName'/></xsl:if></xsl:for-each></xsl:attribute>
				</xsl:element>
			</xsl:for-each>
		</xsl:element>
		<xsl:element name="Filter">
			<xsl:attribute name="Name">Header Files</xsl:attribute>
			<xsl:attribute name="Filter">h;hpp;hxx;hm;inl;inc;xsd</xsl:attribute>
			<xsl:attribute name="UniqueIdentifier">{93995380-89BD-4b04-88EB-625FBE52EBFB}</xsl:attribute>
			<xsl:for-each select="//Headers/IncFile">
				<xsl:variable name="FileName" select='.'/>
				<xsl:variable name="FileRef" select='./@ref'/>
				<xsl:element name="File">
					<xsl:attribute name="RelativePath"><xsl:for-each select="//IncludePath/IncPath"><xsl:if test="./@ref = $FileRef"><xsl:value-of select='.'/>\<xsl:value-of select='$FileName'/></xsl:if></xsl:for-each></xsl:attribute>
				</xsl:element>
			</xsl:for-each>
		</xsl:element>
		<xsl:element name="Filter">
			<xsl:attribute name="Name">
				<xsl:if test="//Project/@API = 'OAT'">Open-AT Basic Interface Files</xsl:if>
				<xsl:if test="//Project/@API = 'ADL'">Open-AT ADL Interface Files</xsl:if>
			</xsl:attribute>
			<xsl:attribute name="Filter">h;hpp;hxx;hm;inl;inc;xsd</xsl:attribute>
			<xsl:attribute name="UniqueIdentifier">{93995380-89BD-4b04-88EB-625FBE52EBFB}</xsl:attribute>
			<xsl:for-each select="//Interface/ItfFile">
				<xsl:element name="File">
					<xsl:attribute name="RelativePath"><xsl:value-of select='.'/></xsl:attribute>
				</xsl:element>
			</xsl:for-each>
		</xsl:element>
		<xsl:if test="not($HelpFile = '')">
			<xsl:element name="File">
				<xsl:attribute name="RelativePath">.\<xsl:value-of select='$HelpFile'/></xsl:attribute>
			</xsl:element>
		</xsl:if>
	</Files>
	<Globals>
	</Globals>
</xsl:element>
</xsl:template>

</xsl:stylesheet>
