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

${WZDIR}/Scripts/mWScripts/mWscript_Nominal.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_Nominal.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_muons.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_muons.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_mucalibSyst.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_mucalibSyst.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_recoilSyst.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_recoilSyst.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_pdf.sh -a ${analysis} -c wminusmunu -s $sqrts -n 2000000
${WZDIR}/Scripts/mWScripts/mWscript_pdf.sh -a ${analysis} -c wplusmunu -s $sqrts -n 2000000

${WZDIR}/Scripts/mWScripts/mWscript_WpTsyst.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_WpTsyst.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_MJ.sh -a ${analysis} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_MJ.sh -a ${analysis} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_Zchecks.sh -a ${analysis} -c zmumu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_ZrecoSys.sh -a ${analysis} -c zmumu -s $sqrts -n 10000000
