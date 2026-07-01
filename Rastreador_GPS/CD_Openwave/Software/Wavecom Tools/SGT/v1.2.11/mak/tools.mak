#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:45:54  $
# 

# ****************************************************************************
# *  File    : $Workfile:   tools.mak  $       $Revision:   1.29  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Description of the different tools used by the chain        *
# *                                                                          *
# *  Contents:   Ressources for Dos / Linux platform                         *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                 *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\tools.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.29           | Define Compiler keyword for RVCT 2.
#           |        |                | 0                                  
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.28           | Manage CPP extension files as C fil
#           |        |                | es.  Improve informations about the
#           |        |                |  current compiler at the end of gen
#           |        |                | eration. Swap PATH_H and CSN_OUT va
#           |        |                | riables path for CSN files manageme
#           |        |                | nt : PATH_H has now priority. New k
#           |        |                | eyword for the compiler process : a
#           |        |                | ds12_b848 and ads12tb848           
# ----------+--------+----------------+-------------------------------------
#  14.01.04 | gde    | 1.27           | rename MODE_THUMB variable to CONVE
#           |        |                | RT_SYMBOL remove -nostdinc from DEP
#           |        |                | _OPTIONS for dependencies process u
#           |        |                | pdate CPPFLAGS for dependencies pro
#           |        |                | cess                               
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.26           | Add 'dune' key for UMTS and add scr
#           |        |                | ipt definiton for binary info recov
#           |        |                | ery : GET_INFO_FILE_CMD            
# ----------+--------+----------------+-------------------------------------
#  05.11.03 | gde    | 1.25           | Remove RM_PVCS_HEADER variable     
# ----------+--------+----------------+-------------------------------------
#  15.10.03 | gde    | 1.24           | Update CP_LN command for file link 
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.23           | Create hard link instead of copy li
#           |        |                | braries (WAVECOM usage only on Linu
#           |        |                | x server)                          
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.22           | New keyword for the compiler proces
#           |        |                | s : swift_12 and swift_t12         
# ----------+--------+----------------+-------------------------------------
#  11.08.03 | gde    | 1.21           | Update WzPacker from 1.1.0 to 1.1.2
# ----------+--------+----------------+-------------------------------------
#  09.07.03 | gde    | 1.20           | Change G: by U:                    
# ----------+--------+----------------+-------------------------------------
#  04.07.03 | gde    | 1.19           | Move SCE_OPTIONS variable to custom
#           |        |                | er.mak                             
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.18           | Support GCC ARM for Open AT        
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.17           | Add Fastdep support (not active yet
#           |        |                | ) Update wzpacker release          
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.16           | Update addchk release              
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.15           | Add '-p' parameter to the 'install'
#           |        |                |  command Unify 'Crlf' command for C
#           |        |                | YGWIN and LINUX Add a delivery func
#           |        |                | tion                               
# ----------+--------+----------------+-------------------------------------
#  24.01.03 | gde    | 1.14           | Update genbin and gene2p dos releas
#           |        |                | e                                  
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.13           | Support YSC compiler, Genbin and Ge
#           |        |                | ne2p linux mode Support d1c_12 and 
#           |        |                | d1ct12 keyword for dwl.bin generati
#           |        |                | on                                 
# ----------+--------+----------------+-------------------------------------
#  18.12.02 | gde    | 1.12           | Add MANAGE_E2P_CMD variable Update 
#           |        |                | Zip path for Cygwin mode           
# ----------+--------+----------------+-------------------------------------
#  18.12.02 | gde    | 1.11           | Add GCC compiler for PC Update comp
#           |        |                | iler variables                     
# ----------+--------+----------------+-------------------------------------
#  19.11.02 | gde    | 1.10           | Update WzPacker tools for *.WPB fil
#           |        |                | e                                  
# ----------+--------+----------------+-------------------------------------
#  15.11.02 | gde    | 1.9            | Corrects CSN mangement             
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.8            | Update wzpacker path               
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.7            | Add binary archive tool            
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.6            | Update tools paths                 
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.5            | Update PVCS, CSN and ZIP macros    
# ----------+--------+----------------+-------------------------------------
#  26.08.02 | gde    | 1.4            | Modify E2P managing for Open-MMI   
# ----------+--------+----------------+-------------------------------------
#  15.07.02 | gde    | 1.3            | Modify oraganizations of compiler k
#           |        |                | eywords                            
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.2   Jun 14 2002 18:04:42   gde
# Creation of SGT v1.1.1
# 
#    Rev 1.1   Apr 22 2002 19:03:46   gde
# Coeur de SGT. Makefile au standard GNU
# 
#    Rev 1.0   Jan 29 2002 15:22:02   gde
# Initial revision.
# 
# 3     16/07/01 10:49 Gde
# Creation of the new generation chain for the WAVECOM embeded soft
# ****************************************************************************




#---------------------------------------
#	Définition des outils liées à la chaine de generation
#	Tools definition for generation chain
#---------------------------------------

TMT_CSN1_OPTIONS = -g -O -t -c -b

# Dependency tool
ifeq ($(OS_TYPE),$(OS_SGT))
#	DEP_OPTIONS	=
#	MAKE_DEP	= $(SGT_DIR)/tools/$(OS_TYPE)/fastdep
	DEP_OPTIONS	= -w -E -MM -Uunix
	MAKE_DEP	= gcc
else
	DEP_OPTIONS	= -w -E -MM -Uunix
	MAKE_DEP	= gcc
endif

ifeq ($(OS_TYPE),$(OS_SGT))
##### Dos ###################################################

	# Windows simulator for linux (just declare an empty variable for DOS compatibility)
	LINUX2WIN	=

# Define Compiler tools #####################
	# Define Compiler tools for JumpStart 3.3 #####################
ifeq ($(COMPILER),oneca)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armlib -c -o
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=OFF
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=OFF
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "Norcroft  ARM C vsn 4.76 (Advanced RISC Machines SDT 2.11a) [Apr  7 1998]"
endif
	# Define Compiler tools for JumpStart 3.51 #####################
ifeq ($(COMPILER),oneca_35)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armlib -c -o
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "Norcroft  ARM C vsn 4.91 (ARM Ltd SDT2.51) [Build number 128]"
endif
	# Define Compiler tools for JumpStart 3.51 in Thumb mode #######
ifeq ($(COMPILER),onecat35)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armlib -c -o
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for ADS 1.2 ############################
ifeq ($(COMPILER),oneca_12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for ADS 1.2 in Thumb mode ##############
ifeq ($(COMPILER),onecat12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for downloader (d1c) ##############
ifeq ($(COMPILER),d1c_12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for downloader (d1c) in Thumb mode ##############
ifeq ($(COMPILER),d1ct12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for GCC ##############
ifeq ($(COMPILER),gcc)
	AS		= $(COMPILER_DIR)/gcc
	CC		= $(COMPILER_DIR)/gcc
	LIB_GEN		= $(COMPILER_DIR)/ar crs
	LINK_GEN	= $(COMPILER_DIR)/gcc
	ELF_TO_BIN	=
	ELF_COMPLIANT=OFF
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=OFF
	ERR_OPTIONS =
	SUFFIXE_C_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_CPP_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_ASM_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	COMPILER_STRING_VERSION = "GCC Cygwin"
endif
	# Define Compiler tools for GCC/ARM (Thumb mode actived) ##############
ifeq ($(COMPILER),gcc_arm)
	AS		= $(COMPILER_DIR)/arm-elf-gcc
	CC		= $(COMPILER_DIR)/arm-elf-gcc
	LIB_GEN		= $(COMPILER_DIR)/arm-elf-ar crs
	LINK_GEN	= $(COMPILER_DIR)/arm-elf-gcc
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS =
	SUFFIXE_C_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_CPP_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_ASM_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	COMPILER_STRING_VERSION = "GCC ARM"
endif
	# Define Compiler tools for WHAT chipset and ADS 1.2 in Thumb mode ##############
ifeq ($(COMPILER),what)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for SWIFT chipset and ADS 1.2 ##############
ifeq ($(COMPILER),swift_12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for SWIFT chipset and ADS 1.2 in Thumb mode ##############
ifeq ($(COMPILER),swift_t12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for DUNE chipset and ADS 1.2 ############################
ifeq ($(COMPILER),dune)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for ADS 1.2 (build 848) ############################
ifeq ($(COMPILER),ads12_b848)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 848]"
endif
	# Define Compiler tools for ADS 1.2 (build 848) in Thumb mode ##############
ifeq ($(COMPILER),ads12t_b848)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 848]"
endif
	# Define Compiler tools for RVCT 2.0 ##############
ifeq ($(COMPILER),rvct20)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM/Thumb C/C++ Compiler, RVCT2.0.1 [Build 277]"
endif


# End Compiler tools definition #############
	
	# Tools configuration
	TOOLS_DIR	= $(SGT_DIR)/tools/$(OS_TYPE)
	ADDCHK		= $(TOOLS_DIR)/addchk.exe
	GROW64K		= $(TOOLS_DIR)/Grow64k.exe
	GENE2P		= $(TOOLS_DIR)/gene2p.exe
	GENBIN		= $(TOOLS_DIR)/genbin.exe
	GPP		= $(TOOLS_DIR)/gpp.exe
	ELF_TO_BACKTRACE = $(TOOLS_DIR)/AXFshrinker.exe
	PACK_BIN	= $(TOOLS_DIR)/wzpacker.exe
	SCE_COMPILER	= ysc.exe

	# CSN1 configuration
	# for TMT
	PATH_CSN_COMPILER_FOR_TMT = $(TOOLS_DIR)/csn1/v310e/Light
	TMT_CSN1_TOOL = $(PATH_CSN_COMPILER_FOR_TMT)/Bin/Ycsn.exe
	TMT_CSN1_PATH = `echo "$(PATH_CSN_COMPILER_FOR_TMT)" | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed | $(SED) $(SGT_DIR)/cmd/ux2dos.sed`
	TMT_CSN1_CMD=export CSN1PATH=$(TMT_CSN1_PATH);\$(TMT_CSN1_TOOL) $(TMT_CSN1_OPTIONS)

	# CSN1 configuration
	# for C files generation (cf also product.mak)
	CSN1_PATH = `echo "$(PATH_CSN_COMPILER)" | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed | $(SED) $(SGT_DIR)/cmd/ux2dos.sed`
	CSN1_CMD=export CSN1PATH=$(CSN1_PATH);\$(CSN1_TOOL) $(CSN1_OPTIONS)

	# Miscellaneous
	ZIP_TOOL	=$(SGT_DIR)/tools/$(OS_TYPE)/zip/infozip2.3/zip.exe
	CRLF 		=$(SGT_DIR)/tools/$(OS_TYPE)/crlf.exe
	MSDEV_TOOL	="/cygdrive/c/Program Files/Microsoft Visual Studio/Common/MSDev98/Bin/msdev"

else
##### Linux #################################################

	# Windows simulator for linux
	LINUX2WIN	= wine --debugmsg -ttydrv,-graphics,fixme-all --

# Define Compiler tools #####################
	# Define Compiler tools for JumpStart 3.3 #####################
ifeq ($(COMPILER),oneca)
	AS		= $(LINUX2WIN) $(COMPILER_DIR)/armasm
	CC		= $(LINUX2WIN) $(COMPILER_DIR)/armcc
	LIB_GEN		= $(LINUX2WIN) $(COMPILER_DIR)/armlib -c -o
	LINK_GEN	= $(LINUX2WIN) $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(LINUX2WIN) $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=OFF
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=OFF
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "Norcroft  ARM C vsn 4.76 (Advanced RISC Machines SDT 2.11a) [Apr  7 1998]"
endif
	# Define Compiler tools for JumpStart 3.51 #####################
ifeq ($(COMPILER),oneca_35)
	AS		= $(LINUX2WIN) $(COMPILER_DIR)/armasm
	CC		= $(LINUX2WIN) $(COMPILER_DIR)/armcc
	LIB_GEN		= $(LINUX2WIN) $(COMPILER_DIR)/armlib -c -o
	LINK_GEN	= $(LINUX2WIN) $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(LINUX2WIN) $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "Norcroft  ARM C vsn 4.91 (ARM Ltd SDT2.51) [Build number 128]"
endif
	# Define Compiler tools for JumpStart 3.51 in Thumb mode #######
ifeq ($(COMPILER),onecat35)
	AS		= $(LINUX2WIN) $(COMPILER_DIR)/armasm
	CC		= $(LINUX2WIN) $(COMPILER_DIR)/tcc
	LIB_GEN		= $(LINUX2WIN) $(COMPILER_DIR)/armlib -c -o
	LINK_GEN	= $(LINUX2WIN) $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(LINUX2WIN) $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for ADS 1.2 ############################
ifeq ($(COMPILER),oneca_12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for ADS 1.2 in Thumb mode ##############
ifeq ($(COMPILER),onecat12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for downloader (d1c) ##############
ifeq ($(COMPILER),d1c_12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for downloader (d1c) in Thumb mode ##############
ifeq ($(COMPILER),d1ct12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for GCC ##############
ifeq ($(COMPILER),gcc)
	AS		= $(COMPILER_DIR)/gcc
	CC		= $(COMPILER_DIR)/gcc
	LIB_GEN		= $(COMPILER_DIR)/ar crs
	LINK_GEN	= $(COMPILER_DIR)/gcc
	ELF_TO_BIN	=
	ELF_COMPLIANT=OFF
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=OFF
	ERR_OPTIONS =
	SUFFIXE_C_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_CPP_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_ASM_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	COMPILER_STRING_VERSION = "GCC Linux"
endif
	# Define Compiler tools for GCC/ARM (Thumb mode actived) ##############
ifeq ($(COMPILER),gcc_arm)
	AS		= $(COMPILER_DIR)/arm-elf-gcc
	CC		= $(COMPILER_DIR)/arm-elf-gcc
	LIB_GEN		= $(COMPILER_DIR)/arm-elf-ar crs
	LINK_GEN	= $(COMPILER_DIR)/arm-elf-gcc
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=OFF
	CONVERT_SYMBOL=ON
	ERR_OPTIONS =
	SUFFIXE_C_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_CPP_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	SUFFIXE_ASM_OPTIONS = $< -c > $(TMP_STATUS_FILE)
	COMPILER_STRING_VERSION = "GCC ARM"
endif
	# Define Compiler tools for WHAT chipset and ADS 1.2 in Thumb mode ##############
ifeq ($(COMPILER),what)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for SWIFT chipset and ADS 1.2 ##############
ifeq ($(COMPILER),swift_12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for SWIFT chipset and ADS 1.2 in Thumb mode ##############
ifeq ($(COMPILER),swift_t12)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for DUNE chipset and ADS 1.2 ############################
ifeq ($(COMPILER),dune)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 837]"
endif
	# Define Compiler tools for ADS 1.2 (build 848) ############################
ifeq ($(COMPILER),ads12_b848)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 848]"
endif
	# Define Compiler tools for ADS 1.2 (build 848) in Thumb mode ##############
ifeq ($(COMPILER),ads12t_b848)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/tcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM C Compiler, ADS1.2 [Build 848]"
endif
	# Define Compiler tools for RVCT 2.0 ##############
ifeq ($(COMPILER),rvct20)
	AS		= $(COMPILER_DIR)/armasm
	CC		= $(COMPILER_DIR)/armcc
	LIB_GEN		= $(COMPILER_DIR)/armar -create
	LINK_GEN	= $(COMPILER_DIR)/armlink
	ELF_TO_BIN	= $(COMPILER_DIR)/fromelf
	ELF_COMPLIANT=ON
	MAKE_BACKTRACE_FILE=ON
	CONVERT_SYMBOL=ON
	ERR_OPTIONS = -errors $(TMP_STATUS_FILE)
	SUFFIXE_C_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.c=.o)
	SUFFIXE_CPP_OPTIONS = $(ERR_OPTIONS) -c $< -o $(@:.cpp=.o)
	SUFFIXE_ASM_OPTIONS = $< $(ERR_OPTIONS) -o $(@:.asm=.o)
	COMPILER_STRING_VERSION = "ARM/Thumb C/C++ Compiler, RVCT2.0.1 [Build 277]"
endif


# End Compiler tools definition #############

	# Tools configuration
	TOOLS_DIR	= $(SGT_DIR)/tools/$(OS_TYPE)
	ADDCHK		= $(TOOLS_DIR)/addchk
	GROW64K		= $(TOOLS_DIR)/grow64k
	GENE2P		= $(TOOLS_DIR)/gene2p
	GENBIN		= $(TOOLS_DIR)/genbin
	GPP		= $(TOOLS_DIR)/gpp
	ELF_TO_BACKTRACE = $(TOOLS_DIR)/AXFshrinker
	PACK_BIN	= $(TOOLS_DIR)/wzpacker
	SCE_COMPILER	= ysc

	# CSN1 configuration
	# for TMT
	PATH_CSN_COMPILER_FOR_TMT = $(TOOLS_DIR)/csn1/v310e/Linux
	TMT_CSN1_TOOL = $(PATH_CSN_COMPILER_FOR_TMT)/bin/ycsn
	TMT_CSN1_PATH = $(PATH_CSN_COMPILER_FOR_TMT)
	TMT_CSN1_CMD=export CSN1PATH=$(TMT_CSN1_PATH);\$(TMT_CSN1_TOOL) $(TMT_CSN1_OPTIONS)

	# CSN1 configuration
	# for C files generation (cf also product.mak)
	CSN1_PATH = $(PATH_CSN_COMPILER)
	CSN1_CMD=export CSN1PATH=$(CSN1_PATH);\$(CSN1_TOOL) $(CSN1_OPTIONS)
	
	# Miscellaneous
	ZIP_TOOL	=/usr/local/bin/zip
	CRLF		=crlf
	MSDEV_TOOL	=$(LINUX2WIN) ""

endif

# Internal SGT script
	GET_INFO_FILE_CMD =$(SGT_DIR)/script/_get_file_info
	ZIP_CMD           =$(SGT_DIR)/script/_zip_tmt
	PVCS_CMD          =$(SGT_DIR)/script/_pvcs_get
	PCLI_CMD          =$(SGT_DIR)/script/get_files.pcli
	MANAGE_E2P_CMD    =$(SGT_DIR)/script/_manage_e2p_files
	DELIVERY_CMD      =$(SGT_DIR)/script/_copy_files
	UPDATE_CMD        =$(SGT_DIR)/script/_update_path $(STATUS_FILE)

ifeq ($(COMPILER),gcc_arm)
	NM_CMD = $(COMPILER_DIR)/arm-elf-nm $(TARGET).elf | $(AWK) $(SGT_DIR)/cmd/convert_symbol.awk > $(OUT_DIR)/s
	NM_CMD_64K =

else
	NM_CMD = nm $(TARGET).axf | $(AWK) $(SGT_DIR)/cmd/convert_symbol.awk > $(OUT_DIR)/s
	NM_CMD_64K = nm pro-64k.axf | $(AWK) $(SGT_DIR)/cmd/convert_symbol.awk > $(OUT_DIR)/s64k
endif


#---------------------------------------
#	Options du compilateur et du préprocesseur
#	Compilation and preprocessor flags
#---------------------------------------

# Pre processor options
# Add include path (See path file : $(TYPE).mak)
PP_OPTIONS = $(PP_OPT_COMMON:%=-D%)
PP_OPTIONS += $(PP_OPT_TARGET:%=-D%)
CPPFLAGS = $(PP_OPTIONS)
ifneq ($(SRC_C_LIST_FROM_CSN),)
	# add out directory to PATH_H for header files generated by the CSN1 compiler
	CPPFLAGS += $(PATH_H:%=-I%) $(CSN_OUT:%=-I%) -I-
else
	CPPFLAGS += $(PATH_H:%=-I%) -I-
endif

# Compiler options
CFLAGS = $(C_OPTIONS)
ASFLAGS = $(ASM_OPTIONS)

# Disable warning message (useful when there are too many warning ex : for lex and yacc table included in sources files)
ifeq ($(WARNING),OFF)
	CFLAGS += -W$(WARNING_OPTIONS)
	ASFLAGS += -now
endif

#---------------------------------------
#	Définition des commandes Linux
#	Linux commands definition
#---------------------------------------
AWK = awk -f
CAT = cat
CP = install -p --mode=770
CP_LN = ln -f
MD = mkdir -p -m770
MV = mv -f
PWD = pwd
RM = rm -f
SED = sed -f
CHRO = chmod a-w 
