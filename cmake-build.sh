#!/bin/bash

if (( $# < 1 )); then
    echo "Usage: ./cmake-build <FILE_PATH>" >&2
    exit 1
fi

fname="$1"

cmake --build build > /dev/null && ./build/chip8 "$fname"