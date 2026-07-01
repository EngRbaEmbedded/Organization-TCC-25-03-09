<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform" version="1.0">
<xsl:output method="text" />

<xsl:template match="/">

<xsl:for-each select="//Project">#------------------------------------------------------------------------------
#   Include this file only one time
#------------------------------------------------------------------------------
ifndef MAKEFILE_INCLUDED
MAKEFILE_INCLUDED = YES

#------------------------------------------------------------------------------
#   Library module (lib) or Binary module (bin)
#------------------------------------------------------------------------------
PROCESS = <xsl:value-of select='./@Type'/>

#------------------------------------------------------------------------------
#   Set the used Api for Open-AT : ADL or OAT (standard Open-AT API)
#------------------------------------------------------------------------------
API = <xsl:value-of select='./@API'/>

#------------------------------------------------------------------------------
#   Product type to build debug file
#------------------------------------------------------------------------------
PRODUCT_TYPE = <xsl:value-of select='./@ProductType'/>

#------------------------------------------------------------------------------
#   Use the old task interface (ON/OFF)
#------------------------------------------------------------------------------
USE_OLD_TASK_INTERFACE = <xsl:value-of select='./@OldTaskInterface'/>

#------------------------------------------------------------------------------
#   Set GCC Call Stack factor (to increase Call Stack size automatically for GCC compiler)
#------------------------------------------------------------------------------
GCC_STACK_SIZE_FACTOR = <xsl:value-of select='./@GccStackSizeFactor'/>
</xsl:for-each>

#------------------------------------------------------------------------------
#   List of source files of the library or executable to generate
#------------------------------------------------------------------------------
<xsl:for-each select="//Sources">SRC_C_LIST =  \
<xsl:for-each select="//Sources/SrcFile"><xsl:value-of select='.'/> \
</xsl:for-each></xsl:for-each>

#------------------------------------------------------------------------------
#   List of objects real names to use for making binary file
#------------------------------------------------------------------------------
<xsl:for-each select="//Objects">EXTERNAL_OBJ_LIST =  \
<xsl:for-each select="//Objects/ObjFile"><xsl:if test="./@type = 'real'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
#------------------------------------------------------------------------------
#   List of objects prefixed names to use for making binary file
#------------------------------------------------------------------------------
PREFIXED_OBJ_LIST =  \
<xsl:for-each select="//Objects/ObjFile"><xsl:if test="./@type = 'prefixed'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
</xsl:for-each>

#------------------------------------------------------------------------------
#   List of libraries real names to use for making binary file
#------------------------------------------------------------------------------
<xsl:for-each select="//Libraries">EXTERNAL_LIB_LIST =  \
<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'real'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
#------------------------------------------------------------------------------
#   List of libraries prefixed names to use for making binary file
#------------------------------------------------------------------------------
PREFIXED_LIB_LIST =  \
<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
</xsl:for-each>

#------------------------------------------------------------------------------
#   Add-on used library list (as TCP/IP library, for example)
#------------------------------------------------------------------------------
<xsl:for-each select="//Addons">OTHER_LIB_LIST =  \
<xsl:for-each select="//Addons/UseAddon"><xsl:value-of select='.'/> \
</xsl:for-each>
</xsl:for-each>

#------------------------------------------------------------------------------
#   Compilation flags
#------------------------------------------------------------------------------
<xsl:for-each select="//Flags">PP_OPT_COMMON =  \
<xsl:for-each select="//Flags/Flag"><xsl:value-of select='.'/> \
</xsl:for-each>
</xsl:for-each>

#------------------------------------------------------------------------------
#   Path for code C files
#------------------------------------------------------------------------------
<xsl:for-each select="//SourcePath">PATH_C = \
<xsl:for-each select="//SourcePath/SrcPath"><xsl:value-of select='.'/> \
</xsl:for-each>
</xsl:for-each>

#------------------------------------------------------------------------------
#   Path for include C files
#------------------------------------------------------------------------------
<xsl:for-each select="//IncludePath">PATH_H = \
<xsl:for-each select="//IncludePath/IncPath"><xsl:value-of select='.'/> \
</xsl:for-each>
</xsl:for-each>

#------------------------------------------------------------------------------
#   Absolute paths for Object files
#------------------------------------------------------------------------------
<xsl:for-each select="//ObjectPath">PATH_EXT_OBJ = \
<xsl:for-each select="//ObjectPath/ObjPath"><xsl:if test="./@type = 'absolute'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
#------------------------------------------------------------------------------
#   Root paths for Object files
#------------------------------------------------------------------------------
PATH_ROOT_OBJ = \
<xsl:for-each select="//ObjectPath/ObjPath"><xsl:if test="./@type = 'root'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
</xsl:for-each>

#------------------------------------------------------------------------------
#   Absolute paths for Library files
#------------------------------------------------------------------------------
<xsl:for-each select="//LibraryPath">PATH_EXT_LIB = \
<xsl:for-each select="//LibraryPath/LibPath"><xsl:if test="./@type = 'absolute'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
#------------------------------------------------------------------------------
#   Root paths for Library files
#------------------------------------------------------------------------------
PATH_ROOT_LIB = \
<xsl:for-each select="//LibraryPath/LibPath"><xsl:if test="./@type = 'root'"><xsl:value-of select='.'/> \
</xsl:if></xsl:for-each>
</xsl:for-each>

endif
</xsl:template>

</xsl:stylesheet>
