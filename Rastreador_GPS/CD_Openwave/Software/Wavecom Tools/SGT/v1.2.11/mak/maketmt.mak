#  Important : This software is protected by Copyright and the information
#              contained herein is confidential. Distribution, reproduction
#              as well as exploitation and transmission of its contents is
#              not allowed except if expressly permitted. Infringments
#              result in damage claims.
#              Copyright Wavecom S.A. (c) $Date:   Apr 21 2004 13:44:28  $
# 

# ****************************************************************************
# *  File    : $Workfile:   maketmt.mak  $       $Revision:   1.14  $
# *--------------------------------------------------------------------------*
# *  Scope   :   Create TMT tree for TMT (ex-MOKA) application               *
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
# $LogWavecom: U:\projet\tools\pvcsarch\archives\Devel\Multipf\Tatoo\sgt\mak\maketmt.mak-arc $
# --------------------------------------------------------------------------
#  Date     | Author | Revision       | Description
# ----------+--------+----------------+-------------------------------------
#  21.04.04 | gde    | 1.14           | Add 'sys_ftr.ho' in TMT directory f
#           |        |                | or OPEN AT compatibility           
# ----------+--------+----------------+-------------------------------------
#  18.12.03 | gde    | 1.13           | Recovery binary information and put
#           |        |                |  them to TMT archive. Build a xxx_6
#           |        |                | 4k.wks for AT customers            
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.12           | Fixed remtrace_full.csv generation 
# ----------+--------+----------------+-------------------------------------
#  14.10.03 | gde    | 1.11           | When replacing \out\tmt\remtrace_fu
#           |        |                | ll.csv, check it is read/write allo
#           |        |                | wed                                
# ----------+--------+----------------+-------------------------------------
#  03.07.03 | gde    | 1.10           | Possibility to inhibe E2P managemen
#           |        |                | t                                  
# ----------+--------+----------------+-------------------------------------
#  22.04.03 | gde    | 1.9            | Improve TMT resources creation Add 
#           |        |                | clean_tmt rule Add specific client 
#           |        |                | rule : only_zip_tmt                
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.8            | Update 'Date' field in header file 
# ----------+--------+----------------+-------------------------------------
#  03.03.03 | gde    | 1.7            | Add the stack number in the TMT arc
#           |        |                | hive                               
# ----------+--------+----------------+-------------------------------------
#  22.01.03 | gde    | 1.6            | Fixes remtrace_full.csv integration
#           |        |                |  to TMT archive                    
# ----------+--------+----------------+-------------------------------------
#  15.11.02 | gde    | 1.5            | Corrects 'remtrace' files concatena
#           |        |                | tion                               
# ----------+--------+----------------+-------------------------------------
#  21.10.02 | gde    | 1.4            | Add error messages and update remtr
#           |        |                | ace management                     
# ----------+--------+----------------+-------------------------------------
#  14.10.02 | gde    | 1.3            | Add backtraces files to TMT directo
#           |        |                | ry                                 
# ----------+--------+----------------+-------------------------------------
#  26.08.02 | gde    | 1.2            | Modify E2P managing for Open-MMI   
# ----------+--------+----------------+-------------------------------------
# 
#    Rev 1.1   Jun 14 2002 18:04:42   gde
# Creation of SGT v1.1.1
# 
#    Rev 1.0   Apr 22 2002 19:03:18   gde
# Initial revision.
# 
# ****************************************************************************




#------------------------------------------------------------------------------
#	Récupération de fichiers pour TMT (ex-MOKA)
#	Get some files for TMT application
#------------------------------------------------------------------------------
TMT_DIR=tmt
ZIP_TMT_FILE=zip_tmt
TMP_TMT_STATUS_FILE = $(OUT_DIR)/$(TMT_DIR)/$(ZIP_TMT_FILE).log
TMP_COMMENT_FILE = $(OUT_DIR)/$(TMT_DIR)/$(ZIP_TMT_FILE).tmp

MAKE_64K_WKS=OFF
WKSFILE=$(NAME_DIR).wks
WKSFILE_64K=$(NAME_DIR)_64k.wks
TMT_TEMPLATE_PATH=$(SGT_DIR)/template/tmt/$(TMT_TYPE)
WKS_TEMPLATE=$(TMT_TEMPLATE_PATH)/default.wks

CONFIG_TMT_FILES = \
			DiagnoseTips.ini \
			MokaWatches.ini \
			RemoteDefs.ini

SYMBOL_TMT_FILES = \
			e2p.h \
			s \
			s64k

# sys_ftr.ho : used by Open AT
# wm_ftr.ho  : used by Open MMI
MISC_TMT_FILES = \
			e2p_csn.cso \
			sys_ftr.ho \
			wm_ftr.ho \
			remtrace.csv \
			backtraces.axf \
			backtraces64k.axf


make_tmt :
ifeq ($(MANAGE_E2P),ON)
	#---------------------------------------
	# Check if e2p.h exist
	#---------------------------------------
	if ! [ -f e2p.h ];then\
		echo " ";\
		echo " Error : e2p.h, needed for TMT resources, doesn't exist!";\
		echo " Call 'create_e2p' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : e2p.h, needed for TMT resources, doesn't exist!" >> $(STATUS_FILE);\
		echo " Call 'create_e2p' script to create it" >> $(STATUS_FILE);\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi;\
	#---------------------------------------
	# Check if e2p_csn.cso exist
	#---------------------------------------
	if ! [ -f e2p_csn.cso ];then\
		echo " ";\
		echo " Error : e2p_csn.cso, needed for TMT resources, doesn't exist!";\
		echo " Call 'create_e2p -cso' script to create it";\
		echo " ";\
		echo " " >> $(STATUS_FILE);\
		echo " Error : e2p_csn.cso, needed for TMT resources, doesn't exist!";\
		echo " Call 'create_e2p -cso' script to create it";\
		echo " " >> $(STATUS_FILE);\
		exit;\
	fi
endif
	# Notify on screen
	echo " "
	echo "... Make TMT directory ...";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "... Make TMT directory ..." >> $(STATUS_FILE);\
	date >> $(STATUS_FILE);\
	#---------------------------------------
	# Start process
	#---------------------------------------
	# Copy some files, in tmt directory
	echo " ";\
	$(MD) $(TMT_DIR);\
	for I in $(MISC_TMT_FILES);do\
		if [ -f $(OUT_DIR)/$$I ];then\
			echo " Make links $(OUT_DIR)/$$I $(OUT_DIR)/$(TMT_DIR)/$$I";\
			$(CP_LN) $(OUT_DIR)/$$I $(OUT_DIR)/$(TMT_DIR)/$$I;\
			echo " Make links $(OUT_DIR)/$$I $(OUT_DIR)/$(TMT_DIR)/$$I" >> $(STATUS_FILE);\
		fi\
	done;\
	echo " ";\
	$(MD) ./$(TMT_DIR)/symbolfiles;\
	for I in $(SYMBOL_TMT_FILES);do\
		if [ -f $(OUT_DIR)/$$I ];then\
			echo " Make links $(OUT_DIR)/$$I $(OUT_DIR)/$(TMT_DIR)/symbolfiles/$$I";\
			$(CP_LN) $(OUT_DIR)/$$I $(OUT_DIR)/$(TMT_DIR)/symbolfiles/$$I;\
			echo " Make links $(OUT_DIR)/$$I $(OUT_DIR)/$(TMT_DIR)/symbolfiles/$$I" >> $(STATUS_FILE);\
		fi\
	done;\
	echo " ";\
	$(MD) ./$(TMT_DIR)/config;\
	for I in $(CONFIG_TMT_FILES);do\
		if [ -f $(TMT_TEMPLATE_PATH)/$$I ];then\
			echo " Create $(OUT_DIR)/$(TMT_DIR)/config/$$I";\
			$(CP) $(TMT_TEMPLATE_PATH)/$$I $(OUT_DIR)/$(TMT_DIR)/config/$$I;\
			echo " Create $(OUT_DIR)/$(TMT_DIR)/config/$$I" >> $(STATUS_FILE);\
		fi\
	done;\
	# Create a workspace file for TMT application
	echo " ";\
	echo " Create $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE)";\
	echo " Create $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE)" >> $(STATUS_FILE);\
	sed -e "s/TMT_PATH_WKSFILE/$(NAME_DIR).zip/g" $(WKS_TEMPLATE) > $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE);\
	$(CP) $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE) $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp;\
	# Copy additional files for remtrace managing in TMT
	if [ -f $(OUT_DIR)/$(TMT_DIR)/remtrace.csv ];then\
		if [ -f $(PATH_PRODUCT)/out/remtrace.csv ];then\
			if [ -f $(OUT_DIR)/$(TMT_DIR)/remtrace_full.csv ];then\
				chmod -v 775 $(OUT_DIR)/$(TMT_DIR)/remtrace_full.csv;\
			fi;\
			echo " ";\
			echo " Make the full remote trace file in remtrace_full.csv";\
			$(CAT) $(PATH_PRODUCT)/out/remtrace.csv $(OUT_DIR)/$(TMT_DIR)/remtrace.csv > $(OUT_DIR)/$(TMT_DIR)/remtrace_full.csv;\
			echo " " >> $(STATUS_FILE);\
			echo " Make the full remote trace file in remtrace_full.csv" >> $(STATUS_FILE);\
			sed -e "s/WKS_REMTRACE_FILE/remtrace_full.csv/g" $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp > $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE);\
		else\
			echo " ";\
			echo " Get only customer remote trace file in remtrace.csv";\
			sed -e "s/WKS_REMTRACE_FILE/remtrace.csv/g" $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp > $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE);\
			echo " " >> $(STATUS_FILE);\
			echo " Get only customer remote trace file in remtrace.csv" >> $(STATUS_FILE);\
		fi;\
	else\
		if [ -f $(PATH_PRODUCT)/out/remtrace.csv ];then\
			echo " ";\
			echo " Get only stack remote trace file in $(OUT_DIR)/$(TMT_DIR)/remtrace_stack.csv";\
			$(CP) $(PATH_PRODUCT)/out/remtrace.csv $(OUT_DIR)/$(TMT_DIR)/remtrace_stack.csv;\
			echo " " >> $(STATUS_FILE);\
			echo " Get only stack remote trace file in $(OUT_DIR)/$(TMT_DIR)/remtrace_stack.csv" >> $(STATUS_FILE);\
			sed -e "s/WKS_REMTRACE_FILE/remtrace_stack.csv/g" $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp > $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE);\
		else\
			echo " ";\
			echo " No remote trace file found";\
			echo " " >> $(STATUS_FILE);\
			echo " No remote trace file found" >> $(STATUS_FILE);\
			sed -e "s/WKS_REMTRACE_FILE/ /g" $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp > $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE);\
		fi;\
	fi
	# Create a secondary workspace file for TMT application
ifeq ($(MAKE_64K_WKS),ON)
	echo " "
	echo " Create a secondary workspace file for TMT application";\
	echo " " >> $(STATUS_FILE);\
	echo " ";\
	echo " Create a secondary workspace file for TMT application" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	$(CP) $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE) $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp;\
	sed -e "s/Name=s/Name=s64k/g" $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp > $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE_64K);\
	$(CP) $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE_64K) $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp;\
	sed -e "s/backtraces.axf/backtraces64k.axf/g" $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp > $(OUT_DIR)/$(TMT_DIR)/$(WKSFILE_64K)
endif
	$(RM) $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).tmp
	# Create an archive file for TMT application
	echo " ";\
	echo " Create TMT archive file";\
	echo " " >> $(STATUS_FILE);\
	echo " Create TMT archive file" >> $(STATUS_FILE)
	echo "[Binary Information]" > $(TMP_COMMENT_FILE)
ifneq ($(STACK_TYPE),)
	echo "Stack Version = $(STACK_TYPE)" >> $(TMP_COMMENT_FILE)
else
	echo "Stack Version = Unknown" >> $(TMP_COMMENT_FILE)
endif
	echo "Customer Version = $(VERSION_DIR)" >> $(TMP_COMMENT_FILE)
	echo "Binary Name = pro-lib.bin" >> $(TMP_COMMENT_FILE)
	$(GET_INFO_FILE_CMD) $(OUT_DIR)/pro-lib.bin $(TMP_COMMENT_FILE) $(TMP_TMT_STATUS_FILE)
	# Make a ZIP archive
	$(ZIP_CMD) $(ZIP_TOOL) $(OUT_DIR)/$(TMT_DIR) $(ZIP_TMT_FILE) $(TMP_COMMENT_FILE) $(TMP_TMT_STATUS_FILE);\
	$(RM) $(TMP_COMMENT_FILE);\
	# Complete STATUS_FILE and rename the archive
	$(CAT) $(TMP_TMT_STATUS_FILE);\
	$(CAT) $(TMP_TMT_STATUS_FILE) >> $(STATUS_FILE);\
	$(RM) $(TMP_TMT_STATUS_FILE);\
	echo " Rename $(OUT_DIR)/$(TMT_DIR)/$(ZIP_TMT_FILE).zip $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).zip";\
	$(MV) $(OUT_DIR)/$(TMT_DIR)/$(ZIP_TMT_FILE).zip $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).zip;\
	echo " Rename $(OUT_DIR)/$(TMT_DIR)/$(ZIP_TMT_FILE).zip $(OUT_DIR)/$(TMT_DIR)/$(NAME_DIR).zip" >> $(STATUS_FILE);\
	# Notify on screen
	echo " ";\
	echo "---------------------------------------";\
	echo " ";\
	# Notify in log file
	echo " " >> $(STATUS_FILE);\
	echo "---------------------------------------" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE)


#---------------------------------------
#	Garde que le fichier Zip de TMT
#	Keep only the Zip TMT file
#---------------------------------------
only_zip_tmt : make_tmt
	#---------------------------------------
	# Start process
	#---------------------------------------
	echo " ";\
	# Remove files in MISC_TMT_FILES list
	echo " Keep only the TMT archive file in $(OUT_DIR)/$(TMT_DIR)";\
	echo " ";\
	echo " " >> $(STATUS_FILE);\
	echo " Keep only the TMT archive file in $(OUT_DIR)/$(TMT_DIR)" >> $(STATUS_FILE);\
	echo " " >> $(STATUS_FILE);\
	for I in $(MISC_TMT_FILES);do\
		echo " Remove $(OUT_DIR)/$(TMT_DIR)/$$I";\
		$(RM) $(OUT_DIR)/$(TMT_DIR)/$$I;\
		echo " Remove $(OUT_DIR)/$(TMT_DIR)/$$I" >> $(STATUS_FILE);\
	done
	# Remove remtrace_full.csv
	echo " Remove $(OUT_DIR)/$(TMT_DIR)/remtrace_full.csv";\
	$(RM) $(OUT_DIR)/$(TMT_DIR)/remtrace_full.csv;\
	echo " Remove $(OUT_DIR)/$(TMT_DIR)/remtrace_full.csv" >> $(STATUS_FILE);\
	# Remove symbolfiles sub-directory
	echo " Remove $(OUT_DIR)/$(TMT_DIR)/symbolfiles directory";\
	$(RM) -R $(OUT_DIR)/$(TMT_DIR)/symbolfiles;\
	echo " Remove $(OUT_DIR)/$(TMT_DIR)/symbolfiles directory" >> $(STATUS_FILE);\
	# Remove config sub-directory
	echo " Remove $(OUT_DIR)/$(TMT_DIR)/config directory";\
	$(RM) -R $(OUT_DIR)/$(TMT_DIR)/config;\
	echo " Remove $(OUT_DIR)/$(TMT_DIR)/config directory" >> $(STATUS_FILE)


#---------------------------------------
#	Nettoye les ressources de TMT
#	Clean all TMT resources
#---------------------------------------
clean_tmt:
	#---------------------------------------
	# Start process
	#---------------------------------------
	echo " Remove TMT resources in $(OUT_DIR)/$(TMT_DIR)";\
	$(RM) -R $(OUT_DIR)/$(TMT_DIR);\
	echo " Remove TMT resources in $(OUT_DIR)/$(TMT_DIR)" >> $(STATUS_FILE)


#------------------------------------------------------------------------------
#	point d'entrée de la gestion des ressources de TMT
#	start rule for TMT resources management
#------------------------------------------------------------------------------
manage_tmt: $(TMT_RULE)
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
