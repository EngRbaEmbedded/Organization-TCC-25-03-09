# Set SGT env vars
if [ ! -z "$SGT_DIR" ]
then
    export SGT_VER=$(basename $SGT_DIR)
    export SGT_SCRIPT=$SGT_DIR/script_sgt
    export PATH=$SGT_SCRIPT:$PATH
    
    echo " "
    echo " "
    echo "-----------------------------"
    echo " Software Generation Toolkit"
    echo "-----------------------------"
    echo " "
    echo " SGT_VER  = $SGT_VER"
    echo " SGT_DIR  = $SGT_DIR"
    echo " Scripts path for SGT :"
    echo "  $SGT_SCRIPT"
    echo " "
    echo " Type help_sgt for a list of SGT commands"
    echo " "
    echo "-----------------------------"
    echo " "
else
    echo "Warning : the SGT_DIR environment variable is not set..."
fi

# Import settings from Registry

# Default compiler
if [ -z "$WMCOMPILER" ]
then
    export WMCOMPILER=$($WMATHOME/TgtGen/WmGen/WmDispSettings.exe -c)
fi

# Default memory
if [ -z "$WMMEMORY" ]
then
    export WMMEMORY=$($WMATHOME/TgtGen/WmGen/WmDispSettings.exe -m)
fi

# Workspaces list
if [ -z "$WMSYNCLIST" ]
then
    export WMSYNCLIST=$($WMATHOME/TgtGen/WmGen/WmDispSettings.exe -l)
fi
