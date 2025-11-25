#!/bin/bash

# builds anlaysis input lists from a grid container + RSE where is located
# ensure rucio is set up, and a valid proxy is present

# December 2024
VERSION=December2024

# September 2025 (with truth for non-W/Z samples). Move to this
#VERSION=September2025

usage() {
    echo
    echo "Usage $0: [-h] [-v version]"
    echo
    echo  Default values:
    echo "version   $VERSION"
    echo
    exit 0
}

while getopts "hc:s:v:" OPTION; do
    case "$OPTION" in
        h) usage;;
        v) VERSION=${OPTARG};;
    esac
done

if [[ ! -d $WZDIR/Inputs/Lists_${HMSITE}_${VERSION} ]]; then
    echo "Directory does not exist; return"
    return
fi

cd $WZDIR/Inputs/Lists_${HMSITE}_${VERSION}


for rtag in 10243 10244 11165; do
    
    if [[ ${rtag} == 10243 ]]; then
	rs=5TeV
    else
	rs=13TeV
    fi
    
    echo $rs $rtag

    # Powheg
    
    cat mc* | grep ${rtag} | grep    603391                                                              > wplusenu_powheg_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 603391 | grep -v MiNNLO | grep -v munu | grep -v mumu               > wplusenu_powheg_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    603392                                                              > wplusmunu_powheg_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 603392 | grep -v MiNNLO | grep -v enu  | grep -v ee                 > wplusmunu_powheg_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    603394                                                              > wminusenu_powheg_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 603394 | grep -v MiNNLO | grep -v munu | grep -v mumu               > wminusenu_powheg_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    603395                                                              > wminusmunu_powheg_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 603395 | grep -v MiNNLO | grep -v enu  | grep -v ee                 > wminusmunu_powheg_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    603397                                                              > zee_powheg_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 603397 | grep -v MiNNLO | grep -v munu | grep -v mumu               > zee_powheg_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    603398                                                              > zmumu_powheg_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 603398 | grep -v MiNNLO | grep -v ee   | grep -v enu                > zmumu_powheg_backgrounds_${rs}_${rtag}.list

    # MiNNLO
    
    cat mc* | grep ${rtag} | grep    604351                                                              > wplusenu_minnlo_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 604351 | grep -v PhPy8EG_AZNLO | grep -v munu | grep -v mumu        > wplusenu_minnlo_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    604352                                                              > wplusmunu_minnlo_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 604352 | grep -v PhPy8EG_AZNLO | grep -v enu  | grep -v ee          > wplusmunu_minnlo_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    604348                                                              > wminusenu_minnlo_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 604348 | grep -v PhPy8EG_AZNLO | grep -v munu | grep -v mumu        > wminusenu_minnlo_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    604349                                                              > wminusmunu_minnlo_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 604349 | grep -v PhPy8EG_AZNLO | grep -v enu  | grep -v ee          > wminusmunu_minnlo_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    604354                                                              > zee_minnlo_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 604354 | grep -v PhPy8EG_AZNLO | grep -v munu | grep -v mumu        > zee_minnlo_backgrounds_${rs}_${rtag}.list

    cat mc* | grep ${rtag} | grep    604355                                                              > zmumu_minnlo_signal_${rs}_${rtag}.list
    cat mc* | grep ${rtag} | grep -v 604355 | grep -v PhPy8EG_AZNLO | grep -v ee   | grep -v enu         > zmumu_minnlo_backgrounds_${rs}_${rtag}.list

done

cd -
