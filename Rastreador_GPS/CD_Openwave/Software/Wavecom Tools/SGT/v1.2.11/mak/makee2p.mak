#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:41:18  $
# 

# ****************************************************************************
# *  File    : $Workfile:   makee2p.mak  $       $Revision:   1.13  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Create E2P files with GENE2P application                    *
# *                                                                          *
# *  Contents:   this makefile is called by makegen.mak                      *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\makee2p.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.13           | Remove 'make_int' rule             
# ----------+--------+----------------+-------------------------------------
#  05.11.03 | gde    | 1.12           | Update generation of AT E2P files (
#           |        |                | see create_at_e2p_files rules)     
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.11           | Correct the W.E2P file generation (
#           |        |                | CRLF error)                        
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.10           | Correct __register__.c creation    
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.9            | Add register.ini creation file Impr
#           |        |                | ove Clean_e2p rule                 
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.8            | Unify 'Crlf' command for CYGWIN and
#           |        |                |  LINUX Add a clean rules for E2P pr
#           |        |                | ocess                              
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.7            | Add TARGET.mak variables in environ
#           |        |                | ment                               
# ----------+--------+----------------+-------------------------------------
#  18.12.02 | gde    | 1.6            | Add MANAGE_E2P_CMD variable        
# ----------+--------+----------------+-------------------------------------
#  18.12.02 | gde    | 1.5            | Delete all e2p temporary files Add 
#           |        |                | E2p files creation by E2P_LIST_TO_C
#           |        |                | REATE variable Update the pre-proce
#           |        |                | ssing function                     
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.4            | Add wp.e2p rule                    
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.3            | Add a rule to convert one e2p file 
#           |        |                | to dwl                             
# ----------+--------+----------------+-------------------------------------
#  26.08.02 | gde    | 1.2            | Modify E2P managing for Open-MMI   
# ----------+--------+----------------+-------------------------------------
#  15.07.02 | gde    | 1.1            | Updates the status file format     
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.0   Jun 14 2002 18:03:54   gde
# Initial revision.
# 
# 
# ****************************************************************************




MAK_DIR		= ../mak
OUT_DIR		= ../out
TMP_STATUS_FILE = $(OUT_DIR)/status_log.tmp

#------------------------------------------------------------------------------
# Fichiers MakeFile utilisateurs
# Users Makefile files
#------------------------------------------------------------------------------
# include some paths
include $(MAK_DIR)/$(TYPE).mak

# Flags for C compiler
include $(MAK_DIR)/options.mak

# Library/Binary module name
ifneq ($(USE_TARGET_FILE),OFF)
	include ../mak/$(TARGET).mak
endif

# Define some variables and rules for RTE functions
REMOTETASKS=OFF
ifeq ($(REMOTETASKS),ON)
	include $(MAK_DIR)/rte.mak
	include $(SGT_DIR)/mak/makerte.mak
endif

# Rules for TMT (ex-MOKA) application
include $(SGT_DIR)/mak/maketmt.mak

#------------------------------------------------------------------------------
#	Paramètres genéraux
#	General settings
#------------------------------------------------------------------------------
SOURCE_FILE	= $(OUT_DIR)/$(TARGET).src
FILTRE_FILE	= $(OUT_DIR)/$(TARGET).flt
SCE_DEPFILE	= $(OUT_DIR)/$(TARGET)_sce.dep
DEPFILE		= $(OUT_DIR)/$(TARGET).dep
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


#---------------------------------------
# GENE2P default value
#---------------------------------------
GENE2P_E2P_FILE =
GENE2P_DWL_FILE =
GENE2P_HEADER =
GENE2P_CSN =
GENE2P_LEVEL = level2
GENE2P_OFFSET = 0x00
GENE2P_TOP = Eeprom_t
GENE2P_OMMI =
GENE2P_MASK = 0x00

GENE2P_E2P_TMPFILE = $(GENE2P_E2P_FILE:.e2p=.tmp)

ifeq ($(E2P_LIST_FOR_GENE2P),E2P_LIST_FOR_W_E2P)
	SRC_FILE_FOR_PP = __e2p__.c
	HDR_FILE_FOR_PP = e2p_stck.ho
endif

ifeq ($(E2P_LIST_FOR_GENE2P),E2P_LIST_FOR_W_E2P_STACK)
	SRC_FILE_FOR_PP = __e2p__stack__.c
	HDR_FILE_FOR_PP = e2p_cust.ho
endif

ifeq ($(E2P_LIST_FOR_GENE2P),E2P_LIST_FOR_W_E2P_STACK_FOR_CUSTOMER)
	SRC_FILE_FOR_PP = __e2p__stack_for_customer__.c
	HDR_FILE_FOR_PP = wm_e2p_stack.ho
endif

ifeq ($(E2P_LIST_FOR_GENE2P),E2P_LIST_FOR_W_E2P_LIB)
	SRC_FILE_FOR_PP = __e2p__lib__.c
	HDR_FILE_FOR_PP = wm_e2p_lib.ho
endif

ifeq ($(E2P_LIST_FOR_GENE2P),E2P_LIST_FOR_W_E2P_APP)
	SRC_FILE_FOR_PP = __e2p__app__.c
	HDR_FILE_FOR_PP = wm_e2p_app.ho
endif

ifeq ($(E2P_LIST_FOR_GENE2P),E2P_LIST_TO_CREATE_STACK)
	SRC_FILE_FOR_PP = __e2p__at__.c
	HDR_FILE_FOR_PP = e2p_stck.ho
endif

GENE2P_PP_FILE = $(SRC_FILE_FOR_PP:.c=.pp)
GENE2P_CSO = $(GENE2P_CSN:.csn=.cso)
GENE2P_CSN_HEADER = $(GENE2P_CSN:.csn=.h)


#------------------------------------------------------------------------------
#	Génération du fichier précompilé correspondant aux structures e2prom
#	Build the preprocess file corresponding to e2prom structures
#------------------------------------------------------------------------------

make_c_file_for_pp_process:
ifeq ($(E2P_LIST_FOR_GENE2P),E2P_LIST_FOR_W_E2P)
	#---------------------------------------
	# Create __e2p__.c file specific
	#---------------------------------------
	if [ -f $(HDR_FILE_FOR_PP) ] && [ -f e2p_cust.ho ];then\
		echo " #define __MOKA_DESCR_EEPROM__" > $(SRC_FILE_FOR_PP);\
		echo " #include \"$(HDR_FILE_FOR_PP)\"" >> $(SRC_FILE_FOR_PP);\
		echo " #include \"e2p_cust.ho\"" >> $(SRC_FILE_FOR_PP);\
	else\
		echo " ";\
		echo " Error : '$(HDR_FILE_FOR_PP)' or/and 'e2p_cust.ho', needed by GENE2P.EXE, doesn't exist!";\
		echo " Check the existence of these files in output directory";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : '$(HDR_FILE_FOR_PP)' or/and 'e2p_cust.ho', needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Check the existence of these files in output directory" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
	fi
else
ifeq ($(E2P_LIST_FOR_GENE2P),REGISTER_C)
	#---------------------------------------
	# Create __register__.c specific file
	#---------------------------------------
	if [ $(SRC_FILE_FOR_PP) = __register__.c ];then\
		echo "                                     " > $(SRC_FILE_FOR_PP);\
		echo " /* File created by SGT : $SGT_VER */" >> $(SRC_FILE_FOR_PP);\
		echo "                                     " >> $(SRC_FILE_FOR_PP);\
		echo " #ifdef __WHAT__                     " >> $(SRC_FILE_FOR_PP);\
		echo "	#include \"what.h\"                " >> $(SRC_FILE_FOR_PP);\
		echo " #else                               " >> $(SRC_FILE_FOR_PP);\
		echo "	#ifdef __ONE_C_V13__               " >> $(SRC_FILE_FOR_PP);\
		echo "		#include \"onec_13.h\"         " >> $(SRC_FILE_FOR_PP);\
		echo "	#else                              " >> $(SRC_FILE_FOR_PP);\
		echo "		#include \"onec.h\"            " >> $(SRC_FILE_FOR_PP);\
		echo "	#endif /* __ONE_C_V13__ */         " >> $(SRC_FILE_FOR_PP);\
		echo " #endif /* __WHAT__ */               " >> $(SRC_FILE_FOR_PP);\
	fi
else
	#---------------------------------------
	# Pre_process file creation : __e2p__<xxx>.pp
	# Manage other E2P lists for an Open MMI compatibility (Use ADD_E2P_XXX for w.e2p creation)
	#---------------------------------------
	if [ -f $(HDR_FILE_FOR_PP) ];then\
		echo " #define __MOKA_DESCR_EEPROM__" > $(SRC_FILE_FOR_PP);\
		echo " #include \"$(HDR_FILE_FOR_PP)\"" >> $(SRC_FILE_FOR_PP);\
	else\
		echo " ";\
		echo " Error : '$(HDR_FILE_FOR_PP)', needed by GENE2P.EXE, doesn't exist!";\
		echo " Check the existence of this file in output directory";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : '$(HDR_FILE_FOR_PP)', needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Check the existence of this file in output directory" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
	fi
endif
endif


make_pp_process :
	#---------------------------------------
	# Make a precompilation of SRC_FILE_FOR_PP file
	#---------------------------------------
	if [ -f $(SRC_FILE_FOR_PP) ];then\
		echo " Build $(GENE2P_PP_FILE)";\
		echo " Build $(GENE2P_PP_FILE)" >> $(STATUS_FILE);\
		export $(COMPILER_LICENSE);\
		$(CC) -E $(PP_OPTIONS) $(ERR_OPTIONS) -c $(SRC_FILE_FOR_PP) -o $(GENE2P_PP_FILE);\
		$(CAT) $(TMP_STATUS_FILE) >> $(STATUS_FILE);\
		$(CAT) $(TMP_STATUS_FILE);\
		$(RM) $(TMP_STATUS_FILE);\
		echo " ";\
		echo "---------------------------------------";\
		echo " ";\
		echo "---------------------------------------" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
	else\
		echo " ";\
		echo " Error : '$(SRC_FILE_FOR_PP)', needed by GCC, doesn't exist!";\
		echo " Check the existence of this file in output directory";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : '$(SRC_FILE_FOR_PP)', needed by GCC, doesn't exist!" >> $(STATUS_FILE);\
		echo " Check the existence of this file in output directory" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
	fi


#------------------------------------------------------------------------------
#	Génération des fichiers w*.e2p / w*.dwl / e2p*.h / e2p*.csn par gene2p
#	Build w*.e2p / w*.dwl / e2p*.h / e2p*.csn files with gene2p
#------------------------------------------------------------------------------
#---------------------------------------
# Copy e2p files in output directory
#---------------------------------------

copy_e2p_files :
	for I in $($(E2P_LIST_FOR_GENE2P));do\
		for J in $(PATH_E2P); do\
			if [ -f $$J/$$I ];then\
				$(CP) $$J/$$I $(OUT_DIR)/$$I;\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I";\
				break;\
			fi\
		done\
	done


create_w_e2p : copy_e2p_files
	#---------------------------------------
	# Concatens e2p files to w.e2p
	#---------------------------------------
	$(RM) $(GENE2P_E2P_FILE);\
	$(RM) $(GENE2P_E2P_TMPFILE);\
	$(CAT) $($(E2P_LIST_FOR_GENE2P)) >> $(GENE2P_E2P_TMPFILE);\
	#---------------------------------------
	# Check if pp file exist
	#---------------------------------------
	if ! [ -f $(GENE2P_PP_FILE) ];then\
		echo " ";\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
	#---------------------------------------
	# Manage E2P lists
	# Generate new w_<xxx>.e2p and w<xxx>.dwl, e2p_csn.csn and e2p.h
	#---------------------------------------
	$(RM) gene2p.trc;\
	$(GENE2P) -old $(OUT_DIR)/$(GENE2P_E2P_TMPFILE) -new $(OUT_DIR)/$(GENE2P_E2P_FILE) -s $(OUT_DIR)/$(GENE2P_PP_FILE) -offset $(GENE2P_OFFSET) -$(GENE2P_LEVEL) -dwl $(GENE2P_DWL_FILE) -h $(GENE2P_HEADER) -c $(GENE2P_CSN) -top $(GENE2P_TOP) $(GENE2P_OMMI) -mask $(GENE2P_MASK);\
	$(CAT) gene2p.trc >> $(STATUS_FILE);\
	$(RM) $(GENE2P_E2P_TMPFILE);\
	# Remove old e2p files
	echo " ";\
	echo "Remove temporary e2p files :";\
	echo " " >> $(STATUS_FILE);\
	echo "Remove temporary e2p files :" >> $(STATUS_FILE);\
	for I in $($(E2P_LIST_FOR_GENE2P));do\
		echo " Remove $(OUT_DIR)/$$I";\
		$(RM) $(OUT_DIR)/$$I;\
		echo " Remove $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
	done


#------------------------------------------------------------------------------
#	Génération du fichier de registre
#	Build the register file
#------------------------------------------------------------------------------
make_reg:
	# Notify on screen
	echo "... Uses GENE2P tool ...";\
	echo "... Analyze $(GENE2P_TOP) in $(SRC_FILE_FOR_PP) and generate $(GENE2P_OUT) ...";\
	# Notify in log file
	echo "... Uses GENE2P tool ..." >> $(STATUS_FILE);\
	echo "... Analyze $(GENE2P_TOP) in $(SRC_FILE_FOR_PP) and generate $(GENE2P_OUT) ..." >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	if [ -f $(GENE2P_PP_FILE) ];then\
		$(RM) gene2p.trc;\
		$(GENE2P) -s $(OUT_DIR)/$(GENE2P_PP_FILE) -top $(GENE2P_TOP) -ne -ncsn -reg $(GENE2P_OUT);\
		$(CAT) gene2p.trc >> $(STATUS_FILE);\
	else\
		echo " ";\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
	fi


#------------------------------------------------------------------------------
#	Conversion des fichiers e2p au format XMODEM (*.dwl)
#	Convert E2P files in XMODEM type (*.dwl)
#------------------------------------------------------------------------------

E2P_LIST = $(E2P_TO_DWL:%.e2p=%)

convert_e2p_to_dwl :
ifneq ($(E2P_TO_DWL),)
	# Notify on screen
	echo " ";\
	echo "... Convert E2P files to DWL forms ...";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Convert E2P files to DWL forms ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Convert all other *.e2p file in *.dwl format (do not create e2p_csn.csn)
	#---------------------------------------
	for I in $(E2P_TO_DWL); do\
		$(RM) $$I;\
	done
	for I in $(E2P_TO_DWL);do\
		for J in $(PATH_E2P); do\
			if [ -f $$J/$$I ];then\
				$(CP) $$J/$$I $(OUT_DIR)/$$I;\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I";\
				echo " Copy $$J/$$I $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
				break;\
			fi\
		done\
	done
	#---------------------------------------
	# Check if pp file exist
	#---------------------------------------
	if ! [ -f $(GENE2P_PP_FILE) ];then\
		echo " ";\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
	for I in $(E2P_LIST);do\
		$(RM) gene2p.trc;\
		echo "--------------- ";\
		echo " ";\
		echo " Compute $$I.dwl and Update $$I.e2p ";\
		echo "--------------- " >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		echo " Compute $$I.dwl and Update $$I.e2p" >> $(STATUS_FILE);\
		$(GENE2P) -old $$I.e2p -new $$I.tmp -s $(OUT_DIR)/$(GENE2P_PP_FILE) -dwl $$I.dwl -ncsn;\
		$(CAT) gene2p.trc >> $(STATUS_FILE);\
		$(MV) $$I.tmp $$I.e2p;\
	done
endif


convert_one_e2p_file_to_dwl :
	# Notify on screen
	echo " ";\
	echo "... Convert $(E2P_TO_DWL) file to DWL form ...";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Convert $(E2P_TO_DWL) file to DWL form ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Check if pp file exist
	#---------------------------------------
	if ! [ -f $(GENE2P_PP_FILE) ];then\
		echo " ";\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
	for I in $(E2P_LIST);do\
		$(RM) gene2p.trc;\
		echo "--------------- ";\
		echo " ";\
		echo " Compute $$I.dwl and Update $$I.e2p ";\
		echo "--------------- " >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		echo " Compute $$I.dwl and Update $$I.e2p" >> $(STATUS_FILE);\
		$(GENE2P) -old $$I.e2p -new $$I.tmp -s $(OUT_DIR)/$(GENE2P_PP_FILE) -dwl $$I.dwl -ncsn;\
		$(CAT) gene2p.trc >> $(STATUS_FILE);\
		$(MV) $$I.tmp $$I.e2p;\
	done


#---------------------------------------
#	Génère wp.e2p (fichier utilisé par l'équipe de production : activation du lien série et vitesse V24 à 115200 baud)
#	Create wp.e2p (file for production team : serial link on and V24 speed 115200)
#---------------------------------------
create_wp_e2p : copy_e2p_files
	# Notify on screen
	echo " ";\
	echo "... Create wp.e2p files for production team ...";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Create wp.e2p files for production team ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Concatens e2p files to wp_e2p.tmp
	#---------------------------------------
	$(RM) $(GENE2P_E2P_FILE);\
	$(RM) $(GENE2P_E2P_TMPFILE);\
	$(CAT) $($(E2P_LIST_FOR_GENE2P)) $(PATH_PRODUCT)/out/wp_stack.e2p >> $(GENE2P_E2P_TMPFILE);\
	# Find and concatens wp_xxx files to wp.tmp
	for I in $(PATH_E2P);do\
		if [ -f $$I/wp_cus.e2p ];then\
			$(CP) $$I/wp_cus.e2p $(OUT_DIR)/$$I;\
			echo " Copy $$I/wp_cus.e2p $(OUT_DIR)/$$I";\
			echo " Copy $$I/wp_cus.e2p $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
			$(CAT) $(GENE2P_E2P_TMPFILE) wp_cus.e2p >> $(GENE2P_E2P_TMPFILE);\
		fi\
	done\
	#---------------------------------------
	# Check if pp file exist
	#---------------------------------------
	if ! [ -f $(GENE2P_PP_FILE) ];then\
		echo " ";\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : $(GENE2P_PP_FILE), needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
	#---------------------------------------
	# Manage wp_e2p.tmp if needed and generate wp.e2p  (do not create e2p_csn.csn)
	#---------------------------------------
	$(RM) gene2p.trc;\
	$(GENE2P) -old $(OUT_DIR)/$(GENE2P_E2P_TMPFILE) -new $(OUT_DIR)/$(GENE2P_E2P_FILE) -s $(OUT_DIR)/$(GENE2P_PP_FILE) -dwl $(GENE2P_DWL_FILE) -ncsn;\
	$(CAT) gene2p.trc >> $(STATUS_FILE);\
	$(RM) $(GENE2P_E2P_TMPFILE);\
	# Remove old e2p files
	echo " ";\
	echo "Remove temporary e2p files :";\
	echo " " >> $(STATUS_FILE);\
	echo "Remove temporary e2p files :" >> $(STATUS_FILE);\
	for I in $($(E2P_LIST_FOR_GENE2P));do\
		$(RM) $(OUT_DIR)/$$I;\
		echo " Remove $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
		echo " Remove $(OUT_DIR)/$$I";\
	done
	if ! [ -f $(OUT_DIR)/wp_cus.e2p ];then\
		echo " Remove $(OUT_DIR)/wp_cus.e2p";\
		$(RM) $(OUT_DIR)/wp_cus.e2p;\
		echo " Remove $(OUT_DIR)/wp_cus.e2p" >> $(STATUS_FILE);\
	fi
	if ! [ -f $(OUT_DIR)/wp_stack.e2p ];then\
		echo " Remove $(OUT_DIR)/wp_stack.e2p";\
		$(RM) $(OUT_DIR)/wp_stack.e2p;\
		echo " Remove $(OUT_DIR)/wp_stack.e2p" >> $(STATUS_FILE);\
	fi


#---------------------------------------
#	Génère des fichiers e2p à partir de la liste E2P_LIST_TO_CREATE
#	Create some e2p files from E2P_LIST_TO_CREATE list
#
#   WARNING : This is a AT specific rule -> Cf create_e2p -le2p
#---------------------------------------
ifneq ($(E2P_LIST_TO_CREATE_STACK),)
create_at_e2p_files : make_c_file_for_pp_process make_pp_process
else
create_at_e2p_files :
endif	# Notify on screen
	echo " ";\
	echo "... Create some e2p files ...";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Create some e2p files ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Check if pp file exist then process the list
	#---------------------------------------
ifneq ($(E2P_LIST_TO_CREATE),)
	if ! [ -f __e2p__.pp ];then\
		echo " ";\
		echo " Error : __e2p__.pp, needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : __e2p__.pp, needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
	for I in $(E2P_LIST_TO_CREATE);do\
		echo " ";\
		echo "---------------------------------------";\
		echo "... Create $$I.e2p file from E2P_LIST_FOR_$$I ...";\
		echo " " >> $(STATUS_FILE);\
		echo "---------------------------------------" >> $(STATUS_FILE);\
		echo "... Create $$I.e2p file from E2P_LIST_FOR_$$I ..." >> $(STATUS_FILE);\
		$(RM) $$I.e2p;\
		$(RM) $$I.tmp;\
		$(MANAGE_E2P_CMD) -copy E2P_LIST_FOR_$$I $$I $(TARGET);\
		$(GENE2P) -old $(OUT_DIR)/$$I.tmp -new $(OUT_DIR)/$$I.e2p -dwl $(OUT_DIR)/$$I.dwl -s $(OUT_DIR)/__e2p__.pp -h $(OUT_DIR)/$$I_tmp.h -ncsn;\
		$(CAT) gene2p.trc >> $(STATUS_FILE);\
		$(RM) gene2p.trc;\
		$(RM) $(OUT_DIR)/$$I_tmp.h;\
		$(RM) $$I.tmp;\
		$(MANAGE_E2P_CMD) -del E2P_LIST_FOR_$$I $$I $(TARGET);\
	done
endif
ifneq ($(E2P_LIST_TO_CREATE_CUS),)
	if ! [ -f __e2p__lib__.pp ];then\
		echo " ";\
		echo " Error : __e2p__lib__.pp, needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : __e2p__lib__.pp, needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
	for I in $(E2P_LIST_TO_CREATE_CUS);do\
		echo " ";\
		echo "---------------------------------------";\
		echo "... Create $$I.e2p file from E2P_LIST_FOR_CUS_$$I ...";\
		echo " " >> $(STATUS_FILE);\
		echo "---------------------------------------" >> $(STATUS_FILE);\
		echo "... Create $$I.e2p file from E2P_LIST_FOR_CUS_$$I ..." >> $(STATUS_FILE);\
		$(RM) $$I.e2p;\
		$(RM) $$I.tmp;\
		$(MANAGE_E2P_CMD) -copy E2P_LIST_FOR_CUS_$$I $$I $(TARGET);\
		$(GENE2P) -old $(OUT_DIR)/$$I.tmp -new $(OUT_DIR)/$$I.e2p -dwl $(OUT_DIR)/$$I.dwl -s $(OUT_DIR)/__e2p__lib__.pp -h $(OUT_DIR)/$$I_tmp.h -top E2pLib_t -offset $(ADD_E2P_LIB) -$(GENE2P_LEVEL) -ncsn;\
		$(CAT) gene2p.trc >> $(STATUS_FILE);\
		$(RM) gene2p.trc;\
		$(RM) $(OUT_DIR)/$$I_tmp.h;\
		$(RM) $$I.tmp;\
		$(MANAGE_E2P_CMD) -del E2P_LIST_FOR_CUS_$$I $$I $(TARGET);\
	done
endif	
ifneq ($(E2P_LIST_TO_CREATE_STACK),)
	if ! [ -f __e2p__at__.pp ];then\
		echo " ";\
		echo " Error : __e2p__at__.pp, needed by GENE2P.EXE, doesn't exist!";\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : __e2p__at__.pp, needed by GENE2P.EXE, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'make_pp' SGT rule or 'create_pp' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
	for I in $(E2P_LIST_TO_CREATE_STACK);do\
		echo " ";\
		echo "---------------------------------------";\
		echo "... Create $$I.e2p file from E2P_LIST_FOR_STACK_$$I ...";\
		echo " " >> $(STATUS_FILE);\
		echo "---------------------------------------" >> $(STATUS_FILE);\
		echo "... Create $$I.e2p file from E2P_LIST_FOR_STACK_$$I ..." >> $(STATUS_FILE);\
		$(RM) $$I.e2p;\
		$(RM) $$I.tmp;\
		$(MANAGE_E2P_CMD) -copy E2P_LIST_FOR_STACK_$$I $$I $(TARGET);\
		$(GENE2P) -old $(OUT_DIR)/$$I.tmp -new $(OUT_DIR)/$$I.e2p -dwl $(OUT_DIR)/$$I.dwl -s $(OUT_DIR)/__e2p__at__.pp -h $(OUT_DIR)/$$I_tmp.h -top E2pStck_t -offset $(GENE2P_OFFSET) -$(GENE2P_LEVEL) -ncsn;\
		$(CAT) gene2p.trc >> $(STATUS_FILE);\
		$(RM) gene2p.trc;\
		$(RM) $(OUT_DIR)/$$I_tmp.h;\
		$(RM) $$I.tmp;\
		$(MANAGE_E2P_CMD) -del E2P_LIST_FOR_STACK_$$I $$I $(TARGET);\
	done
endif	


concaten_e2p_files :
		$(CAT) $($(E2P_LIST_FOR_GENE2P)) > $(GENE2P_E2P_TMPFILE)

remove_e2p_files :
	# Remove old e2p files
	echo " ";\
	echo "Remove temporary e2p files :";\
	echo " " >> $(STATUS_FILE);\
	echo "Remove temporary e2p files :" >> $(STATUS_FILE);\
	for I in $($(E2P_LIST_FOR_GENE2P));do\
		echo " Remove $(OUT_DIR)/$$I";\
		$(RM) $(OUT_DIR)/$$I;\
		echo " Remove $(OUT_DIR)/$$I" >> $(STATUS_FILE);\
	done


#---------------------------------------
#	Nettoye les fichiers générés par GENE2P
#	Clean all files generated by GENE2P
#---------------------------------------
clean_e2p :
	# Remove e2p files
ifneq ($(E2P_LIST_TO_CREATE),)
	for I in $(E2P_LIST_TO_CREATE);do\
		echo " Remove $(OUT_DIR)/$$I.e2p";\
		echo " Remove $(OUT_DIR)/$$I.e2p" >> $(STATUS_FILE);\
		$(RM) $$I.e2p;\
		echo " Remove $(OUT_DIR)/$$I.dwl";\
		echo " Remove $(OUT_DIR)/$$I.dwl" >> $(STATUS_FILE);\
		$(RM) $$I.dwl;\
	done
endif
ifneq ($(E2P_LIST_TO_CREATE_CUS),)
	for I in $(E2P_LIST_TO_CREATE_CUS);do\
		echo " Remove $(OUT_DIR)/$$I.e2p";\
		echo " Remove $(OUT_DIR)/$$I.e2p" >> $(STATUS_FILE);\
		$(RM) $$I.e2p;\
		echo " Remove $(OUT_DIR)/$$I.dwl";\
		echo " Remove $(OUT_DIR)/$$I.dwl" >> $(STATUS_FILE);\
		$(RM) $$I.dwl;\
	done
endif
ifneq ($(E2P_LIST_TO_CREATE_STACK),)
	for I in $(E2P_LIST_TO_CREATE_STACK);do\
		echo " Remove $(OUT_DIR)/$$I.e2p";\
		echo " Remove $(OUT_DIR)/$$I.e2p" >> $(STATUS_FILE);\
		$(RM) $$I.e2p;\
		echo " Remove $(OUT_DIR)/$$I.dwl";\
		echo " Remove $(OUT_DIR)/$$I.dwl" >> $(STATUS_FILE);\
		$(RM) $$I.dwl;\
	done
	$(RM) $(OUT_DIR)/__e2p__at__.pp;\
	echo " Remove $(OUT_DIR)/__e2p__at__.pp";\
	echo " Remove $(OUT_DIR)/__e2p__at__.pp" >> $(STATUS_FILE);\
	$(RM) $(OUT_DIR)/__e2p__at__.c;\
	echo " Remove $(OUT_DIR)/__e2p__at__.c";\
	echo " Remove $(OUT_DIR)/__e2p__at__.c" >> $(STATUS_FILE)
endif
	# Remove pp file
	echo " Remove $(OUT_DIR)/$(GENE2P_PP_FILE)";\
	echo " Remove $(OUT_DIR)/$(GENE2P_PP_FILE)" >> $(STATUS_FILE);\
	$(RM) $(GENE2P_PP_FILE);\
	# Remove source file used for pp
	echo " Remove $(OUT_DIR)/$(SRC_FILE_FOR_PP)";\
	echo " Remove $(OUT_DIR)/$(SRC_FILE_FOR_PP)" >> $(STATUS_FILE);\
	$(RM) $(SRC_FILE_FOR_PP);\
	# Remove e2p file
	echo " Remove $(OUT_DIR)/$(GENE2P_E2P_FILE)";\
	echo " Remove $(OUT_DIR)/$(GENE2P_E2P_FILE)" >> $(STATUS_FILE);\
	$(RM) $(GENE2P_E2P_FILE);\
	# Remove dwl file
	echo " Remove $(OUT_DIR)/$(GENE2P_DWL_FILE)";\
	echo " Remove $(OUT_DIR)/$(GENE2P_DWL_FILE)" >> $(STATUS_FILE);\
	$(RM) $(GENE2P_DWL_FILE);\
	# Remove header file
	echo " Remove $(OUT_DIR)/$(GENE2P_HEADER)";\
	echo " Remove $(OUT_DIR)/$(GENE2P_HEADER)" >> $(STATUS_FILE);\
	$(RM) $(GENE2P_HEADER);\
	# Remove csn file
	echo " Remove $(OUT_DIR)/$(GENE2P_CSN)";\
	echo " Remove $(OUT_DIR)/$(GENE2P_CSN)" >> $(STATUS_FILE);\
	$(RM) $(GENE2P_CSN);\
	# Remove header file from csn
	echo " Remove $(OUT_DIR)/$(GENE2P_CSN_HEADER)";\
	echo " Remove $(OUT_DIR)/$(GENE2P_CSN_HEADER)" >> $(STATUS_FILE);\
	$(RM) $(GENE2P_CSN_HEADER);\
	# Remove cso file from csn
	echo " Remove $(OUT_DIR)/$(GENE2P_CSO)";\
	echo " Remove $(OUT_DIR)/$(GENE2P_CSO)" >> $(STATUS_FILE);\
	$(RM) $(GENE2P_CSO)


#------------------------------------------------------------------------------
#	point d'entrée de l'utilisation de gene2p
#	start rule for gene2p use
#------------------------------------------------------------------------------
use_gen2ep: $(GENE2P_RULE)
	#---------------------------------------
	# Start process
	#---------------------------------------
	$(RM) gene2p.trc;\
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
