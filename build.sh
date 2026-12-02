#!/usr/bin/env bash

set -u

NUM_JOBS=2

function check_dep() {
    local dep="$1"
    if ! command -v "$dep" > /dev/null 2>&1; then
        echo "ERROR: DEPENDENCY '$dep' NOT FOUND!" >&2
        return 1
    fi
    return 0
}

mkdir -pv build
pushd build
rm -rf * # clean from whatever build we just did (cmake won't blast over different build files)

if [[ $# -gt 1 && "${1:-}" = "web" ]]; then
    check_dep "emcmake" && check_dep "emmake" || { popd > /dev/null; exit 1; }
    emcmake cmake .. -DPLATFORM=Web && emmake make -j${NUM_JOBS}
else
    check_dep "cmake" && check_dep "make" || { popd > /dev/null; exit 1; }
    cmake .. -DCMAKE_BUILD_TYPE=Debug && make -j${NUM_JOBS}
fi
RC=$?

popd
exit $RC
