#!/bin/sh

##############################
# RVCT2.0.1 [Build 277] Environment Settings
##############################


switch (`uname`)
	case Linux:
		echo " "
		echo "  Set RVCT2.0.1 [Build 277] compiler environment for Linux"
		echo " "

		# ADS home directory:
		setenv ARMHOME /apps/rvct/v2.0/linux/RVCT/Programs/2.0.1/277/linux-pentium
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
		echo "  Set RVCT2.0.1 [Build 277] compiler environment for Dos/Windows"
		echo " "

		# RVCT home directory:
		setenv ARMHOME m:/rvct/v2.0/dos/RVCT/Programs/2.0.1/277/linux-pentium
		setenv ARMLIB
		setenv ARMINC
		setenv ARMSD_DRIVER_DIR
		setenv ARMDLL
		setenv ARMCONF
		setenv WUHOME
		setenv HHHOME 
	breaksw
endsw
