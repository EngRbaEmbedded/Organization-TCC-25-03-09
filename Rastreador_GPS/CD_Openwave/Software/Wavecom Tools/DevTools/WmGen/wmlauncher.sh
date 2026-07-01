#! /bin/bash

# Go back to project directory
cd -

# Get script name
ScriptName=$1
shift

# Always add current Tools path to PATH environment
export PATH=$WMATHOME/TgtGen/WmGen:$PATH

# Launch script
$ScriptName $@
