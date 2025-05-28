#!/bin/bash

sqrts=13
analysis=WmassAnalysis

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "analysis = ${analysis} (should be a directory under Config/)"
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

${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_electrons.sh -a ${analysis} -c wminusenu -s $sqrts -n 20000000
${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_electrons.sh -a ${analysis} -c wplusenu -s $sqrts -n 20000000

${WZDIR}/Scripts/mWScripts/mWscript_ecalibSyst.sh -a ${analysis} -c wminusenu -s $sqrts -n 20000000
${WZDIR}/Scripts/mWScripts/mWscript_ecalibSyst.sh -a ${analysis} -c wplusenu -s $sqrts -n 20000000

${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_muons.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_muons.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_mucalibSyst.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_mucalibSyst.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

