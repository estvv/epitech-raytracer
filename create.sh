#!/bin/bash

if [ -z "$1" ]; then
    exit 1
fi

SCENE="$1"
BASE_NAME=$(basename "$SCENE" .cfg)
OUTPUT_PPM="./screenshots/${BASE_NAME}.ppm"
OUTPUT_PNG="./screenshots/${BASE_NAME}.png"
EXE_FILE="raytracer"

if [ -f "$OUTPUT_PPM" ] ; then
    rm "$OUTPUT_PPM"
fi

if [ -f "$OUTPUT_PNG" ] ; then
    rm "$OUTPUT_PNG"
fi

make

./$EXE_FILE "-i" "$SCENE" "-g" "false" "-p" "false"

magick "$OUTPUT_PPM" "$OUTPUT_PNG"

rm "$OUTPUT_PPM"
