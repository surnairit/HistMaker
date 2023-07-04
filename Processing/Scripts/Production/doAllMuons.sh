#!/bin/bash

sqrts=5
analysis=pTWanalysis

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis]"
    echo
    echo  Default value:
    echo "sqrts = 5"
    echo "analysis = pTWanalysis (should be a directory under Config/)"
    echo
    exit 0
}

while getopts "hs:a:" option; do
    case "$option" in
	h) usage;;
        s) sqrts=${OPTARG};;
        a) analysis=${OPTARG};;
    esac
done

Nominal.sh -a ${analysis} -c wminusmunu -s $sqrts
Nominal.sh -a ${analysis} -c wplusmunu -s $sqrts

otherSyst_muons.sh -a ${analysis} -c wminusmunu -s $sqrts
otherSyst_muons.sh -a ${analysis} -c wplusmunu -s $sqrts

recoilSyst.sh -a ${analysis} -c wminusmunu -s $sqrts
recoilSyst.sh -a ${analysis} -c wplusmunu -s $sqrts

mucalibSyst.sh -a ${analysis} -c wminusmunu -s $sqrts
mucalibSyst.sh -a ${analysis} -c wplusmunu -s $sqrts


#genSyst.sh -a ${analysis} -c wminusmunu -s $sqrts
#genSyst.sh -a ${analysis} -c wplusmunu -s $sqrts

#recoilSyst.sh -a ${analysis} -c wminusmunu -s $sqrts -b
#recoilSyst.sh -a ${analysis} -c wplusmunu -s $sqrts -b
