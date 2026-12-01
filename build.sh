#!/usr/bin/env bash

pushd build/
cmake .. && make -j2
popd
