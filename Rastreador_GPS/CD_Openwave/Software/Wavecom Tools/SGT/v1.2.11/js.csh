#!/bin/sh

##############################
# JS 3.51 Environment Settings
##############################


switch (`uname`)
	case Linux:
		echo " "
		echo "  Set JS3.51 environment for Linux"
		echo " "

		# JS home directory:
		setenv ARMHOME /apps/js351
		setenv ARMLIB $ARMHOME/lib
		setenv ARMINC  
		setenv ARMSD_DRIVER_DIR  
		setenv ARMDLL  
		setenv ARMCONF  
		setenv WUHOME  
		setenv HHHOME 
	breaksw
	
	default:
		echo " "
		echo "  Set JS3.51 environment for Dos/Windows"
		echo " "

		# JS home directory:
		setenv ARMHOME 
		setenv ARMLIB 
		setenv ARMINC  
		setenv ARMSD_DRIVER_DIR  
		setenv ARMDLL  
		setenv ARMCONF  
		setenv WUHOME  
		setenv HHHOME 
	breaksw
endsw
