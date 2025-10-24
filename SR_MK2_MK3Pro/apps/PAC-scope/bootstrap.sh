#!/bin/sh

tar xvjf plotmm.tar.bz2
cp -r src plotmm/examples/PACscope
cd plotmm
./bootstrap 
./configure
make -j8





