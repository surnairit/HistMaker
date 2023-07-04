
rm -rf *.list

if [[ "${HMSITE}" == "CERN" ]]; then
    export datadir=Samples_cern_eos
elif [[ "${HMSITE}" == "LYON" ]]; then
    export datadir=Samples_lyon_sps
fi

ls ${datadir}/current/data17_WZ_lowMu_repro_5TeV*  > data17_5TeV.list
ls ${datadir}/current/data17_WZ_lowMu_repro_13TeV* > data17_13TeV.list
ls ${datadir}/current/data18*13TeV*                > data18_13TeV.list

for rs in 5TeV 13TeV; do
    
    if [[ ${rs} == 5TeV ]]; then
	rtag=10243
    elif [[ ${rs} == 13TeV ]]; then
	rtag=10244
    fi
    
    echo $rs $rtag

    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep    361100 > wplusenu_signal_${rs}.list
    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep -v 361100 > wplusenu_backgrounds_${rs}.list

    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep    361101 > wplusmunu_signal_${rs}.list
    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep -v 361101 > wplusmunu_backgrounds_${rs}.list

    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep    361103 > wminusenu_signal_${rs}.list
    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep -v 361103 > wminusenu_backgrounds_${rs}.list

    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep    361104 > wminusmunu_signal_${rs}.list
    ls ${datadir}/current/mc16_${rs}* | grep ${rtag} | grep -v 361104 > wminusmunu_backgrounds_${rs}.list

done

for file in *.list; do
    ./getEventNumbers.sh $file
done

mkdir -p Lists_${HMSITE}
mv *.list Lists_${HMSITE}
