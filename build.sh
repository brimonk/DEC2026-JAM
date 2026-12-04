#!/usr/bin/env bash

set -u

function check_dep() {
    local dep="$1"
    if ! command -v "$dep" > /dev/null 2>&1; then
        echo "ERROR: DEPENDENCY '$dep' NOT FOUND!" >&2
        return 1
    fi
    return 0
}

mkdir -p build
pushd build > /dev/null

if [[ $# -eq 1 && "$1" == "clean" ]]; then
    echo "--- CLEANING"
    rm -rf *
elif [[ $# -eq 1 && "${1:-}" = "web" ]]; then
    echo "--- BUILDING FOR WEB"
    check_dep "emcmake" && check_dep "emmake" || { popd > /dev/null; exit 1; }
    emcmake cmake .. -DPLATFORM=Web && emmake make -j
else
    echo "--- BUILDING FOR DESKTOP"
    check_dep "cmake" && check_dep "make" || { popd > /dev/null; exit 1; }
    cmake .. -DCMAKE_BUILD_TYPE=Debug && make -j
fi

RC=$?

popd > /dev/null
exit $RC
