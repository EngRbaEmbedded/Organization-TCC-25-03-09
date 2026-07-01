#!/bin/sh

##############################
# ADS 1.2 (Build 848) Environment Settings
##############################


switch (`uname`)
	case Linux:
		echo " "
		echo "  Set ADS 1.2 (Build 848) environment for Linux"
		echo " "

		# ADS home directory:
		setenv ARMHOME /apps/ads/ads_v12.b848lnx
		setenv ARMLIB $ARMHOME/common/lib
		setenv ARMINC $ARMHOME/common/include
		setenv ARMSD_DRIVER_DIR $ARMHOME/linux/bin
		setenv ARMDLL $ARMHOME/linux/bin
		setenv ARMCONF $ARMHOME/linux/bin
		setenv WUHOME $ARMHOME/windu
		setenv HHHOME $ARMHOME/windu/bin.linux_i32/hyperhelp

		if ( $?LD_LIBRARY_PATH == 0 ) then
			setenv LD_LIBRARY_PATH /usr/dt/lib
		else
			setenv LD_LIBRARY_PATH /usr/dt/lib:${LD_LIBRARY_PATH}
		endif
		
		if ( ${LD_LIBRARY_PATH} !~ */usr/openwin/lib* ) then
			setenv LD_LIBRARY_PATH /usr/openwin/lib:${LD_LIBRARY_PATH}
		endif
		
		setenv LD_LIBRARY_PATH ${ARMHOME}/windu/lib.linux_i32:${LD_LIBRARY_PATH}
		
		setenv LD_LIBRARY_PATH ${ARMHOME}/linux/bin:${LD_LIBRARY_PATH}
		
		# for libstdc++
		setenv LD_LIBRARY_PATH /usr/lib:${LD_LIBRARY_PATH}
		# Done in install.sh
		#  if ( -x $ARMDLL/libstdc++-3-libc6.1-2-2.10.0.so) then
		#        ln -s $ARMDLL/libstdc++-3-libc6.1-2-2.10.0.so libstdc++-libc6.1-2.so.3
		#  endif
		
		set path=($ARMHOME/linux/bin $WUHOME/bin.linux_i32 $WUHOME/lib.linux_i32 $path)
		
		#if (( `uname -r` == '5.6' ) || ( `uname -r` == '5.7' )) then
			# locale problem. These variables must be unset otherwise GUI programs
			# will hang when run.
			#unsetenv LC_CTYPE
			#unsetenv LC_NUMERIC
			#unsetenv LC_TIME
			#unsetenv LC_MONETARY
			#unsetenv LC_COLLATE
			#unsetenv LC_MESSAGES
			#setenv LANG C
		#endif
	breaksw
	
	default:
		echo " "
		echo "  Set ADS 1.2 (Build 848) environment for Dos/Windows"
		echo " "

		# ADS home directory:
		setenv ARMHOME m:/ads/ADS_V12.B848W
		setenv ARMLIB $ARMHOME/Lib
		setenv ARMINC $ARMHOME/Include
		setenv ARMDLL $ARMHOME/Bin
		setenv ARMSD_DRIVER_DIR  
		setenv ARMCONF $ARMHOME/Bin
		setenv WUHOME 
		setenv HHHOME 
	breaksw
endsw
