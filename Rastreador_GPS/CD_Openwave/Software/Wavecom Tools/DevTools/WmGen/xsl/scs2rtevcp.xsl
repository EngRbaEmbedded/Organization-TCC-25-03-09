<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
                version="1.0">
<xsl:output method="xml" indent="yes" />

<xsl:template match="/">
<xsl:element name="VisualStudioProject">
	<xsl:attribute name="ProjectType">Visual C++</xsl:attribute>
	<xsl:attribute name="Version">{Version}</xsl:attribute>
	<xsl:attribute name="Name"><xsl:value-of select='//Name'/>_rte</xsl:attribute>
	<xsl:attribute name="ProjectGUID"><xsl:value-of select="$PrjGUID"/></xsl:attribute>
	<xsl:attribute name="RootNamespace"><xsl:value-of select='//Name'/>_rte</xsl:attribute>
	<xsl:attribute name="Keyword">Win32Proj</xsl:attribute>
	<Platforms>
		<Platform
			Name="Win32"/>
	</Platforms>
	<Configurations>
		<xsl:element name="Configuration">
			<xsl:attribute name="Name">Debug|Win32</xsl:attribute>
			<xsl:attribute name="OutputDirectory">./rte/{OutPath}/Debug</xsl:attribute>
			<xsl:attribute name="IntermediateDirectory">./rte/{OutPath}/Debug</xsl:attribute>
			<xsl:attribute name="ConfigurationType">
				<xsl:if test="//Project/@Type ='lib'">4</xsl:if>
				<xsl:if test="//Project/@Type ='bin'">2</xsl:if>
			</xsl:attribute>
			<xsl:attribute name="CharacterSet">2</xsl:attribute>
			<xsl:element name="Tool">
				<xsl:attribute name="Name">VCCLCompilerTool</xsl:attribute>
				<xsl:attribute name="Optimization">0</xsl:attribute>
				<xsl:attribute name="AdditionalIncludeDirectories">&quot;$(WMATHOME_DOS)/TgtGen/WmHeader&quot;;&quot;$(WMATHOME_DOS)/TgtGen/Adl/Headers&quot;<xsl:for-each select="//IncludePath/IncPath">;&quot;<xsl:value-of select='.'/>&quot;</xsl:for-each><xsl:for-each select="//Addons/UseAddon">;&quot;$(WMLIBHOME)/<xsl:value-of select='.'/>/inc&quot;</xsl:for-each></xsl:attribute>
				<xsl:attribute name="PreprocessorDefinitions">WIN32;_DEBUG;<xsl:if test="//Project/@Type ='bin'">_WINDOWS;_USRDLL;</xsl:if><xsl:if test="//Project/@Type ='lib'">_LIB;</xsl:if>__REMOTETASKS__<xsl:for-each select="//Flags/Flag">;<xsl:value-of select='.'/></xsl:for-each></xsl:attribute>
				<xsl:attribute name="MinimalRebuild">TRUE</xsl:attribute>
				<xsl:attribute name="BasicRuntimeChecks">3</xsl:attribute>
				<xsl:attribute name="RuntimeLibrary">
					<xsl:if test="//Project/@Type ='bin'">1</xsl:if>
					<xsl:if test="//Project/@Type ='lib'">5</xsl:if>
				</xsl:attribute>
				<xsl:attribute name="UsePrecompiledHeader">0</xsl:attribute>
				<xsl:attribute name="WarningLevel">3</xsl:attribute>
				<xsl:attribute name="Detect64BitPortabilityProblems">TRUE</xsl:attribute>
				<xsl:attribute name="DebugInformationFormat">4</xsl:attribute>
			</xsl:element>
			<Tool
				Name="VCCustomBuildTool"/>
			<xsl:if test="//Project/@Type ='bin'">
				<xsl:element name="Tool">
					<xsl:attribute name="Name">VCLinkerTool</xsl:attribute>
					<xsl:attribute name="AdditionalDependencies">{LibList} <xsl:if test="//Project/@OldTaskInterface ='ON'">$(WMATHOME_DOS)/TgtGen/Library/rte_oldtaskitf.obj</xsl:if> <xsl:for-each select="//Objects/ObjFile"><xsl:if test="./@type = 'prefixed'"><xsl:variable name="FileName" select='.'/><xsl:variable name="FileRef" select='./@ref'/><xsl:for-each select="//ObjectPath/ObjPath"><xsl:if test="./@ref = $FileRef"> <xsl:value-of select='.'/>\rte_<xsl:value-of select='$FileName'/>.obj</xsl:if></xsl:for-each></xsl:if></xsl:for-each> {ADDONLIB}</xsl:attribute>
					<xsl:attribute name="OutputFile">$(OutDir)/<xsl:value-of select='//Name'/>_rte.dll</xsl:attribute>
					<xsl:attribute name="LinkIncremental">2</xsl:attribute>
					<xsl:attribute name="IgnoreDefaultLibraryNames">LIBCMTD.lib</xsl:attribute>
					<xsl:attribute name="ForceSymbolReferences">_opecCustomerTaskInit</xsl:attribute>
					<xsl:attribute name="GenerateDebugInformation">TRUE</xsl:attribute>
					<xsl:attribute name="ProgramDatabaseFile">$(OutDir)/<xsl:value-of select='//Name'/>_rte.pdb</xsl:attribute>
					<xsl:attribute name="SubSystem">2</xsl:attribute>
					<xsl:attribute name="ImportLibrary">$(OutDir)/<xsl:value-of select='//Name'/>_rte.lib</xsl:attribute>
					<xsl:attribute name="TargetMachine">1</xsl:attribute>
				</xsl:element>
			</xsl:if>
			<xsl:if test="//Project/@Type ='lib'">
				<xsl:element name="Tool">
					<xsl:attribute name="Name">VCLibrarianTool</xsl:attribute>
					<xsl:attribute name="OutputFile">$(OutDir)/<xsl:value-of select='//Name'/>_rte.lib</xsl:attribute>
				</xsl:element>
			</xsl:if>
			<Tool
				Name="VCMIDLTool"/>
			<xsl:if test="//Project/@Type ='bin'">
				<xsl:element name="Tool">
					<xsl:attribute name="Name">VCPostBuildEventTool</xsl:attribute>
					<xsl:attribute name="CommandLine">%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmpostbuild.sh {OutPath}/Debug <xsl:value-of select='//Name'/>_rte</xsl:attribute>
				</xsl:element>
			</xsl:if>
			<Tool
				Name="VCPreBuildEventTool"/>
			<Tool
				Name="VCPreLinkEventTool"/>
			<Tool
				Name="VCResourceCompilerTool"/>
			<Tool
				Name="VCWebServiceProxyGeneratorTool"/>
			<Tool
				Name="VCXMLDataGeneratorTool"/>
			<xsl:if test="//Project/@Type ='bin'">
				<Tool
					Name="VCWebDeploymentTool"/>
			</xsl:if>
			<Tool
				Name="VCManagedWrapperGeneratorTool"/>
			<Tool
				Name="VCAuxiliaryManagedWrapperGeneratorTool"/>
		</xsl:element>
		<xsl:element name="Configuration">
			<xsl:attribute name="Name">Release|Win32</xsl:attribute>
			<xsl:attribute name="OutputDirectory">./rte/{OutPath}/Release</xsl:attribute>
			<xsl:attribute name="IntermediateDirectory">./rte/{OutPath}/Release</xsl:attribute>
			<xsl:attribute name="ConfigurationType">
				<xsl:if test="//Project/@Type ='lib'">4</xsl:if>
				<xsl:if test="//Project/@Type ='bin'">2</xsl:if>
			</xsl:attribute>
			<xsl:attribute name="CharacterSet">2</xsl:attribute>
			<xsl:element name="Tool">
				<xsl:attribute name="Name">VCCLCompilerTool</xsl:attribute>
				<xsl:attribute name="Optimization">0</xsl:attribute>
				<xsl:attribute name="AdditionalIncludeDirectories">&quot;$(WMATHOME_DOS)/TgtGen/WmHeader&quot;;&quot;$(WMATHOME_DOS)/TgtGen/Adl/Headers&quot;<xsl:for-each select="//IncludePath/IncPath">;&quot;<xsl:value-of select='.'/>&quot;</xsl:for-each><xsl:for-each select="//Addons/UseAddon">;&quot;$(WMLIBHOME)/<xsl:value-of select='.'/>/inc&quot;</xsl:for-each></xsl:attribute>
				<xsl:attribute name="PreprocessorDefinitions">WIN32;NDEBUG;<xsl:if test="//Project/@Type ='bin'">_WINDOWS;_USRDLL;</xsl:if><xsl:if test="//Project/@Type ='lib'">_LIB;</xsl:if>__REMOTETASKS__<xsl:for-each select="//Flags/Flag">;<xsl:value-of select='.'/></xsl:for-each></xsl:attribute>
				<xsl:attribute name="RuntimeLibrary">
					<xsl:if test="//Project/@Type ='bin'">0</xsl:if>
					<xsl:if test="//Project/@Type ='lib'">4</xsl:if>
				</xsl:attribute>
				<xsl:attribute name="UsePrecompiledHeader">0</xsl:attribute>
				<xsl:attribute name="WarningLevel">3</xsl:attribute>
				<xsl:attribute name="Detect64BitPortabilityProblems">TRUE</xsl:attribute>
				<xsl:attribute name="DebugInformationFormat">3</xsl:attribute>
			</xsl:element>
			<Tool
				Name="VCCustomBuildTool"/>
			<xsl:if test="//Project/@Type ='bin'">
				<xsl:element name="Tool">
					<xsl:attribute name="Name">VCLinkerTool</xsl:attribute>
					<xsl:attribute name="AdditionalDependencies">{LibList} <xsl:if test="//Project/@OldTaskInterface ='ON'">$(WMATHOME_DOS)/TgtGen/Library/rte_oldtaskitf.obj</xsl:if> <xsl:for-each select="//Objects/ObjFile"><xsl:if test="./@type = 'prefixed'"><xsl:variable name="FileName" select='.'/><xsl:variable name="FileRef" select='./@ref'/><xsl:for-each select="//ObjectPath/ObjPath"><xsl:if test="./@ref = $FileRef"> <xsl:value-of select='.'/>\rte_<xsl:value-of select='$FileName'/>.obj</xsl:if></xsl:for-each></xsl:if></xsl:for-each> {ADDONLIB}</xsl:attribute>
					<xsl:attribute name="OutputFile">$(OutDir)/<xsl:value-of select='//Name'/>_rte.dll</xsl:attribute>
					<xsl:attribute name="LinkIncremental">1</xsl:attribute>
					<xsl:attribute name="IgnoreDefaultLibraryNames">LIBCMTD.lib</xsl:attribute>
					<xsl:attribute name="ForceSymbolReferences">_opecCustomerTaskInit</xsl:attribute>
					<xsl:attribute name="GenerateDebugInformation">TRUE</xsl:attribute>
					<xsl:attribute name="ProgramDatabaseFile">$(OutDir)/<xsl:value-of select='//Name'/>_rte.pdb</xsl:attribute>
					<xsl:attribute name="SubSystem">2</xsl:attribute>
					<xsl:attribute name="OptimizeReferences">2</xsl:attribute>
					<xsl:attribute name="EnableCOMDATFolding">2</xsl:attribute>
					<xsl:attribute name="ImportLibrary">$(OutDir)/<xsl:value-of select='//Name'/>_rte.lib</xsl:attribute>
					<xsl:attribute name="TargetMachine">1</xsl:attribute>
				</xsl:element>
			</xsl:if>
			<xsl:if test="//Project/@Type ='lib'">
				<xsl:element name="Tool">
					<xsl:attribute name="Name">VCLibrarianTool</xsl:attribute>
					<xsl:attribute name="OutputFile">$(OutDir)/<xsl:value-of select='//Name'/>_rte.lib</xsl:attribute>
				</xsl:element>
			</xsl:if>
			<Tool
				Name="VCMIDLTool"/>
			<xsl:if test="//Project/@Type ='bin'">
				<xsl:element name="Tool">
					<xsl:attribute name="Name">VCPostBuildEventTool</xsl:attribute>
					<xsl:attribute name="CommandLine">%WMATHOME_DOS%\TgtGen\WmGen\wmlauncher.bat wmpostbuild.sh {OutPath}/Release <xsl:value-of select='//Name'/>_rte</xsl:attribute>
				</xsl:element>
			</xsl:if>
			<Tool
				Name="VCPreBuildEventTool"/>
			<Tool
				Name="VCPreLinkEventTool"/>
			<Tool
				Name="VCResourceCompilerTool"/>
			<Tool
				Name="VCWebServiceProxyGeneratorTool"/>
			<Tool
				Name="VCXMLDataGeneratorTool"/>
			<xsl:if test="//Project/@Type ='bin'">
				<Tool
					Name="VCWebDeploymentTool"/>
			</xsl:if>
			<Tool
				Name="VCManagedWrapperGeneratorTool"/>
			<Tool
				Name="VCAuxiliaryManagedWrapperGeneratorTool"/>
		</xsl:element>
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
