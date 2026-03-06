#!/bin/bash

sqrts=13
signal_mc=powheg
analysis=WmassAnalysis

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-mc signal_mc] [-a analysis]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "signal_mc = ${signal_mc}"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo
    exit 0
}

while getopts "hs:mc:a:" option; do
    case "$option" in
	h) usage;;
        s) sqrts=${OPTARG};;
        mc) signal_mc=${OPTARG};;
        a) analysis=${OPTARG};;
    esac
done

${WZDIR}/Scripts/mWScripts/mWscript_Nominal.sh -a ${analysis} -mc ${signal_mc} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_Nominal.sh -a ${analysis} -mc ${signal_mc} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_muons.sh -a ${analysis} -mc ${signal_mc} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_otherSyst_muons.sh -a ${analysis} -mc ${signal_mc} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_mucalibSyst.sh -a ${analysis} -mc ${signal_mc} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_mucalibSyst.sh -a ${analysis} -mc ${signal_mc} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_recoilSyst.sh -a ${analysis} -mc ${signal_mc} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_recoilSyst.sh -a ${analysis} -mc ${signal_mc} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_pdf.sh -a ${analysis} -mc ${signal_mc} -c wminusmunu -s $sqrts -n 2000000
${WZDIR}/Scripts/mWScripts/mWscript_pdf.sh -a ${analysis} -mc ${signal_mc} -c wplusmunu -s $sqrts -n 2000000

${WZDIR}/Scripts/mWScripts/mWscript_WpTsyst.sh -a ${analysis} -mc ${signal_mc} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_WpTsyst.sh -a ${analysis} -mc ${signal_mc} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_MJ.sh -a ${analysis} -mc ${signal_mc} -c wminusmunu -s $sqrts -n 10000000
${WZDIR}/Scripts/mWScripts/mWscript_MJ.sh -a ${analysis} -mc ${signal_mc} -c wplusmunu -s $sqrts -n 10000000

${WZDIR}/Scripts/mWScripts/mWscript_Zchecks.sh -a ${analysis} -mc ${signal_mc} -c zmumu -s $sqrts -n 10000000
