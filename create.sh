#!/bin/bash

OUTPUT_PPM="./screenshots/output.ppm"
OUTPUT_PNG="./screenshots/output.png"
EXE_FILE="raytracer"

mkdir -p screenshots

./$EXE_FILE "./scenes/basic.cfg" > $OUTPUT_PPM

magick $OUTPUT_PPM $OUTPUT_PNG
