#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:45:16  $
# 

# ****************************************************************************
# *  File    : $Workfile:   rules.mak  $       $Revision:   1.16  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Definition of main rules                                    *
# *                                                                          *
# *  Contents:                                                               *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *                                                                          *
# *  Changes    :                                                            *
# *--------------------------------------------------------------------------*
# *  Version PVCS  | Date           | Author |   Modification                 *
# *--------------------------------------------------------------------------*
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\rules.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.16           | Minor syntax correction            
# ----------+--------+----------------+-------------------------------------
#  02.03.04 | gde    | 1.15           | Manage CPP extension files as C fil
#           |        |                | es                                 
# ----------+--------+----------------+-------------------------------------
#  05.11.03 | gde    | 1.14           | Make the output scenario C file gen
#           |        |                | eric via the SCE_MMI_FILE variable 
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.13           | Update clean rules for binary log f
#           |        |                | iles                               
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.12           | Support GCC ARM for Open AT Improve
#           |        |                |  CSN management                    
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.11           | Improve dependancies on scenario Im
#           |        |                | prove clean rules                  
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.10           | Update the display rules Unify 'Crl
#           |        |                | f' command for CYGWIN and LINUX    
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.9            | Update comments                    
# ----------+--------+----------------+-------------------------------------
#  19.12.02 | gde    | 1.8            | Remove ";" characters in compiler c
#           |        |                | ommand line                        
# ----------+--------+----------------+-------------------------------------
#  18.12.02 | gde    | 1.7            | Update the compiler rules          
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.6            | Miscellaneous update               
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.5            | Manage CSN files                   
# ----------+--------+----------------+-------------------------------------
#  27.08.02 | gde    | 1.4            | Add comment                        
# ----------+--------+----------------+-------------------------------------
#  15.07.02 | gde    | 1.3            | Updates somes variables and rules  
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.2   Jun 14 2002 18:04:42   gde
# Creation of SGT v1.1.1
# 
#    Rev 1.1   Apr 22 2002 19:03:48   gde
# Coeur de SGT. Makefile au standard GNU
# 
#    Rev 1.0   Jan 29 2002 15:22:02   gde
# Initial revision.
# 
# 5     23/07/01 16:45 Gde
# Mise à jour de la procedure d'archive
# Mise à jour de l'édition des liens
# 
# 4     16/07/01 10:49 Gde
# Creation of the new generation chain for the WAVECOM embeded soft
# ****************************************************************************




.SUFFIXES : .asm .s .c .cpp .i .h .o .flt

VPATH = $(OUT_DIR:%=:%)



#---------------------------------------
#	Affichage de variables
#	Display some variables
#---------------------------------------
display_preprocess:
		echo "Compiler keyword : $(COMPILER)";\
		echo " work directory : ";\
		pwd;\
		echo "----------------------";\
		echo "Preprocess flags:";\
		for I in $(PP_OPTIONS); do echo "     $$I"; done
		echo "----------------------"

display_compiler:
		echo "Compiler keyword : $(COMPILER)";\
		echo " work directory : ";\
		pwd;\
		echo "----------------------";\
		echo "Compiler C: $(CC)";\
		echo "Compiling C flags:";\
		for I in $(CFLAGS); do echo "     $$I"; done
		echo "----------------------";\
		echo "Compiler ASM: $(AS)";\
		echo "Compiling ASM flags:";\
		for I in $(ASFLAGS); do echo "     $$I"; done
		echo "----------------------"

display_linker:
		echo "Compiler keyword : $(COMPILER)";\
		echo " work directory : ";\
		pwd;\
		echo "----------------------";\
		echo "Linker : $(LINK_GEN)";\
		echo "Linking flags in $(MAK_DIR)/$(COMPILER)_link.opt :";\
		if [ -f $(MAK_DIR)/$(COMPILER)_link.opt ];then\
			sed -e "s/\(.*\)/     \1/g" $(MAK_DIR)/$(COMPILER)_link.opt;\
		else\
			echo "$(MAK_DIR)/$(COMPILER)_link.opt not found !";\
		fi
		echo "----------------------";\
		echo "Linker command line :";\
		echo "  *.bin : $(LINK_PROLIB)";\
		echo "  *.64k : $(LINK_PRO64K)";\
		echo "----------------------"

display_variable:
		echo " work directory : ";\
		pwd;\
		echo "----------------------";\
		echo " $(SGT_INPUT_VAR) :";\
		for I in $($(SGT_INPUT_VAR)); do echo "		$$I"; done
		echo "----------------------"

#---------------------------------------
#	Création des fichiers O à partir de sources C
#	Creation of object files with sources ones
#---------------------------------------
# Automatic rule
.c.o:
	# Notify on screen
	echo "... Compiling $<";\
	echo " ";\
	# Notify in log file
	echo "... Compiling $<" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Start process
	# and define before the licence file if needed
	export $(COMPILER_LICENSE);\
	$(CC) $(PP_OPTIONS) $(CFLAGS) $(SUFFIXE_C_OPTIONS)
	# Be careful ! Do not put a ; character at the end of the compiler command line !!!
	$(CAT) $(TMP_STATUS_FILE) >> $(STATUS_FILE);\
	$(CAT) $(TMP_STATUS_FILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


#---------------------------------------
#	Création des fichiers O à partir de sources CPP
#	Creation of object files with sources ones
#---------------------------------------
# Automatic rule
.cpp.o:
	# Notify on screen
	echo "... Compiling $<";\
	echo " ";\
	# Notify in log file
	echo "... Compiling $<" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Start process
	# and define before the licence file if needed
	export $(COMPILER_LICENSE);\
	$(CC) $(PP_OPTIONS) $(CFLAGS) $(SUFFIXE_CPP_OPTIONS)
	# Be careful ! Do not put a ; character at the end of the compiler command line !!!
	$(CAT) $(TMP_STATUS_FILE) >> $(STATUS_FILE);\
	$(CAT) $(TMP_STATUS_FILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


#---------------------------------------
#	Création des fichiers O à partir de sources ASM
#	Creation of object files with assembler sources ones
#---------------------------------------
# Automatic rule
.asm.o:
	# Notify on screen
	echo "... Compiling $<";\
	echo " ";\
	# Notify in log file
	echo "... Compiling $<" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Start process
	export $(COMPILER_LICENSE);\
	$(AS) $(ASFLAGS) $(SUFFIXE_ASM_OPTIONS)
	# Be careful ! Do not put a ; character at the end of the compiler command line !!!
	$(CAT) $(TMP_STATUS_FILE) >> $(STATUS_FILE);\
	$(CAT) $(TMP_STATUS_FILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


.s.o:
	# Notify on screen
	echo "... Compiling $<";\
	echo " ";\
	# Notify in log file
	echo "... Compiling $<" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	# Start process
	export $(COMPILER_LICENSE);\
	$(AS) $(ASFLAGS) $(SUFFIXE_ASM_OPTIONS)
	# Be careful ! Do not put a ; character at the end of the compiler command line !!!
	$(CAT) $(TMP_STATUS_FILE) >> $(STATUS_FILE);\
	$(CAT) $(TMP_STATUS_FILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


#---------------------------------------
#	Création d'un fichier O à partir d'un source C/ASM
#	Creation of an object file with a C/ASM source file
#---------------------------------------
# Manual rule

OBJECT_FILE=$(basename $(SRC_FILE)).o

do_before_compile_file:
	$(RM) $(OBJECT_FILE)


compile_file: do_before_compile_file $(OBJECT_FILE)
	$(RM) $(TMP_STATUS_FILE)
	# Make sure that STATUS_FILE is in dos mode
	$(CRLF) -d $(STATUS_FILE)


#---------------------------------------
#	Régles de nettoyage du répertoire de sortie
#	Cleaning rules for output directory
#---------------------------------------
LST_FILES_LIST = $(SRC_C_LIST:.c=.lst) $(SRC_CPP_LIST:.cpp=.lst) $(CSN_LIST_REF:.csn=.lst) $(CSN_LIST_REF:.csn=_gdc.lst)
CSO_LIST = $(CSN_LIST_REF:.csn=.cso)
GPP_LIST = $(CSN_LIST_REF:.csn=.gpp)
CSN_H_LIST = $(SRC_CSN_LIST:.csn=.h) $(SRC_CSN_LIST:.csn=_gdc.h)
CSN_C_LIST = $(SRC_CSN_LIST:.csn=.c) $(SRC_CSN_LIST:.csn=_gdc.c)
TMP_CSN_H_LIST = $(CSN_H_LIST:%=$(CSN_OUT)/%)
TMP_CSN_C_LIST = $(CSN_C_LIST:%=$(CSN_OUT)/%)

clean :
		echo " ";\
		echo "---------------------------------------";\
		echo "Cleaning object files          (*.o)";\
		$(RM) $(OBJ_LIST)
ifeq ($(PROCESS),bin)
		echo "Cleaning binary files          (*.bin / *.axf / *.elf / *.wpb / s*, m*)"
		$(RM) $(OUT_DIR)/*.bin;\
		$(RM) $(OUT_DIR)/*.sgt;\
		$(RM) $(OUT_DIR)/*.elf;\
		$(RM) $(OUT_DIR)/*.axf;\
		$(RM) $(TARGET)_axf.zip;\
		$(RM) pro-64k_axf.zip;\
		$(RM) $(OUT_DIR)/*.wpb;\
		$(RM) $(OUT_DIR)/$(TARGET).dwl;\
		$(RM) $(OUT_DIR)/s;\
		$(RM) $(OUT_DIR)/s64k;\
		$(RM) $(OUT_DIR)/m;\
		$(RM) $(OUT_DIR)/m64k;\
		$(RM) $(OUT_DIR)/$(TARGET).dwl;\
		echo "Remove TMT resources in $(OUT_DIR)/$(TMT_DIR)";\
		$(RM) -R $(OUT_DIR)/$(TMT_DIR);\
		echo "Cleaning status files report   (*.log)";\
		$(RM) $(STATUS_FILE);\
		$(RM) $(TARGET)_bin.log;\
		$(RM) pro-64k_bin.log
else
		echo "Cleaning libraries files       (*.lib)"
		$(RM) $(OUT_DIR)/$(TARGET).lib;\
		echo "Cleaning status files report   (*.log)";\
		$(RM) $(STATUS_FILE)
endif
		echo "Cleaning errors files          (*.lst / *.err / *.gpp)"
		$(RM) $(GPP_LIST);\
		$(RM) $(LST_FILES_LIST);\
		$(RM) $(OUT_DIR)/*.err;\
		echo " "

tmp_clean:
		echo " ";\
		echo "---------------------------------------";\
		echo "Cleaning temporary files       (*.tmp / *.trc)";\
		$(RM) $(OUT_DIR)/*.tmp;\
		$(RM) $(OUT_DIR)/*.OUT;\
		$(RM) $(OUT_DIR)/*.trc;\
		echo " "

dep_clean:
		echo " ";\
		echo "---------------------------------------";\
		echo "Cleaning sources list file     ($(SOURCE_FILE))";\
		echo "                               ($(CSN_SOURCE_FILE))";\
		$(RM) $(SOURCE_FILE);\
		$(RM) $(CSN_SOURCE_FILE);\
		echo "Cleaning filtering file        ($(FILTRE_FILE))";\
		$(RM) $(FILTRE_FILE);\
		echo "Cleaning dependencies file     ($(DEPFILE))";\
		echo "                               ($(OUT_DIR)/$(TARGET)_asm.dep";\
		echo "                               ($(SCE_DEPFILE))";\
		echo "                               ($(CSN_DEPFILE))";\
		$(RM) $(DEPFILE);\
		$(RM) $(OUT_DIR)/$(TARGET)_asm.dep;\
		$(RM) $(SCE_DEPFILE);\
		$(RM) $(CSN_DEPFILE);\
		echo " "

src_clean:
		echo " ";\
		echo "---------------------------------------";\
		echo "Deleting local sources files   (*.c/*.cpp)";\
		$(RM) $(SRC_CPP_LIST);\
		$(RM) $(SRC_C_LIST);\
		$(RM) $(CSN_C_LIST)
ifneq ($(SRC_CSN_LIST),)
		$(RM) $(TMP_CSN_C_LIST)
endif
		echo "Deleting local assembler files (*.asm)"
		$(RM) $(SRC_ASM_LIST);\
		echo "Deleting local header files    (*.h*, *.i)";\
		$(RM) $(SRC_H_LIST);\
		$(RM) $(CSN_H_LIST)
ifneq ($(SRC_CSN_LIST),)
		$(RM) $(TMP_CSN_H_LIST)
endif
		echo "Deleting mmi scenarii if exist (*.sce)"
		$(RM) $(SRC_MMI_SCENARIO_LIST);\
		$(RM) $(OUT_DIR)/ysc;\
		$(RM) $(OUT_DIR)/ysc.exe;\
		$(RM) $(OUT_DIR)/ysc.cfg;\
		echo "Deleting all csn1 description files if exist (*.csn, *.cso)";\
		$(RM) $(CSO_LIST);\
		$(RM) $(SRC_CSN_LIST);\
		$(RM) $(CSN_LIST_REF);\
		echo " "

all_clean:clean tmp_clean src_clean dep_clean

#---------------------------------------
#	Affichage d'un message d'aide
#	Display a short help message
#---------------------------------------
help:
		@echo " "
		@echo " "
		@echo "-------------------------------------------------------------------------------"
		@echo "|               Wavecom GSM Compilation environment   $(SGT_VER)                  |"
		@echo "|                                                                             |"
		@echo "| Usage : Go to output directory and type :                                   |"
		@echo "|         make -f ../mak/gen.mak TARGET=<FILE> [RULE]                         |"
		@echo "|                                                                             |"
		@echo "| FILE :  Name of the makefile of the target (ex fax, mmi, ...)               |"
		@echo "|                                                                             |"
		@echo "| RULE :  compile_sce   Compile SRC_MMI_SCENARIO_LIST list to <SCE_MMI_FILE>  |"
		@echo "|         build_csn     Compile SRC_CSN_LIST list to C files                  |"
		@echo "|         depend        Built the dependency tree for current library         |"
		@echo "|         filtering     Built the filtering file from the dependency one      |"
		@echo "|         make_library  Creating the current library                          |"
		@echo "|         make_all_bin  Generate all binary files                             |"
		@echo "|         make_e2p      Generate W.E2P and W.DWL files                        |"
		@echo "|         make_csn1     Generate e2p_csn.csn and e2p_csn.cso                  |"
		@echo "|         make_tmt      Generate Totem directory                              |"
		@echo "|         make_e2p_to_dwl Convert some E2P files to DWL format                |"
		@echo "-------------------------------------------------------------------------------"
		@echo "|         help          display this help text                                |"
		@echo "|         clean         delete the object, library and *.bin files            |"
		@echo "|         src_clean     delete all sources files (c/h*/asm/i/sce) of the lib  |"
		@echo "|         dep_clean     delete filtering and dependency                       |"
		@echo "|         all_clean     launch src_clean, dep_clean and clean rules           |"
		@echo "-------------------------------------------------------------------------------"
		@echo "|      Copyright WAVECOM S.A. 2001-2003 (c)    http://www.wavecom.com         |"
		@echo "-------------------------------------------------------------------------------"

#---------------------------------------
#	Inclusion des listes et règles de construction des fichiers sources
#	Include list and rules for sources files construction
#---------------------------------------

DEPENDENCIES=OFF
SCE_LIST_REF =

# include rules of construction of all needed files for the current library
ifeq ($(DEPENDENCIES),ON)
	-include $(FILTRE_FILE)
ifneq ($(SRC_MMI_SCENARIO_LIST),)
	-include $(SCE_DEPFILE)
endif
ifneq ($(SRC_CSN_LIST),)
	-include $(CSN_DEPFILE)
endif
endif

# include tmp csn source file if exist (uses only if build_csn_files rule is called. cf makecsn.mak)
ifneq ($(SRC_CSN_LIST),)
	-include $(CSN_SOURCE_FILE)
endif

# include list of all header files for the current library
-include $(SOURCE_FILE)

ifneq ($(SRC_MMI_SCENARIO_LIST),)

rm_sce_c_file :
	$(RM) $(OUT_DIR)/$(SCE_MMI_FILE)

$(SCE_MMI_FILE) : $(SCE_LIST_REF) rm_sce_c_file
	make -f $(MAK_DIR)/gen.mak TARGET=$(TARGET) MAKEFILE=makesce.mak SCE_RULE=compile_scenarii make_sce
endif
