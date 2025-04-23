#!/bin/bash

OUTPUT_PPM="./screenshots/output.ppm"
OUTPUT_PNG="./screenshots/output.png"
EXE_FILE="raytracer"
SCENE="./scenes/basic.cfg"

mkdir -p screenshots

if [ -f "$OUTPUT_PPM" ] ; then
    rm "$OUTPUT_PPM"
fi

if [ -f "$OUTPUT_PNG" ] ; then
    rm "$OUTPUT_PNG"
fi

make

./$EXE_FILE "./scenes/basic.cfg" > $OUTPUT_PPM

magick $OUTPUT_PPM $OUTPUT_PNG

rm "$OUTPUT_PPM"
