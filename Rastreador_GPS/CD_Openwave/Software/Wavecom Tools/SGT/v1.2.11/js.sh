#!/bin/sh

##############################
# JS 3.51 Environment Settings
##############################


case `uname` in
	Linux*)
		echo " "
		echo "  Set JS3.51 environment for Linux"
		echo " "

		# JS home directory:
		export ARMHOME=/apps/js351
		export ARMLIB=$ARMHOME/lib
		export ARMINC= 
		export ARMSD_DRIVER_DIR= 
		export ARMDLL= 
		export ARMCONF= 
		export WUHOME= 
		export HHHOME= ;;
	*)
		echo " "
		echo "  Set JS3.51 environment for Dos/Windows"
		echo " "

		# JS home directory:
		export ARMHOME=
		export ARMLIB=
		export ARMINC= 
		export ARMSD_DRIVER_DIR= 
		export ARMDLL= 
		export ARMCONF= 
		export WUHOME= 
		export HHHOME= ;;
esac
