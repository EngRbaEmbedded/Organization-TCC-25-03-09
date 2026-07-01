# 
#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $JustDate$
# 

# ****************************************************************************
# *  File    : $Workfile:   options.mak  $
# *            $Revision:   1.13  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Description of compiler options                             *
# *                                                                          *
# *  Changes :                                                               *
# $LogWavecom: U:\projet\mmi\pvcsarch\archives\open-at\DEVTOOLS\mak\options.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  17.11.04 | DPO    | 1.13           | *   Resolution for 26820: Debug / R
#           |        |                | elease target configuration to be s
#           |        |                | upported by wmmake script          
# ----------+--------+----------------+-------------------------------------
#  05.10.04 | DPO    | 1.12           | *   Resolution for 26372: Unknown A
#           |        |                | RMCONF variable on current ARM comp
#           |        |                | ilers                              
# ----------+--------+----------------+-------------------------------------
#  03.09.04 | DPO    | 1.11           | *   Resolution for 15521:  Floating
#           |        |                |  point problem on OPEN AT 2        
# ----------+--------+----------------+-------------------------------------
#  11.05.04 | DPO    | 1.10           | * opec_asm.o auto-extraction for GC
#           |        |                | C compiler                         
# ----------+--------+----------------+-------------------------------------
#  27.04.04 | DPO    | 1.9            | *   Resolution for 21943: TMT works
#           |        |                | pace generation enhancement        
# ----------+--------+----------------+-------------------------------------
#  18.11.03 | dpo    | 1.8            | * Code link address update (for 16/
#           |        |                | 2 memory)                          
# ----------+--------+----------------+-------------------------------------
#  30.10.03 | dpo    | 1.7            | * Code link address update         
# ----------+--------+----------------+-------------------------------------
#  06.10.03 | dpo    | 1.6            | * Protect ARMCONF for spaces       
# ----------+--------+----------------+-------------------------------------
#  11.08.03 | dpo    | 1.5            | * Update for GCC compiler path     
# ----------+--------+----------------+-------------------------------------
#  07.08.03 | dpo    | 1.4            | * Update GCC compiler path         
# ----------+--------+----------------+-------------------------------------
#  30.07.03 | dpo    | 1.3            | * Update for 128K RAM on OneC produ
#           |        |                | cts                                
# ----------+--------+----------------+-------------------------------------
#  24.07.03 | dpo    | 1.2            | * Update for 128K RAM on What produ
#           |        |                | cts                                
# ----------+--------+----------------+-------------------------------------
#  07.07.03 | dpo    | 1.1            | * Makefiles update                 
# ----------+--------+----------------+-------------------------------------
#  01.07.03 | dpo    | 1.0            | Initial revision.                  
# ----------+--------+----------------+-------------------------------------
# ****************************************************************************

#------------------------------------------------------------------------------
#   Determine product memory size
#------------------------------------------------------------------------------	

ifeq ($(MEM),16)
    ROBASE = 0x00180000
    RWBASE = 0x01037800
endif
ifeq ($(MEM),32)
    ROBASE = 0x00210000
    RWBASE = 0x0105F800
endif
ifeq ($(MEM),32W)
    ROBASE = 0x00210000
    RWBASE = 0x0605F800
endif


#------------------------------------------------------------------------------
#   Define WzPacket and GenBin options
#------------------------------------------------------------------------------
PACK_BIN_OPTIONS = -b $(ROBASE)
GENBIN_OPTIONS = -adr $(ROBASE)
ifeq ($(MEM),32W)
    GENBIN_OPTIONS += -header BINARYW20
endif


#------------------------------------------------------------------------------
#   Define options for ads compiler
#------------------------------------------------------------------------------	
ifeq ($(COMPILER),onecat12)
   
    # Set compiler path and license
    COMPILER_DIR = "$(ARMDLL)"
   
    # Define all options for compilation
    C_OPTIONS	+= \
            -apcs /noswstackcheck/interwork  \
            -Ono_data_reorder                \
            -Wbnsu+adefgiklmopvx             \
            -Ecz                             \
            -cpu ARM7TDMI                    \
            -O2

    # ASM
    ASM_OPTIONS +=

    # Warnings
    WARNING_OPTIONS =bnsu+adefgiklmopvx
   
    # Preprocessor (Target only)
    PP_OPT_TARGET +=

    # Linker options file name
    ifeq ($(OS_TYPE),cygwin)
        COMPILER_LINK_OPT = "$(WMATHOME_DOS)\TgtGen\WmGen\mak\$(COMPILER)_link.opt"
    else
        COMPILER_LINK_OPT = $(WMATHOME)/TgtGen/WmGen/mak/$(COMPILER)_link.opt
    endif
    
    # Define all options for link
    LINK_PROLIB = $(LINK_GEN) -ro $(ROBASE) -rw-base $(RWBASE) \
                  -via $(COMPILER_LINK_OPT) \
                  -via $(TARGET)_link.tmp -o $(TARGET).axf \
                  -list m -symdefs s -errors $(TARGET)_err_lnk.tmp

    # Bin conversion
    PROLIB_TO_BIN = $(ELF_TO_BIN) $(TARGET).axf -bin -output $(TARGET).bin

endif


#------------------------------------------------------------------------------
#   Define options for gcc compiler
#------------------------------------------------------------------------------
ifeq ($(COMPILER),gcc_arm)

    # Define compiler path
    COMPILER_DIR = $(WMGCCHOME)/bin
    
    # Define target options
    PP_OPT_TARGET += \
            __arm \
            __GNU_GCC__
    
    # Define C options
    C_OPTIONS = \
            -Os \
            -O2 \
            -fshort-enums \
            -nostartfiles \
            -mapcs \
            -mthumb \
            -mthumb-interwork \
            -mno-apcs-stack-check \
            -msoft-float \
            -mcpu=arm7tdmi \
            -march=armv4t \
            -fomit-frame-pointer \
            -ggdb3

    # Define ASM options
    ASM_OPTIONS = $(C_OPTIONS)

    # Define warning options
    WARNING_OPTIONS = \
            parantheses \
            return-type \
            unused
    
    # Define the link script
    LINK_SCRIPT = "$(WMATHOME)/TgtGen/WmGen/mak/openatlinkscript_$(MEM)"
    
    # Define all options for link
    LINK_PROLIB = $(LINK_GEN) $(C_OPTIONS) \
                  -Wl,--script,$(LINK_SCRIPT),-v,--print-map,--nmagic,--verbose,--trace,-Map,m \
                  -o $(TARGET).elf \
                  opec_asm.o \
                  $(EXTERNAL_OBJ_LIST) \
                  $(OBJ_LIST) \
                  -Wl,-\( $(EXTERNAL_LIB_LIST) -Wl,-\) \
                  > $(TARGET)_log_lnk.tmp 2> $(TARGET)_err_lnk.tmp ; \
                  $(WMGCCHOME)/bin/arm-elf-nm $(TARGET).elf > s

    # Bin conversion
    PROLIB_TO_BIN = $(ELF_TO_BIN) $(TARGET)

endif


#------------------------------------------------------------------------------
#   Define Preprocessor options (all)
#------------------------------------------------------------------------------
PP_OPT_COMMON +=                     \
    NG_CPU_ARM                       \
    NG_LITTLE_ENDIAN                 \
    NG_COMP_JS                       \
    NG_CODE_ARM

# Add debug flags specified by wmmake...
ifdef WM_DEBUG_PP_OPTIONS

    PP_OPT_COMMON += $(WM_DEBUG_PP_OPTIONS)

endif
