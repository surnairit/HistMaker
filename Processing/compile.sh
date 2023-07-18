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

cd ${WZDIR}
mkdir -p build
cmake -S . -B build/ -Wno-dev # -DCMAKE_BUILD_TYPE=Debug
cd build
make -j4
mkdir $PWD/../bin
cmake --install . --prefix $PWD/../bin
cd -

