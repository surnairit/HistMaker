#!/bin/bash

if [ -z ${WZDIR} ]; then
   echo "Please source setup.sh before sourcing this script."
   echo "I will do it now for you."
   oldpwd=$PWD
   cd ..
   source setup.sh
   cd $oldpwd

   if [ -z ${WZDIR} ]; then exit 0; fi
fi

set -e

cd ${WZDIR}
mkdir -p build
cmake -S . -B build/ -Wno-dev # -DCMAKE_BUILD_TYPE=Debug
cd build
make -j4
mkdir -p $PWD/../bin
cmake --install . --prefix $PWD/../bin
cd -
# cp build/EventLoop/libEventLoop_rdict.pcm EventLoop # the ROOT dictionary needs to be copied by hand for now
cp build/*_rdict.pcm bin # the ROOT dictionary needs to be copied by hand for now
