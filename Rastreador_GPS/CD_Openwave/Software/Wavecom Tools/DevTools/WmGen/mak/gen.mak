# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   gen.mak  $
# *            $Revision:   1.5  $
# *--------------------------------------------------------------------------*
# *                                                                          *
# *  Changes :                                                               *
# $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\mak\gen.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  05.10.04 | DPO    | 1.5            | *   Resolution for 26372: Unknown A
#           |        |                | RMCONF variable on current ARM comp
#           |        |                | ilers                              
# ----------+--------+----------------+-------------------------------------
#  30.07.04 | DPO    | 1.4            | * Default GCC stack size factor is 
#           |        |                | only for ADL                       
# ----------+--------+----------------+-------------------------------------
#  13.07.04 | DPO    | 1.3            | *   Resolution for 24053: Applicati
#           |        |                | on ADL compile with gcc reset modul
#           |        |                | e and set RTK backtrace            
# ----------+--------+----------------+-------------------------------------
#  05.05.04 | DPO    | 1.2            | *   Resolution for 21279: Call stac
#           |        |                | ks too small for GCC compiler      
# ----------+--------+----------------+-------------------------------------
#  07.07.03 | dpo    | 1.1            | * Makefiles update                 
# ----------+--------+----------------+-------------------------------------
#  01.07.03 | dpo    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

.SILENT :

#------------------------------------------------------------------------------
#   Set OS_TYPE
#------------------------------------------------------------------------------
OS_SGT = cygwin

ifeq ($(findstring CYGWIN,$(shell uname)),CYGWIN)
    OS_TYPE = cygwin
else
    OS_TYPE = linux
endif

#------------------------------------------------------------------------------
#   Check environment vars
#------------------------------------------------------------------------------
ifeq ($(COMPILER),onecat12)
    ifndef ARMDLL
        $(error The ARMDLL environment variable is not set.)
    endif
else
    ifeq ($(COMPILER),gcc_arm)
        ifndef WMGCCHOME
            $(error The WMGCCHOME environment variable is not set.)
        endif
    endif
endif

#------------------------------------------------------------------------------
#   Check environment vars
#------------------------------------------------------------------------------
ifndef WMATHOME
    $(error The WMATHOME environment variable is not set.)
endif
ifeq ($(OS_TYPE),cygwin)
    ifndef WMATHOME_DOS
        $(error The WMATHOME_DOS environment variable is not set.)
    endif
endif

#------------------------------------------------------------------------------
#   Description of some variables owned by the library
#------------------------------------------------------------------------------
# Library/Binary module name
ifneq ($(USE_TARGET_FILE),OFF)
    include ../mak/$(TARGET).mak
endif

# product / customer
TYPE = customer

#------------------------------------------------------------------------------
# TYPE of TMT (ex-MOKA) workspace (*.wks)
# gsm / gprs
#------------------------------------------------------------------------------
TMT_TYPE = gprs

#------------------------------------------------------------------------------
# Source PreProcess filter, for GCC only
#------------------------------------------------------------------------------
ifeq ($(COMPILER),gcc_arm)
    # GCC compiler
    
    ifeq ($(API),ADL)
        ifndef GCC_STACK_SIZE_FACTOR
            # Default for ADL : GCC stack factor is 2
            GCC_STACK_SIZE_FACTOR = 2
        endif
    endif
    
    ifdef GCC_STACK_SIZE_FACTOR
        # Update filter
        FILTRE1 = wmgccstackfactor.awk $(GCC_STACK_SIZE_FACTOR)
    endif
endif

#------------------------------------------------------------------------------
#   DO NOT MODIFY THIS SECTION
#------------------------------------------------------------------------------
#   Resource files for the generation of the library
#------------------------------------------------------------------------------
ifeq ($(MAKEFILE),)
    include $(SGT_DIR)/mak/makegen.mak
else
    include $(SGT_DIR)/mak/$(MAKEFILE)
endif
