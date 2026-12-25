#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Host tests, needs only a C++ compiler. "run.sh accept" stores the current sentences as the expected ones.
set -e
cd "$(dirname "$0")"
mkdir -p build
CORE="../src/plates.cpp ../src/font.cpp ../src/settings.cpp ../src/renderer.cpp ../src/text_tools.cpp"

# The time functions of the sketch of 2023, unchanged, to compare the four old plates with them.
sed -n '/^uint32_t colorRGB;/,/^\/\/ # Background color function/p' ../../Code/Code.ino > build/sketch_2023.inc

${CXX:-g++} -std=c++17 -O1 -g -Wall -Wextra -fsanitize=address,undefined -I../src -Ibuild tests.cpp $CORE -o build/tests
./build/tests build/sentences.txt
if [ "$1" = accept ]; then cp build/sentences.txt sentences.txt; fi
diff sentences.txt build/sentences.txt
echo "Sentences: $(grep -c ':' sentences.txt) as expected"
