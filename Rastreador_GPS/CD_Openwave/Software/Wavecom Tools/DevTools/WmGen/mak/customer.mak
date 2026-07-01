# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   customer.mak  $
# *            $Revision:   1.1  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Definition of CUSTOMER sources paths                        *
# *                                                                          *
# *  Changes :                                                               *
# $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\mak\customer.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  28.08.03 | dpo    | 1.1            | * Update for Other Libraries list p
#           |        |                | rocessing                          
# ----------+--------+----------------+-------------------------------------
#  01.07.03 | dpo    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************


#------------------------------------------------------------------------------
#	Path for Wavecom libraries and object
#------------------------------------------------------------------------------

PATH_EXT_OBJ += \
                $(WMATHOME)/TgtGen/Library

PATH_EXT_LIB += \
         		$(WMATHOME)/TgtGen/Library    \
                $(WMATHOME)/TgtGen/Adl/Library

#------------------------------------------------------------------------------
#   Path for code C files
#------------------------------------------------------------------------------
PATH_C += \
         ../src


#------------------------------------------------------------------------------
#   Path for include C files
#------------------------------------------------------------------------------
PATH_H += \
         $(WMATHOME)/TgtGen/WmHeader    \
         $(WMATHOME)/TgtGen/Adl/Headers \
         ../inc                         \
         ../itf

#------------------------------------------------------------------------------
#   Get 3rd part libraries names
#------------------------------------------------------------------------------
ifdef OTHER_LIB_LIST
    ifndef WMLIBHOME
        # Can not find 3rd part libs location
        $(error A 3rd part library is required but the WMLIBHOME variable is not set)
    endif
    
    # Add Library inc path
    PATH_H += $(foreach dir,$(OTHER_LIB_LIST),$(WMLIBHOME)/$(dir)/inc)
endif

#------------------------------------------------------------------------------
#   Set Stack type for zip
#------------------------------------------------------------------------------
STACK_TYPE = Open-AT
