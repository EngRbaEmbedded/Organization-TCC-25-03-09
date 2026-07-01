#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:42:48  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makegen.mak  $       $Revision:   1.21  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Main MAKEFILE for the WAVECOM GSM generation chain          *
# *                                                                          *
# *  Contents:                                                               *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makegen.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.21           | Add 'clean_sce_res' and 'clean_csn_
#           |        |                | res' rules. Improve log at the end 
#           |        |                | of compilation                     
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.20           | manage CPP extension files as C fil
#           |        |                | es.  Improve informations about the
#           |        |                |  current compiler at the end of gen
#           |        |                | eration                            
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.19           | Change 'make_tmt' rule calling to '
#           |        |                | only_zip_tmt'                      
# ----------+--------+----------------+-------------------------------------
#  05.11.03 | gde    | 1.18           | Make the output scenario C file gen
#           |        |                | eric via the SCE_MMI_FILE variable 
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.17           | Create a binary file just with obje
#           |        |                | cts and libraries files            
# ----------+--------+----------------+-------------------------------------
#  11.08.03 | gde    | 1.16           | Improve copy process with PATH_COPY
#           |        |                |  and FILES_TO_COPY variables. permi
#           |        |                | t space characters in path         
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.15           | Support GCC ARM for Open AT Improve
#           |        |                |  CSN management Possibility to Inhi
#           |        |                | be E2P management                  
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.14           | Add optons for WzPacker Convert all
#           |        |                |  E2P resources in good format Impro
#           |        |                | ve clean_e2p rule Add a checksum to
#           |        |                |  pro-64k.dwl before create $(TARGET
#           |        |                | ).dwl                              
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.13           | Unify 'Crlf' command for CYGWIN and
#           |        |                |  LINUX Update the output display Up
#           |        |                | date all the E2P management Add a c
#           |        |                | lean rules for E2P process         
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.12           | Add TARGET.mak variables in environ
#           |        |                | ment Remove previous binary files  
# ----------+--------+----------------+-------------------------------------
#  18.12.02 | gde    | 1.11           | Inhibit the pro-64k.bin file with M
#           |        |                | AKE_PRO64K variable Update the pre-
#           |        |                | processing function                
# ----------+--------+----------------+-------------------------------------
#  26.11.02 | gde    | 1.10           | Fixe license setting for pro-64k.bi
#           |        |                | n creation                         
# ----------+--------+----------------+-------------------------------------
#  22.10.02 | gde    | 1.9            | remove the purge of generated stack
#           |        |                |  files (in make_e2p)               
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.8            | Update wzpacker path               
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.7            | Add remtrace management, wp.e2p cre
#           |        |                | ation, error messages.             
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.6            | Update for v1.1.4                  
# ----------+--------+----------------+-------------------------------------
#  27.08.02 | gde    | 1.5            | Update comments                    
# ----------+--------+----------------+-------------------------------------
#  26.08.02 | gde    | 1.4            | Modify E2P managing for Open-MMI   
# ----------+--------+----------------+-------------------------------------
#  15.07.02 | gde    | 1.3            | Updates somes variables and rules  
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.2   Jun 14 2002 18:04:42   gde
# Creation of SGT v1.1.1
# 
#    Rev 1.1   Apr 22 2002 19:03:46   gde
# Coeur de SGT. Makefile au standard GNU
# 
#    Rev 1.0   Jan 29 2002 13:56:54   gde
# Initial revision.
# 
# 5     23/07/01 16:45 Gde
# Mise à jour de la procedure d'archive
# Mise à jour de l'édition des liens
# 
# 4     16/07/01 10:49 Gde
# Creation of the new generation chain for the WAVECOM embeded soft
# ****************************************************************************




#------------------------------------------------------------------------------
#	Règle par défaut
#	Default rule
#------------------------------------------------------------------------------
.DEFAULT : all
all :$(TARGET)

MAK_DIR	= ../mak
OUT_DIR	= ../out
CSN_OUT = ../csn_out
TMP_STATUS_FILE = $(OUT_DIR)/status_log.tmp

#------------------------------------------------------------------------------
# Fichiers MakeFile utilisateurs
# Users Makefile files
#------------------------------------------------------------------------------
# include some paths
include $(MAK_DIR)/$(TYPE).mak


# Define some variables and rules for RTE functions
REMOTETASKS=OFF
USE_ONLY_STACK_FOR_RTE=OFF

ifeq ($(USE_ONLY_STACK_FOR_RTE),ON)
	# Flags for C compiler
	include $(PATH_PRODUCT)/mak/options.mak
else
	# Flags for C compiler
	include $(MAK_DIR)/options.mak
endif

# Library/Binary module name
ifneq ($(USE_TARGET_FILE),OFF)
	include ../mak/$(TARGET).mak
endif

ifeq ($(REMOTETASKS),ON)
	include $(MAK_DIR)/rte.mak
	include $(SGT_DIR)/mak/makerte.mak
endif

# Rules for TMT (ex-MOKA) application
include $(SGT_DIR)/mak/maketmt.mak

ifeq ($(PROCESS),bin)
	include $(SGT_DIR)/mak/makebin.mak
endif
#------------------------------------------------------------------------------
#	Paramètres genéraux
#	General settings
#------------------------------------------------------------------------------

DEPFILE		= $(OUT_DIR)/$(TARGET).dep
FILTRE_FILE	= $(OUT_DIR)/$(TARGET).flt
SOURCE_FILE	= $(OUT_DIR)/$(TARGET).src

SCE_DEPFILE	= $(OUT_DIR)/$(TARGET)_sce.dep

CSN_DEPFILE	= $(OUT_DIR)/$(TARGET)_csn.dep
CSN_SOURCE_FILE	= $(OUT_DIR)/$(TARGET)_csn.src

STATUS_FILE	= $(OUT_DIR)/$(TARGET)_status.log

ifeq ($(COMPILER_LICENSE),)
	COMPILER_LICENSE=none
endif

#------------------------------------------------------------------------------
# Fichiers MakeFile non utilisateurs
# None users Makefile files
#------------------------------------------------------------------------------
include $(SGT_DIR)/mak/tools.mak
include $(SGT_DIR)/mak/rules.mak


#------------------------------------------------------------------------------
#	Construction de la liste des chemins
#	Build the list of path
#------------------------------------------------------------------------------
ifeq ($(COMPILER),gcc_arm)
	OBJ_LIST = $(SRC_C_LIST:.c=.o) $(SRC_CPP_LIST:.cpp=.o) $(SRC_C_LIST_FROM_CSN:.c=.o) $(SRC_ASM_LIST:.s=.o)
else
	OBJ_LIST = $(SRC_C_LIST:.c=.o) $(SRC_CPP_LIST:.cpp=.o) $(SRC_C_LIST_FROM_CSN:.c=.o) $(SRC_ASM_LIST:.asm=.o)
endif


#------------------------------------------------------------------------------
#	Recherche des dépendances sur les scénarii
#	Search dependencies on scenarii
#------------------------------------------------------------------------------
ifeq ($(SCE_MMI_FILE),)
	SCE_MMI_FILE=mmi_scen.c
endif

ifneq ($(SRC_MMI_SCENARIO_LIST),)

SRC_C_LIST += $(SCE_MMI_FILE)

# Build scenarii dependencies
$(SCE_DEPFILE) :
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makesce.mak SCE_RULE=depend_sce make_sce
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makesce.mak SCE_RULE=get_sce_resources make_sce

get_sce_res :
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makesce.mak SCE_RULE=get_sce_resources make_sce

compile_sce : get_sce_res $(SCE_LIST_REF)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makesce.mak SCE_RULE=compile_scenarii make_sce

clean_sce_res :
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makesce.mak SCE_RULE=clean_sce_resources make_sce

endif

#------------------------------------------------------------------------------
#	Recherche des dépendances sur les fichiers CSN1
#	Search dependencies on CSN1 files
#------------------------------------------------------------------------------

ifneq ($(SRC_CSN_LIST),)

# Build CSN1 dependencies
$(CSN_DEPFILE) :
	$(RM) csn_err;\
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makecsn.mak CSN_RULE=depend_csn make_csn;\
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makecsn.mak CSN_RULE=copy_csn_files make_csn;\
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makecsn.mak CSN_RULE=build_csn_files_files make_csn

build_csn :
	$(RM) csn_err;\
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makecsn.mak CSN_RULE=depend_csn make_csn;\
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makecsn.mak CSN_RULE=copy_csn_files make_csn;\
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makecsn.mak CSN_RULE=build_csn_files_files make_csn

clean_csn_res :
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makecsn.mak CSN_RULE=clean_csn_resources make_csn

endif

#------------------------------------------------------------------------------
#	Recherche des dépendances
#	Search dependencies
#------------------------------------------------------------------------------

depend $(DEPFILE) :
ifeq ($(SRC_C_LIST),)
ifeq ($(SRC_CPP_LIST),)
ifeq ($(SRC_ASM_LIST),)
ifeq ($(SRC_C_LIST_FROM_CSN),)
	echo "---------------------------------------";\
	echo " ** No source list have been defined :";\
	echo " ** dependencies have been inhibed";\
	echo "---------------------------------------";\
	echo " ";\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " ** No source list have been defined :" >> $(STATUS_FILE);\
	echo " ** dependencies have been inhibed" >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	echo " #---------------------------------------" > $(DEPFILE);\
	echo " # No source list have been defined :" >> $(DEPFILE);\
	echo " # dependencies have been inhibed" >> $(DEPFILE);\
	echo " #---------------------------------------" >> $(DEPFILE);\
	echo " " >> $(DEPFILE);\
	echo " #---------------------------------------" > $(FILTRE_FILE);\
	echo " # No source list have been defined :" >> $(FILTRE_FILE);\
	echo " # dependencies have been inhibed" >> $(FILTRE_FILE);\
	echo " #---------------------------------------" >> $(FILTRE_FILE);\
	echo " " >> $(FILTRE_FILE)
endif
endif
endif
endif
	#---------------------------------------
	# Before filtering source files, generate dependency
	#---------------------------------------
ifneq ($(SRC_MMI_SCENARIO_LIST),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makesce.mak SCE_RULE=compile_scenarii make_sce
endif
ifneq ($(SRC_C_LIST),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makedep.mak DEP_RULE=depend_c depend
endif
ifneq ($(SRC_CPP_LIST),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makedep.mak DEP_RULE=depend_cpp depend
endif
ifneq ($(SRC_C_LIST_FROM_CSN),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makedep.mak DEP_RULE=depend_c_from_csn depend
endif
ifneq ($(SRC_ASM_LIST),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makedep.mak DEP_RULE=depend_asm depend
endif


#------------------------------------------------------------------------------
#	Création du fichier de filtrage
#	Creation of filtering file
#------------------------------------------------------------------------------
TMPFILE=$(TARGET).tmp


$(FILTRE_FILE) : $(DEPFILE)
	# Rename DEPFILE if OBJ_LIST is empty (CF $(DEPFILE) rule)
ifeq ($(SRC_C_LIST),)
ifeq ($(SRC_ASM_LIST),)
ifeq ($(SRC_C_LIST_FROM_CSN),)
ifeq ($(SRC_CPP_LIST),)
		$(MV) $(DEPFILE) $(DEPFILE).tmp
		echo " " > $(DEPFILE)
endif
endif
endif
endif
	# Notify on screen
	echo "... Build sources filtering rules for $(TARGET)";\
	echo "    $(FILTRE_FILE)";\
	echo " ";\
	# Notify in log file
	echo "... Build sources filtering rules for $(TARGET) via $(FILTRE_FILE)" >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	# Start process
	$(RM) $(FILTRE_FILE);\
	$(RM) $(TMPFILE);\
	$(RM) $(SOURCE_FILE)
ifneq ($(SRC_CSN_LIST),)
		$(MV) $(CSN_SOURCE_FILE) $(SOURCE_FILE)
		echo " " >> $(SOURCE_FILE)
endif
	# Convert DEPFILE into unix format and prepare it before creating FILTRE_FILE
ifeq ($(OS_TYPE),$(OS_SGT))
		$(SED) $(SGT_DIR)/cmd/dos2ux.sed $(DEPFILE) | $(SED) $(SGT_DIR)/cmd/pp_dep.sed > $(TMPFILE)
else
		$(SED) $(SGT_DIR)/cmd/pp_dep.sed $(DEPFILE) > $(TMPFILE)
endif
    # Extract list of header files into SOURCE_FILE
	$(SED) $(SGT_DIR)/cmd/header_list.sed $(TMPFILE) | $(AWK) $(SGT_DIR)/cmd/sort.awk | $(SED) $(SGT_DIR)/cmd/rm_last_slash.sed >> $(SOURCE_FILE);\
	# Generate the filtering rules into FILTRE_FILE
ifeq ($(OS_TYPE),$(OS_SGT))
		$(SED) $(SGT_DIR)/cmd/rm_slash.sed $(TMPFILE) | $(SED) $(SGT_DIR)/cmd/rm_cygdrive.sed | $(AWK) $(SGT_DIR)/cmd/sort.awk | $(SED) $(SGT_DIR)/cmd/src_rules.sed >> $(FILTRE_FILE)
else
		$(SED) $(SGT_DIR)/cmd/rm_slash.sed $(TMPFILE) | $(AWK) $(SGT_DIR)/cmd/sort.awk | $(SED) $(SGT_DIR)/cmd/src_rules.sed >> $(FILTRE_FILE)
endif
	# Generate the object dependencies rules into FILTRE_FILE
	$(SED) $(SGT_DIR)/cmd/obj_rules.sed $(TMPFILE) >> $(FILTRE_FILE)
	$(RM) $(TMPFILE)
	# Restore DEPFILE if OBJ_LIST is empty (CF $(DEPFILE) rule)
ifeq ($(SRC_C_LIST),)
ifeq ($(SRC_ASM_LIST),)
ifeq ($(SRC_C_LIST_FROM_CSN),)
ifeq ($(SRC_CPP_LIST),)
		$(MV) $(DEPFILE).tmp $(DEPFILE)
endif
endif
endif
endif
	# Notify on screen
	echo "---------------------------------------"
	echo " ";\
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)



filtering : $(FILTRE_FILE)


#------------------------------------------------------------------------------
#	Compilation sans édition des liens
#	Compilation without links
#------------------------------------------------------------------------------
make_library : $(OBJ_LIST)
	# Notify on screen
	echo "... Creating library $(TARGET).lib with $(COMPILER) parameter"
	echo " ";\
	# Notify in log file
	echo "... Creation of library $(TARGET).lib with $(COMPILER) parameter" >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
ifneq ($(EXTERNAL_OBJ_LIST),)
	for I in $(EXTERNAL_OBJ_LIST);do\
		for J in $(PATH_EXT_OBJ); do\
			if [ -f $$J/$$I ];then\
				$(CP) $$J/$$I $(OUT_DIR)/$$I;\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I";\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
				break;\
			fi\
		done\
	done
endif
ifeq ($(OS_TYPE),$(OS_SGT))
		$(LIB_GEN) $(TARGET).lib $(OBJ_LIST) $(EXTERNAL_OBJ_LIST)
else
		$(LIB_GEN) $(TARGET).lib $(OBJ_LIST) $(EXTERNAL_OBJ_LIST)
endif
	$(RM) $(TMP_STATUS_FILE);\
	# Notify on screen
	echo "---------------------------------------";\
	echo " "
	# Notify in log file
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


#------------------------------------------------------------------------------
#	Génération du fichier précompilé correspondant aux structures e2prom
#	Build the preprocess file corresponding to e2prom structures
#------------------------------------------------------------------------------

# Default value for E2P management
MANAGE_E2P=ON

make_pp :
ifeq ($(MANAGE_E2P),ON)
ifneq ($(E2P_LIST_FOR_W_E2P),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P make_c_file_for_pp_process
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P make_pp_process
else
ifneq ($(E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER make_c_file_for_pp_process
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER make_pp_process
endif
ifneq ($(E2P_LIST_FOR_W_E2P_STACK),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK make_c_file_for_pp_process
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK make_pp_process
endif
ifneq ($(E2P_LIST_FOR_W_E2P_LIB),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_LIB make_c_file_for_pp_process
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_LIB make_pp_process
endif
ifneq ($(E2P_LIST_FOR_W_E2P_APP),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_APP make_c_file_for_pp_process
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_APP make_pp_process
endif
endif
endif

#------------------------------------------------------------------------------
#	Génération des fichiers w*.e2p / w*.dwl / e2p*.h / e2p*.csn par gene2p
#	Build w*.e2p / w*.dwl / e2p*.h / e2p*.csn files with gene2p
#------------------------------------------------------------------------------

## Address for Dwlwin tool, see file wm_e2p_<XXX>.ho
#ifeq ($(ADD_E2P_STACK),)
#	ADD_E2P_STACK=0x00000000
#endif
#
#ifeq ($(ADD_E2P_LIB),)
#	ADD_E2P_LIB=0x00000900
#endif
#
#ifeq ($(ADD_E2P_APP),)
#	ADD_E2P_APP=0x00000E00
#endif

## Mask for TMT access, see file wm_e2p_<XXX>.ho
MASK_E2P_STACK = 0x00000000
MASK_E2P_STACK_FOR_CUSTOMER = 0x9000000
MASK_E2P_LIB = 0x0A000000
MASK_E2P_APP = 0x0B000000

make_e2p : make_pp
ifeq ($(MANAGE_E2P),ON)
	# Manage E2P_LIST_FOR_W_E2P list
ifneq ($(E2P_LIST_FOR_W_E2P),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P GENE2P_E2P_FILE=w.e2p GENE2P_DWL_FILE=w.dwl GENE2P_HEADER=e2p.h GENE2P_CSN=e2p_csn.csn GENE2P_RULE=create_w_e2p use_gen2ep
	# Create wp.e2p if needed
	if [ -f $(PATH_PRODUCT)/out/wp_stack.e2p ];then\
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P GENE2P_E2P_FILE=wp.e2p GENE2P_DWL_FILE=wp.dwl GENE2P_RULE=create_wp_e2p use_gen2ep;\
	fi
else
	# 
	# Download file creation : w_<xxx>.e2p
	# Manage other E2P lists for an Open MMI compatibility (Use ADD_E2P_XXX for w.e2p creation)
	#
ifneq ($(E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER GENE2P_E2P_FILE=w_stack_for_customer.e2p GENE2P_DWL_FILE=w_stack_for_customer.dwl GENE2P_HEADER=e2p_stack_for_customer.h GENE2P_CSN=e2p_csn_stack_for_customer.csn GENE2P_OFFSET=0x00000000 GENE2P_LEVEL=level1 GENE2P_TOP=wm_E2pStackForCustomer_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_STACK_FOR_CUSTOMER) GENE2P_RULE=create_w_e2p use_gen2ep
		#-------------------
		# Remove temporaries files; these files must not be created for the client
		#-------------------
		$(RM) $(OUT_DIR)/w_stack_for_customer.e2p
		$(RM) $(OUT_DIR)/w_stack_for_customer.dwl
endif
ifneq ($(E2P_LIST_FOR_W_E2P_STACK),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK GENE2P_E2P_FILE=w_stack.e2p GENE2P_DWL_FILE=w_stack.dwl GENE2P_HEADER=e2p_stack.h GENE2P_CSN=e2p_csn_stack.csn GENE2P_OFFSET=0x00000000 GENE2P_LEVEL=level2 GENE2P_TOP=Eeprom_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_STACK) GENE2P_RULE=create_w_e2p use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_LIB),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_LIB GENE2P_E2P_FILE=w_lib.e2p GENE2P_DWL_FILE=w_lib.dwl GENE2P_HEADER=e2p_lib.h GENE2P_CSN=e2p_csn_lib.csn GENE2P_OFFSET=$(ADD_E2P_LIB) GENE2P_LEVEL=level1 GENE2P_TOP=E2pLib_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_LIB) GENE2P_RULE=create_w_e2p use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_APP),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_APP GENE2P_E2P_FILE=w_app.e2p GENE2P_DWL_FILE=w_app.dwl GENE2P_HEADER=e2p_app.h GENE2P_CSN=e2p_csn_app.csn GENE2P_OFFSET=$(ADD_E2P_APP) GENE2P_LEVEL=level1 GENE2P_TOP=E2pAppl_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_APP) GENE2P_RULE=create_w_e2p use_gen2ep
endif
	#-------------------
	# Concatens all files and create e2p_csn.csn
	#-------------------
ifeq ($(TYPE),customer)
		#-------------------
		# Concatens E2P files
		#-------------------
		if [ -f $(PATH_PRODUCT)/out/w_stack.e2p ];then\
			if [ -f w_app.e2p ] && [ -f w_lib.e2p ];then\
				echo " Build w.e2p via $(PATH_PRODUCT)/out/w_stack.e2p";\
				echo " ";\
				echo " Build w.e2p via $(PATH_PRODUCT)/out/w_stack.e2p" >> $(STATUS_FILE);\
				echo " " >> $(STATUS_FILE);\
				$(CAT) w_app.e2p w_lib.e2p $(PATH_PRODUCT)/out/w_stack.e2p > w.e2p;\
			else\
				echo " E2P process error : w_app.e2p or/and w_lib.e2p is missing";\
				echo " E2P process error : w_app.e2p or/and w_lib.e2p is missing" >> $(STATUS_FILE);\
			fi;\
		else\
			echo " E2P process error : w_stack.e2p is missing in $(PATH_PRODUCT)/out";\
			echo " E2P process error : w_stack.e2p is missing in $(PATH_PRODUCT)/out" >> $(STATUS_FILE);\
		fi
		#-------------------
		# Concatens DWL files
		#-------------------
		if [ -f $(PATH_PRODUCT)/out/w_stack.dwl ];then\
			if [ -f w_app.dwl ] && [ -f w_lib.dwl ];then\
				echo " Build w.dwl via $(PATH_PRODUCT)/out/w_stack.dwl";\
				echo " ";\
				echo " Build w.dwl via $(PATH_PRODUCT)/out/w_stack.dwl" >> $(STATUS_FILE);\
				echo " " >> $(STATUS_FILE);\
				$(CAT) w_app.dwl w_lib.dwl $(PATH_PRODUCT)/out/w_stack.dwl > w.dwl;\
			else\
				echo " DWL process error : w_app.dwl or/and w_lib.dwl is missing";\
				echo " DWL process error : w_app.dwl or/and w_lib.dwl is missing" >> $(STATUS_FILE);\
			fi;\
		else\
			echo " DWL process error : w_stack.dwl is missing in $(PATH_PRODUCT)/out";\
			echo " DWL process error : w_stack.dwl is missing in $(PATH_PRODUCT)/out" >> $(STATUS_FILE);\
		fi
		#-------------------
		# Concatens Header files
		#-------------------
		if [ -f e2p_app.h ] && [ -f e2p_lib.h ];then\
			if [ -f $(PATH_PRODUCT)/out/e2p_stack_for_customer.h ] && [ -f $(PATH_PRODUCT)/out/e2p_stack.h ];then\
				echo " Build e2p.h via $(PATH_PRODUCT)/out/e2p_stack.h";\
				echo " ";\
				echo " Build e2p.h via $(PATH_PRODUCT)/out/e2p_stack.h" >> $(STATUS_FILE);\
				echo " " >> $(STATUS_FILE);\
				$(CAT) e2p_app.h e2p_lib.h $(PATH_PRODUCT)/out/e2p_stack.h > e2p.h;\
			else\
				if [ -f $(PATH_PRODUCT)/out/e2p_stack.h ];then\
						echo " Build e2p.h via $(PATH_PRODUCT)/out/e2p_stack.h";\
						echo " ";\
						echo " Build e2p.h via $(PATH_PRODUCT)/out/e2p_stack.h" >> $(STATUS_FILE);\
						echo " " >> $(STATUS_FILE);\
						$(CAT) e2p_app.h e2p_lib.h $(PATH_PRODUCT)/out/e2p_stack.h > e2p.h;\
				else\
					if [ -f $(PATH_PRODUCT)/out/e2p_stack_for_customer.h ];then\
						echo " Build e2p.h via $(PATH_PRODUCT)/out/e2p_stack_for_customer.h";\
						echo " ";\
						echo " Build e2p.h via $(PATH_PRODUCT)/out/e2p_stack_for_customer.h" >> $(STATUS_FILE);\
						echo " " >> $(STATUS_FILE);\
						$(CAT) e2p_app.h e2p_lib.h $(PATH_PRODUCT)/out/e2p_stack_for_customer.h > e2p.h;\
					else\
						echo " HEADER process error : e2p_stack.h or e2p_stack_for_customer.h is missing in $(PATH_PRODUCT)/out";\
						echo " HEADER process error : e2p_stack.h or e2p_stack_for_customer.h is missing in $(PATH_PRODUCT)/out" >> $(STATUS_FILE);\
					fi;\
				fi;\
			fi;\
		else\
			echo " HEADER process error : e2p_app.h or/and e2p_lib.h is missing";\
			echo " HEADER process error : e2p_app.h or/and e2p_lib.h is missing" >> $(STATUS_FILE);\
		fi
		#-------------------
		# Create Csn1 file for Customer use only or for Wavecom use only
		#-------------------
		if [ -f e2p_csn_app.csn ] && [ -f e2p_csn_lib.csn ];then\
			if [ -f $(PATH_PRODUCT)/out/e2p_csn_stack_for_customer.csn ] && [ -f $(PATH_PRODUCT)/out/e2p_csn_stack.csn ];then\
				echo " Build e2p_csn.csn via $(PATH_PRODUCT)/out/e2p_csn_stack.csn";\
				echo " ";\
				echo " Build e2p_csn.csn via $(PATH_PRODUCT)/out/e2p_csn_stack.csn" >> $(STATUS_FILE);\
				echo " " >> $(STATUS_FILE);\
				echo "--============================================================================" > e2p_csn.tmp;\
				echo "--             EEPROM messages description"                                    >> e2p_csn.tmp;\
				echo "--                       CSN1 version"                                         >> e2p_csn.tmp;\
				echo "--============================================================================">> e2p_csn.tmp;\
				echo " "                                                                             >> e2p_csn.tmp;\
				echo "Interface"                                                                     >> e2p_csn.tmp;\
				echo " "                                                                             >> e2p_csn.tmp;\
				echo "external <Main>;"                                                              >> e2p_csn.tmp;\
				echo " "                                                                             >> e2p_csn.tmp;\
				echo "Description"                                                                   >> e2p_csn.tmp;\
				echo " "                                                                             >> e2p_csn.tmp;\
				echo "INCLUDE \"standard.csn\""                                                      >> e2p_csn.tmp;\
				echo " "                                                                             >> e2p_csn.tmp;\
				$(CAT) e2p_csn_app.csn e2p_csn_lib.csn $(PATH_PRODUCT)/out/e2p_csn_stack.csn         >> e2p_csn.tmp;\
				echo " "                                                                             >> e2p_csn.tmp;\
				echo "<Main>::= <Message_E2pAppl_t> | <Message_E2pLib_t> | <Message_Eeprom_t>;"      >> e2p_csn.tmp;\
				$(GPP) -n $(OUT_DIR)/e2p_csn.tmp -o $(OUT_DIR)/e2p_csn.csn;\
				$(RM) $(OUT_DIR)/e2p_csn.tmp;\
			else\
				if [ -f $(PATH_PRODUCT)/out/e2p_csn_stack.csn ];then\
					echo " Build e2p_csn.csn via $(PATH_PRODUCT)/out/e2p_csn_stack.csn";\
					echo " ";\
					echo " Build e2p_csn.csn via $(PATH_PRODUCT)/out/e2p_csn_stack.csn" >> $(STATUS_FILE);\
					echo " " >> $(STATUS_FILE);\
					echo "--============================================================================" > e2p_csn.tmp;\
					echo "--             EEPROM messages description"                                    >> e2p_csn.tmp;\
					echo "--                       CSN1 version"                                         >> e2p_csn.tmp;\
					echo "--============================================================================">> e2p_csn.tmp;\
					echo " "                                                                             >> e2p_csn.tmp;\
					echo "Interface"                                                                     >> e2p_csn.tmp;\
					echo " "                                                                             >> e2p_csn.tmp;\
					echo "external <Main>;"                                                              >> e2p_csn.tmp;\
					echo " "                                                                             >> e2p_csn.tmp;\
					echo "Description"                                                                   >> e2p_csn.tmp;\
					echo " "                                                                             >> e2p_csn.tmp;\
					echo "INCLUDE \"standard.csn\""                                                      >> e2p_csn.tmp;\
					echo " "                                                                             >> e2p_csn.tmp;\
					$(CAT) e2p_csn_app.csn e2p_csn_lib.csn $(PATH_PRODUCT)/out/e2p_csn_stack.csn         >> e2p_csn.tmp;\
					echo " "                                                                             >> e2p_csn.tmp;\
					echo "<Main>::= <Message_E2pAppl_t> | <Message_E2pLib_t> | <Message_Eeprom_t>;"      >> e2p_csn.tmp;\
					$(GPP) -n $(OUT_DIR)/e2p_csn.tmp -o $(OUT_DIR)/e2p_csn.csn;\
					$(RM) $(OUT_DIR)/e2p_csn.tmp;\
				else\
					if [ -f $(PATH_PRODUCT)/out/e2p_csn_stack_for_customer.csn ];then\
						echo " Build e2p_csn.csn via $(PATH_PRODUCT)/out/e2p_csn_stack_for_customer.csn";\
						echo " ";\
						echo " Build e2p_csn.csn via $(PATH_PRODUCT)/out/e2p_csn_stack_for_customer.csn" >> $(STATUS_FILE);\
						echo " " >> $(STATUS_FILE);\
						echo "--============================================================================"                 > e2p_csn.tmp;\
						echo "--             EEPROM messages description"                                                    >> e2p_csn.tmp;\
						echo "--                       CSN1 version"                                                         >> e2p_csn.tmp;\
						echo "--============================================================================"                >> e2p_csn.tmp;\
						echo " "                                                                                             >> e2p_csn.tmp;\
						echo "Interface"                                                                                     >> e2p_csn.tmp;\
						echo " "                                                                                             >> e2p_csn.tmp;\
						echo "external <Main>;"                                                                              >> e2p_csn.tmp;\
						echo " "                                                                                             >> e2p_csn.tmp;\
						echo "Description"                                                                                   >> e2p_csn.tmp;\
						echo " "                                                                                             >> e2p_csn.tmp;\
						echo "INCLUDE \"standard.csn\""                                                                      >> e2p_csn.tmp;\
						echo " "                                                                                             >> e2p_csn.tmp;\
						$(CAT) e2p_csn_app.csn e2p_csn_lib.csn $(PATH_PRODUCT)/out/e2p_csn_stack_for_customer.csn            >> e2p_csn.tmp;\
						echo " "                                                                                             >> e2p_csn.tmp;\
						echo "<Main>::= <Message_E2pAppl_t> | <Message_E2pLib_t> | <Message_wm_E2pStackForCustomer_t>;"      >> e2p_csn.tmp;\
						$(GPP) -n $(OUT_DIR)/e2p_csn.tmp -o $(OUT_DIR)/e2p_csn.csn;\
						$(RM) $(OUT_DIR)/e2p_csn.tmp;\
					else\
						echo " CSN process error : e2p_csn_stack.csn or e2p_csn_stack_for_customer.csn is missing in $(PATH_PRODUCT)/out";\
						echo " CSN process error : e2p_csn_stack.csn or e2p_csn_stack_for_customer.csn is missing in $(PATH_PRODUCT)/out" >> $(STATUS_FILE);\
					fi;\
				fi;\
			fi;\
		else\
			echo " CSN process error : e2p_csn_app.csn or/and e2p_csn_lib.csn is missing";\
			echo " CSN process error : e2p_csn_app.csn or/and e2p_csn_lib.csn is missing" >> $(STATUS_FILE);\
		fi
		#-------------------
		# Remove temporaries files
		#-------------------
		$(RM) $(OUT_DIR)/w_lib.e2p;\
		$(RM) $(OUT_DIR)/w_lib.dwl;\
		$(RM) $(OUT_DIR)/e2p_lib.h;\
		$(RM) $(OUT_DIR)/e2p_csn_lib.csn;\
		$(RM) $(OUT_DIR)/w_app.e2p;\
		$(RM) $(OUT_DIR)/w_app.dwl;\
		$(RM) $(OUT_DIR)/e2p_app.h;\
		$(RM) $(OUT_DIR)/e2p_csn_app.csn
		#-------------------
		# Make sure that generated files are in good format
		#-------------------
		if [ $(OS_TYPE) = $(OS_SGT) ];then\
			$(CRLF) -d $(OUT_DIR)/w.e2p;\
			$(CRLF) -d $(OUT_DIR)/e2p.h;\
			$(CRLF) -d $(OUT_DIR)/e2p_csn.csn;\
		else\
			$(CRLF) -u $(OUT_DIR)/w.e2p;\
            $(CRLF) -u $(OUT_DIR)/e2p.h;\
            $(CRLF) -u $(OUT_DIR)/e2p_csn.csn;\
		fi
endif
endif
endif

#---------------------------------------
# Manage E2P_TO_DWL list
#---------------------------------------
make_e2p_to_dwl :
ifeq ($(MANAGE_E2P),ON)
ifneq ($(E2P_TO_DWL),)
ifneq ($(E2P_LIST_FOR_W_E2P),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P GENE2P_RULE=convert_e2p_to_dwl use_gen2ep
else
ifneq ($(E2P_LIST_FOR_W_E2P_STACK),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK GENE2P_RULE=convert_e2p_to_dwl use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER GENE2P_RULE=convert_e2p_to_dwl use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_LIB),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_LIB GENE2P_RULE=convert_e2p_to_dwl use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_APP),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_APP GENE2P_RULE=convert_e2p_to_dwl use_gen2ep
endif
endif
endif
endif

#---------------------------------------
# Clean E2P files
#---------------------------------------
make_e2p_clean :
	# Remove register files
	if [ -f __register__.c ];then\
		echo " Remove $(OUT_DIR)/__register__.c";\
		echo " Remove $(OUT_DIR)/__register__.c" >> $(STATUS_FILE);\
		$(RM) __register__.c;\
		echo "---------------------------------------";\
		echo "---------------------------------------" >> $(STATUS_FILE);\
	fi
	if [ -f __register__.c ];then\
		echo " Remove $(OUT_DIR)/__register__.pp";\
		echo " Remove $(OUT_DIR)/__register__.pp" >> $(STATUS_FILE);\
		$(RM) __register__.pp;\
		echo "---------------------------------------";\
		echo "---------------------------------------" >> $(STATUS_FILE);\
	fi
	if [ -f __register__.c ];then\
		echo " Remove $(OUT_DIR)/register.ini";\
		echo " Remove $(OUT_DIR)/register.ini" >> $(STATUS_FILE);\
		$(RM) register.ini;\
		echo "---------------------------------------";\
		echo "---------------------------------------" >> $(STATUS_FILE);\
	fi
ifneq ($(E2P_LIST_FOR_W_E2P),)
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P GENE2P_E2P_FILE=w.e2p GENE2P_DWL_FILE=w.dwl GENE2P_HEADER=e2p.h GENE2P_CSN=e2p_csn.csn GENE2P_RULE=clean_e2p use_gen2ep
else
ifneq ($(E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER GENE2P_E2P_FILE=w_stack_for_customer.e2p GENE2P_DWL_FILE=w_stack_for_customer.dwl GENE2P_HEADER=e2p_stack_for_customer.h GENE2P_CSN=e2p_csn_stack_for_customer.csn GENE2P_OFFSET=0x00000000 GENE2P_LEVEL=level1 GENE2P_TOP=wm_E2pStackForCustomer_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_STACK_FOR_CUSTOMER) GENE2P_RULE=clean_e2p use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_STACK),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_STACK GENE2P_E2P_FILE=w_stack.e2p GENE2P_DWL_FILE=w_stack.dwl GENE2P_HEADER=e2p_stack.h GENE2P_CSN=e2p_csn_stack.csn GENE2P_OFFSET=0x00000000 GENE2P_LEVEL=level2 GENE2P_TOP=Eeprom_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_STACK) GENE2P_RULE=clean_e2p use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_LIB),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_LIB GENE2P_E2P_FILE=w_lib.e2p GENE2P_DWL_FILE=w_lib.dwl GENE2P_HEADER=e2p_lib.h GENE2P_CSN=e2p_csn_lib.csn GENE2P_OFFSET=$(ADD_E2P_LIB) GENE2P_LEVEL=level1 GENE2P_TOP=E2pLib_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_LIB) GENE2P_RULE=clean_e2p use_gen2ep
endif
ifneq ($(E2P_LIST_FOR_W_E2P_APP),)
		make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makee2p.mak E2P_LIST_FOR_GENE2P=E2P_LIST_FOR_W_E2P_APP GENE2P_E2P_FILE=w_app.e2p GENE2P_DWL_FILE=w_app.dwl GENE2P_HEADER=e2p_app.h GENE2P_CSN=e2p_csn_app.csn GENE2P_OFFSET=$(ADD_E2P_APP) GENE2P_LEVEL=level1 GENE2P_TOP=E2pAppl_t GENE2P_OMMI=-ommi GENE2P_MASK=$(MASK_E2P_APP) GENE2P_RULE=clean_e2p use_gen2ep
endif
ifeq ($(TYPE),customer)
	echo " Remove $(OUT_DIR)/w.e2p"
	echo " Remove $(OUT_DIR)/w.e2p" >> $(STATUS_FILE);\
	$(RM) w.e2p;\
	echo " Remove $(OUT_DIR)/w.dwl";\
	echo " Remove $(OUT_DIR)/w.dwl" >> $(STATUS_FILE);\
	$(RM) w.dwl;\
	echo " Remove $(OUT_DIR)/e2p.h";\
	echo " Remove $(OUT_DIR)/e2p.h" >> $(STATUS_FILE);\
	$(RM) e2p.h;\
	echo " Remove $(OUT_DIR)/e2p_csn.csn";\
	echo " Remove $(OUT_DIR)/e2p_csn.csn" >> $(STATUS_FILE);\
	$(RM) e2p_csn.csn;\
	echo " Remove $(OUT_DIR)/e2p_csn.cso";\
	echo " Remove $(OUT_DIR)/e2p_csn.cso" >> $(STATUS_FILE);\
	$(RM) e2p_csn.cso;\
	echo " Remove $(OUT_DIR)/e2p_csn.h";\
	echo " Remove $(OUT_DIR)/e2p_csn.h" >> $(STATUS_FILE);\
	$(RM) e2p_csn.h;\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Make sure that STATUS_FILE is in dos mode
	$(CRLF) -d $(STATUS_FILE)
endif
endif


#------------------------------------------------------------------------------
#	Compilation CSN1 des structures E2P
#	CSN1 compilation of E2P structures
#------------------------------------------------------------------------------
make_csn1 :
ifeq ($(MANAGE_E2P),ON)
	#-------------------
	# Conversion in Unix or DOS format
	#-------------------
	if [ -f $(OUT_DIR)/e2p_csn.csn ];then\
		if [ $(OS_TYPE) = $(OS_SGT) ];then\
			$(CRLF) -u $(OUT_DIR)/e2p_csn.csn;\
			$(CRLF) -d $(OUT_DIR)/e2p_csn.csn;\
		else\
			$(CRLF) -u $(OUT_DIR)/e2p_csn.csn;\
		fi;\
		echo "... Make e2p_csn.cso ...";\
		echo "... Make e2p_csn.cso ..." >> $(STATUS_FILE);\
		date >> $(STATUS_FILE);\
		$(RM) csn_err;\
		$(RM) e2p_csn.cso;\
		$(TMT_CSN1_CMD) e2p_csn.csn;\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		$(CAT) csn_err;\
		$(CAT) csn_err >> $(STATUS_FILE);\
		$(RM) csn_err;\
	else\
		echo " ";\
		echo " e2p_csn.csn file not found. Please call 'make_e2p' SGT rule or 'create_e2p' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " e2p_csn.csn file not found. Please call 'make_e2p' SGT rule or 'create_e2p' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
	fi
	echo "---------------------------------------";\
	echo " ";\
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
endif

#------------------------------------------------------------------------------
#	Copie des fichiers propre à SGT et des fichiers utilisateurs
#	Copy some SGT files and users files
#------------------------------------------------------------------------------

copy_files :
	#---------------------------------------
	# Start process
	#---------------------------------------
ifeq ($(TYPE),customer)
	if ! [ -f remtrace.ini ];then\
		if [ -f $(PATH_PRODUCT)/out/remtrace.ini ];then\
			echo " Get remtrace.ini file from $(PATH_PRODUCT)/out directory";\
			echo " Get remtrace.ini file from $(PATH_PRODUCT)/out directory" >> $(STATUS_FILE);\
			$(CP) $(PATH_PRODUCT)/out/remtrace.ini $(OUT_DIR)/remtrace.ini;\
			echo " Copy $(PATH_PRODUCT)/out/remtrace.ini $(OUT_DIR)/remtrace.ini";\
			echo " Copy $(PATH_PRODUCT)/out/remtrace.ini $(OUT_DIR)/remtrace.ini" >> $(STATUS_FILE);\
		fi;\
	fi;\
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
endif
ifneq ($(FILES_TO_COPY),)
	# Notify on screen
	echo "... Copy and update some files :";\
	# Notify in log file
	echo "... Copy or update some files :" >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	# Copy some files, described in TARGET.mak, in output directory
	for I in $(FILES_TO_COPY);do\
		for J in $(PATH_COPY); do\
			if [ -f "$$J/$$I" ];then\
				$(CP) "$$J/$$I" $(OUT_DIR)/$$I;\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I";\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
				break;\
			fi\
		done\
	done
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)
endif


#------------------------------------------------------------------------------
#	Point d'entrée de la chaine de génération
#	Input access of generation tools
#------------------------------------------------------------------------------
# Get the name of the software version (include in the directory, just before the output pathname)
NAME_DIR = `$(PWD) | sed -e "s/\(.*\)\(\/out\)/\1/" | sed -e "s/.*\///g"`
VERSION_DIR = `$(PWD) | sed -e "s/\(.*\)\(\/out\)/\1/" | sed -e "s/.*\///g" | sed -e "s/\(......\)\(.*\)/\1/"`

# Specific Wavecom command to exclude some directory from Backup job
IS_REF_DIR = `$(PWD) | sed -e "s/\(.*\)\(\/ref\/\)\(.*\)/OK/"`


ifeq ($(PROCESS),bin)
$(TARGET) : copy_files $(OBJ_LIST) copy_lib make_all_bin make_e2p make_csn1 only_zip_tmt make_bin_to_dwl make_e2p_to_dwl tmp_clean
else
$(TARGET) : copy_files make_library tmp_clean
endif
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " Generation done with SGT $(SGT_VER)"
ifeq ($(PROCESS),bin)
	echo " Binary files created :"
	echo "                        $(TARGET).bin";\
	echo "                        pro-dwl.bin";\
	echo " Binary files in Xmodem format :";\
	echo "                        $(TARGET).dwl"
else
	echo " Library generated    : $(TARGET).lib"
endif
	echo " Compiler keyword     : $(COMPILER)"
	echo " Compiler release     : $(COMPILER_STRING_VERSION)"
	echo " C compiler path      : $(CC)";\
	echo " ASM compiler path    : $(AS)";\
	echo " $(TYPE) release      : $(VERSION_DIR)";\
	echo " Name of the current directory : $(NAME_DIR)";\
	echo " Log file             : $(STATUS_FILE)";\
	echo " Release of the environement : $(shell uname -a)";\
	echo "---------------------------------------";\
	echo " ";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " Generation done with SGT $(SGT_VER)" >> $(STATUS_FILE)
ifeq ($(PROCESS),bin)
	echo " Binary files created :" >> $(STATUS_FILE)
	echo "                        $(TARGET).bin" >> $(STATUS_FILE);\
	echo "                        pro-dwl.bin" >> $(STATUS_FILE);\
	echo " Binary files in Xmodem format :" >> $(STATUS_FILE);\
	echo "                        $(TARGET).dwl" >> $(STATUS_FILE)
else
	echo " Library generated  : $(TARGET).lib" >> $(STATUS_FILE)
endif
	echo " Compiler keyword     : $(COMPILER)" >> $(STATUS_FILE)
	echo " Compiler release     : $(COMPILER_STRING_VERSION)" >> $(STATUS_FILE);\
	echo " C compiler path      : $(CC)" >> $(STATUS_FILE);\
	echo " ASM compiler path    : $(AS)" >> $(STATUS_FILE);\
	echo " $(TYPE) release      : $(VERSION_DIR)" >> $(STATUS_FILE);\
	echo " Name of the current directory : $(NAME_DIR)" >> $(STATUS_FILE);\
	echo " Log file             : $(STATUS_FILE)" >> $(STATUS_FILE);\
	echo " Release of the environement : $(shell uname -a)" >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Make sure that STATUS_FILE is in dos mode
	$(CRLF) -d $(STATUS_FILE);\
	# Generate a file to prevent the backup of 'out' directory, except 'ref' directory
	if ! [ $(IS_REF_DIR) = OK ];then\
		echo " " > .OPB_NOBACKUP;\
		echo "    This file has been automaticaly created by SGT : $(SGT_VER)" >> .OPB_NOBACKUP;\
		echo " " >> .OPB_NOBACKUP;\
		echo " This file is used to prevent the backup of this directory by the WAVECOM backup process" >> .OPB_NOBACKUP;\
		echo " This file is created if the directory don't have '/ref/' within" >> .OPB_NOBACKUP;\
		echo " " >> .OPB_NOBACKUP;\
	fi
