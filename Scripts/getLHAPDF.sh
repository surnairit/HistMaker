#! /bin/zsh

# to get and install LHAPDF + PDF sets. Needs lots of space.
#
# When at Lyon : /sps/atlas/groups/WMass/Externals
# When at CERN : ? assume "." for now.
#

export HERE=`pwd`

if [[ $SGE_CELL == ccin2p3 ]]; then
    export EXTERNALDIR=/sps/atlas/groups/WMass/Externals
else
    export EXTERNALDIR=.
fi

cd $EXTERNALDIR

# get code and compile

wget http://www.hepforge.org/archive/lhapdf/lhapdf-5.8.7.tar.gz

tar -xvzf lhapdf-5.8.7.tar.gz
cd lhapdf-5.8.7
./configure --prefix=${EXTERNALDIR}/lhapdf-5.8.7-install --disable-pyext
make
make install

# get PDF sets (all of them...)

cd ..; mkdir -p lhapdf-5.8.7-pdfsets; cd lhapdf-5.8.7-pdfsets
../lhapdf-5.8.7/bin/lhapdf-getdata --all

cd $HERE