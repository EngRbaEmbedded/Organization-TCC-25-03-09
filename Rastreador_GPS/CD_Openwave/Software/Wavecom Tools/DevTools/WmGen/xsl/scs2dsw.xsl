<xsl:stylesheet xmlns:xsl="http://www.w3.org/1999/XSL/Transform" version="1.0">
<xsl:output method="text" />

<xsl:template match="/">Microsoft Developer Studio Workspace File, Format Version 6.00
# WARNING: DO NOT EDIT OR DELETE THIS WORKSPACE FILE!

###############################################################################

Project: "<xsl:value-of select='//Name'/>"=".\<xsl:value-of select='//Name'/>.dsp" - Package Owner=&lt;4&gt;

Package=&lt;5&gt;
{{{
}}}

Package=&lt;4&gt;
{{{
<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">    Begin Project Dependency
    Project_Dep_Name <xsl:value-of select='.'/>
    End Project Dependency
</xsl:if></xsl:for-each>}}}

###############################################################################

Project: "<xsl:value-of select='//Name'/>_rte"=".\<xsl:value-of select='//Name'/>_rte.dsp" - Package Owner=&lt;4&gt;

Package=&lt;5&gt;
{{{
}}}

Package=&lt;4&gt;
{{{
<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">    Begin Project Dependency
    Project_Dep_Name <xsl:value-of select='.'/>_rte
    End Project Dependency
</xsl:if></xsl:for-each>}}}

<xsl:for-each select="//Libraries/LibFile"><xsl:if test="./@type = 'prefixed'">
<xsl:variable name="FileName" select='.'/><xsl:variable name="FileRef" select='./@ref'/>
<xsl:for-each select="//LibraryPath/LibPath"><xsl:if test="./@ref = $FileRef">###############################################################################

Project: "<xsl:value-of select='$FileName'/>"="<xsl:value-of select='.'/>\<xsl:value-of select='$FileName'/>.dsp" - Package Owner=&lt;4&gt;

Package=&lt;5&gt;
{{{
}}}

Package=&lt;4&gt;
{{{
}}}

###############################################################################

Project: "<xsl:value-of select='$FileName'/>_rte"="<xsl:value-of select='.'/>\\<xsl:value-of select='$FileName'/>_rte.dsp" - Package Owner=&lt;4&gt;

Package=&lt;5&gt;
{{{
}}}

Package=&lt;4&gt;
{{{
}}}

</xsl:if></xsl:for-each></xsl:if></xsl:for-each>
###############################################################################

Global:

Package=&lt;5&gt;
{{{
}}}

Package=&lt;3&gt;
{{{
}}}

###############################################################################

</xsl:template>

</xsl:stylesheet>
