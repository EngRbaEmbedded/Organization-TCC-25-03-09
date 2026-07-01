#! /bin/bash

# Post build steps for RTE environment
if [ ! -f rte/$1/$2.dll ]
then
    # Generated DLL not found
    echo no generated DLL found...
    exit 1
fi

# Get Windows relative path
WinRelPath=$(echo $1 | sed -e "s|/|\\\|g")

# Different behavior according to Environment
if [ ${1:0:3} == vc6 ]
then
    # MSVC 6
    # Rename current Dll
    mv rte/$1/$2.dll rte/$1/${2}_exe.dll

    # Replace it by the RTE kernel binary
    cp $WMATHOME/TgtGen/Rte_Lib/*.exe rte/$1/$2.dll
    
    # Restore +w right
    attrib -R rte\\$WinRelPath\\$2.dll

    # Put executable name in file for RTE
    echo -n $(pwd | sed -f $SGT_DIR/cmd/rm_cygdrive.sed | sed -e "s/\//\\\\/g")\\rte\\$WinRelPath\\${2}_exe.dll > runrte.opt
else
    # Others
    # Copy Kernel
    cp $WMATHOME/TgtGen/Rte_Lib/*.exe rte/kernel.exe
    
    # Restore +w right
    attrib -r rte\\kernel.exe
    
    # Put Oat DLL name in file for RTE
    echo -n rte\\$WinRelPath\\${2}.dll > runrte.opt
fi
