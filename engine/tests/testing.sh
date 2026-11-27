#!/usr/bin/bash

read  -p "File: " file
path=$(realpath $file)

cd ..
make
./test "$path"

rm -rf test 
cd tests
