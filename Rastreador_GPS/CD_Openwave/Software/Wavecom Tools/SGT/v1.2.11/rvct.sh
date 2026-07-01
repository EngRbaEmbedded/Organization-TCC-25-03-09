#!/bin/sh

##############################
# RVCT2.0.1 [Build 277] Environment Settings
##############################


case `uname` in
	Linux*)
		echo " "
		echo "  Set RVCT2.0.1 [Build 277] compiler environment for Linux"
		echo " "

		# ADS home directory:
		export ARMHOME=/apps/rvct/v2.0/linux/RVCT/Programs/2.0.1/277/linux-pentium
		export ARMLIB=$ARMHOME/lib
		export ARMINC= 
		export ARMSD_DRIVER_DIR= 
		export ARMDLL= 
		export ARMCONF= 
		export WUHOME= 
		export HHHOME= ;;

	*)
		echo " "
		echo "  Set RVCT2.0.1 [Build 277] compiler environment for Dos/Windows"
		echo " "

		# RVCT home directory:
		export ARMHOME=m:/rvct/v2.0/dos/RVCT/Programs/2.0.1/277/linux-pentium
		export ARMLIB=$ARMHOME/Lib
		export ARMINC=
		export ARMSD_DRIVER_DIR=
		export ARMDLL=
		export ARMCONF=
		export WUHOME=
		export HHHOME= ;;
esac
