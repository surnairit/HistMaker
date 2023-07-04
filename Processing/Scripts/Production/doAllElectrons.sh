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

Nominal.sh -a ${analysis} -c wminusenu -s $sqrts
Nominal.sh -a ${analysis} -c wplusenu -s $sqrts

otherSyst_electrons.sh -a ${analysis} -c wminusenu -s $sqrts
otherSyst_electrons.sh -a ${analysis} -c wplusenu -s $sqrts

ecalibSyst.sh -a ${analysis} -c wminusenu -s $sqrts
ecalibSyst.sh -a ${analysis} -c wplusenu -s $sqrts

recoilSyst.sh -a ${analysis} -c wminusenu -s $sqrts
recoilSyst.sh -a ${analysis} -c wplusenu -s $sqrts

#genSyst.sh -a ${analysis} -c wminusenu -s $sqrts
#genSyst.sh -a ${analysis} -c wplusenu -s $sqrts

#recoilSyst.sh -a ${analysis} -c wminusenu -s $sqrts -b
#recoilSyst.sh -a ${analysis} -c wplusenu -s $sqrts -b
