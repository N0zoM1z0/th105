#!/bin/bash
# Print VC8's /d1reportSingleClassLayout report of CLASS as SOURCE sees it.
#   scripts/semantic/class_layout.sh SOURCE CLASS
cd "$(dirname "$0")/../.."
mkdir -p build/semantic/tmp
TH105_EXTRA_CL_ARGS="/d1reportSingleClassLayout$2" \
    scripts/compile-unit.sh "$1" "build/semantic/tmp/layout-$$.obj" 2>/dev/null
rm -f "build/semantic/tmp/layout-$$.obj"
