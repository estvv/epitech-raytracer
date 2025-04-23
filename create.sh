#!/bin/bash

OUTPUT_PPM="./screenshots/output.ppm"
OUTPUT_PNG="./screenshots/output.png"
EXE_FILE="raytracer"
SCENE="./scenes/simple.cfg"

mkdir -p screenshots

if [ -f "$OUTPUT_PPM" ] ; then
    rm "$OUTPUT_PPM"
fi

if [ -f "$OUTPUT_PNG" ] ; then
    rm "$OUTPUT_PNG"
fi

make

./$EXE_FILE $SCENE > $OUTPUT_PPM

magick $OUTPUT_PPM $OUTPUT_PNG

rm "$OUTPUT_PPM"
