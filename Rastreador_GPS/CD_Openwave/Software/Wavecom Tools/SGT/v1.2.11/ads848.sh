#!/bin/sh

##############################
# ADS 1.2 (Build 848) Environment Settings
##############################


case `uname` in
	Linux*)
		echo " "
		echo "  Set ADS 1.2 (Build 848) environment for Linux"
		echo " "

		# ADS home directory:
		export ARMHOME=/apps/ads/ads_v12.b848lnx
		export ARMLIB=$ARMHOME/common/lib
		export ARMINC=$ARMHOME/common/include
		export ARMSD_DRIVER_DIR=$ARMHOME/linux/bin
		export ARMDLL=$ARMHOME/linux/bin
		export ARMCONF=$ARMHOME/linux/bin
		export WUHOME=$ARMHOME/windu
		export HHHOME=$ARMHOME/windu/bin.linux_i32/hyperhelp

		if [ -z $LD_LIBRARY_PATH ]
		then
			export LD_LIBRARY_PATH=/usr/dt/lib
		else
			export LD_LIBRARY_PATH=/usr/dt/lib:$LD_LIBRARY_PATH
		fi
		
		if [ ! $LD_LIBRARY_PATH = usr/openwin/lib ]
		then
			export LD_LIBRARY_PATH=/usr/openwin/lib:$LD_LIBRARY_PATH
		fi
		
		export LD_LIBRARY_PATH=$ARMHOME/windu/lib.linux_i32:$LD_LIBRARY_PATH
		
		export LD_LIBRARY_PATH=$ARMHOME/linux/bin:$LD_LIBRARY_PATH
		
		export LD_LIBRARY_PATH=/usr/lib:$LD_LIBRARY_PATH
		set path=($ARMHOME/linux/bin $WUHOME/bin.linux_i32 $WUHOME/lib.linux_i32 $path);;

	*)
		echo " "
		echo "  Set ADS 1.2 (Build 848) environment for Dos/Windows"
		echo " "

		# ADS home directory:
		export ARMHOME=m:/ads/ADS_V12.B848W
		export ARMLIB=$ARMHOME/Lib
		export ARMINC=$ARMHOME/Include
		export ARMDLL=$ARMHOME/Bin
		export ARMSD_DRIVER_DIR= 
		export ARMCONF=$ARMHOME/Bin
		export WUHOME=
		export HHHOME= ;;
esac
