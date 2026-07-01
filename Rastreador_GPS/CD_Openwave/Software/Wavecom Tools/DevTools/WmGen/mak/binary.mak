# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   binary.mak  $
# *            $Revision:   1.12  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Description of the library / binary to generate             *
# *                                                                          *
# *  Notes   :   to launch the compilation of the current library,           *
# *              type from output directory :                                *
# *                   make -f ../gen.mak TARGET=<target>                     *
# *                                                                          *
# *  Changes :                                                               *
# *   $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\mak\binary.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  08.06.04 | DPO    | 1.12           | *   Resolution for 22836: Tools upd
#           |        |                | ate                                
# ----------+--------+----------------+-------------------------------------
#  11.05.04 | DPO    | 1.11           | * opec_asm.o auto-extraction for GC
#           |        |                | C compiler                         
# ----------+--------+----------------+-------------------------------------
#  27.04.04 | DPO    | 1.10           | *   Resolution for 21943: TMT works
#           |        |                | pace generation enhancement        
# ----------+--------+----------------+-------------------------------------
#  26.03.04 | DPO    | 1.9            | * Search for arm_ prefixed librarie
#           |        |                | s                                  
# ----------+--------+----------------+-------------------------------------
#  21.11.03 | dpo    | 1.8            | * Now use either Open-AT or ADL lib
#           |        |                | rary on link                       
# ----------+--------+----------------+-------------------------------------
#  24.09.03 | dpo    | 1.7            | * Syntax Update                    
# ----------+--------+----------------+-------------------------------------
#  15.09.03 | dpo    | 1.6            | * Old task interface compatibility 
#           |        |                | option                             
# ----------+--------+----------------+-------------------------------------
#  28.08.03 | dpo    | 1.5            | * Update for Other Libraries list p
#           |        |                | rocessing                          
# ----------+--------+----------------+-------------------------------------
#  19.08.03 | dpo    | 1.4            | * Update for RTE files generation w
#           |        |                | ith vc7                            
# ----------+--------+----------------+-------------------------------------
#  05.08.03 | dpo    | 1.3            | * Update for backtraces generation 
# ----------+--------+----------------+-------------------------------------
#  08.07.03 | dpo    | 1.2            | * Update for VC6 compiler          
# ----------+--------+----------------+-------------------------------------
#  07.07.03 | dpo    | 1.1            | * Makefiles update                 
# ----------+--------+----------------+-------------------------------------
#  01.07.03 | dpo    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

#------------------------------------------------------------------------------
#   Double inclusion protection
#------------------------------------------------------------------------------
ifndef BINARY_MAK_INCLUDED
BINARY_MAK_INCLUDED = YES

#------------------------------------------------------------------------------
#	Check API type
#------------------------------------------------------------------------------
ifneq ($(API),ADL)
    ifneq ($(API),OAT)
        $(error The used API (API parameter) is not correctly defined)
    endif
endif

#------------------------------------------------------------------------------
#   Check memory size
#------------------------------------------------------------------------------
ifneq ($(MEM),16)
    ifneq ($(MEM),32)
        ifneq ($(MEM),32W)
            $(error The target memory size (MEM parameter) is not correctly defined)
        endif
    endif
endif

#------------------------------------------------------------------------------
#	Get compiler prefix
#------------------------------------------------------------------------------
ifeq ($(COMPILER),onecat12)
    COMPILER_NAME = a[rd][ms]
endif
ifeq ($(COMPILER),gcc_arm)
    COMPILER_NAME = gcc
endif
ifeq ($(COMPILER),vc6)
    COMPILER_NAME = vc6
endif
ifeq ($(COMPILER),vc7)
    COMPILER_NAME = vc7
endif
COMPILER_PREFIX = $(COMPILER_NAME)_

#------------------------------------------------------------------------------
#	Get Open-AT libraries names
#------------------------------------------------------------------------------
ifeq ($(API),ADL)
    THELIBPATH = $(WMATHOME)/TgtGen/Adl/Library
    THELIBNAME = $(shell find $(THELIBPATH)/$(COMPILER_PREFIX)wmadl*.lib 2> /dev/null | sed -e "s/\(.*\)\(\/\)\(.*\)/\3/")
else
    THELIBPATH = $(WMATHOME)/TgtGen/Library
    THELIBNAME = $(shell find $(THELIBPATH)/$(COMPILER_PREFIX)wmopenat*.lib 2> /dev/null | sed -e "s/\(.*\)\(\/\)\(.*\)/\3/")
endif

#------------------------------------------------------------------------------
#   Extract opec_asm.o for GCC
#------------------------------------------------------------------------------
ifeq ($(COMPILER),gcc_arm)
    EXTRACT_OBJ_RES = $(shell if [ ! -f opec_asm.o ]; then $(WMGCCHOME)/bin/arm-elf-ar -x $(THELIBPATH)/$(THELIBNAME) opec_asm.o; fi)
    
    # To evaluate the shell command
    ifeq ($(EXTRACT_OBJ_RES),)
    endif
endif

#------------------------------------------------------------------------------
#   Update prefixed object list
#------------------------------------------------------------------------------
ifdef PREFIXED_OBJ_LIST
    # Add prefixed object name
    EXTERNAL_OBJ_LIST += $(foreach obj,$(PREFIXED_OBJ_LIST),$(COMPILER_PREFIX)$(obj).o)
endif

#------------------------------------------------------------------------------
#   Update prefixed library list
#------------------------------------------------------------------------------
ifdef PREFIXED_LIB_LIST
    # Add prefixed library name
    EXTERNAL_LIB_LIST += $(foreach lib,$(PREFIXED_LIB_LIST),$(COMPILER_PREFIX)$(lib).lib)
endif

#------------------------------------------------------------------------------
#   Update Root Paths library and object files
#------------------------------------------------------------------------------

ifdef PATH_ROOT_OBJ
    # Add root object path
    PATH_EXT_OBJ += $(foreach obj,$(PATH_ROOT_OBJ),$(obj)/$(COMPILER_NAME)/out)
endif

ifdef PATH_ROOT_LIB
    # Add root Library path
    PATH_EXT_LIB += $(foreach lib,$(PATH_ROOT_LIB),$(lib)/$(COMPILER_NAME)/out)
endif

#------------------------------------------------------------------------------
#   Check for old task interface
#------------------------------------------------------------------------------
ifeq ($(USE_OLD_TASK_INTERFACE),ON)
    # Old-style interface, link with oldtaskitf.o
    EXTERNAL_OBJ_LIST += $(COMPILER_PREFIX)oldtaskitf.o
endif

#------------------------------------------------------------------------------
#   Get 3rd part libraries names
#------------------------------------------------------------------------------
ifdef OTHER_LIB_LIST
    ifndef WMLIBHOME
        # Can not find 3rd part libs location
        $(error A 3rd part library is required but the WMLIBHOME variable is not set)
    endif
    
    # Add Library path
    PATH_EXT_LIB += $(foreach dir,$(OTHER_LIB_LIST),$(WMLIBHOME)/$(dir))
    
    # Add Library name
    EXTERNAL_LIB_LIST += $(foreach dir,$(OTHER_LIB_LIST),$(notdir $(wildcard $(WMLIBHOME)/$(dir)/$(COMPILER_PREFIX)*.lib)))
endif

#------------------------------------------------------------------------------
#	List of libraries to use for making binary file
#------------------------------------------------------------------------------
EXTERNAL_LIB_LIST += $(THELIBNAME)

#------------------------------------------------------------------------------
#	List of files to copy to output directory
#------------------------------------------------------------------------------
ifdef PRODUCT_TYPE
    PATH_COPY = \
        "$(WMATHOME)/Wavecom Core Software/$(PRODUCT_TYPE)"

    FILES_TO_COPY = \
	    gen.backtraces64k.axf\
	    gen.s64k
endif

endif

