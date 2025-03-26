rm -rf *.list

# Set the data directory based on HMSITE
if [[ "${HMSITE}" == "CERN" ]]; then
    export datadir=Samples_cern_eos
elif [[ "${HMSITE}" == "LYON" ]]; then
    export datadir=Samples_lyon_sps
fi

# Set version and dataset variables
export version=$1
export dataset=do18
#ls ${datadir}/version/data17_WZ_*5TeV*  > data17_5TeV.list
#ls ${datadir}/version/data17_WZ_l*13TeV* > data17_13TeV.list
#ls ${datadir}/version/data18*13TeV*                > data18_13TeV.list

# Loop over rs values (5TeV and 13TeV)
for rs in 5TeV 13TeV; do
    if [[ ${rs} == 5TeV ]]; then
        rtag=10243
    elif [[ ${rs} == 13TeV ]]; then
        rtag=10244
    fi


    echo $rs $rtag

    # Generate list files for signal and backgrounds
    if [[ ${dataset} == "do18" && ${rs} == 13TeV ]]; then
        ls ${datadir}/${version}/mc16_${rs}* | grep merged_filtered | grep "Zee" | grep -v "Sherpa" > zee_signal_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep merged_filtered | grep -v "Zee" > zee_backgrounds_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep merged_filtered | grep "Zee" | grep "Sherpa" > zee_signal_sherpa_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep merged_filtered | grep    603391 > wplusenu_signal_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep merged_filtered | grep -v 603391 > wplusenu_backgrounds_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep merged_filtered | grep    603394 > wminusenu_signal_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep merged_filtered | grep -v 603394 > wminusenu_backgrounds_${rs}.list


    else
        ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep "Zee" | grep -v "Sherpa" > zee_signal_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep "Zee"    | grep "Sherpa" > zee_signal_sherpa_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep -v "Zee"  > zee_backgrounds_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep    603391 > wplusenu_signal_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep -v 603391 > wplusenu_backgrounds_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep    603394 > wminusenu_signal_${rs}.list
        ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep -v 603394 > wminusenu_backgrounds_${rs}.list

    fi

done


#    ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep    361101 > wplusmunu_signal_${rs}.list
 #           ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep -v 361101 > wplusmunu_backgrounds_${rs}.list

#    

    #ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep    361104 > wminusmunu_signal_${rs}.list
    #ls ${datadir}/${version}/mc16_${rs}* | grep ${rtag} | grep -v 361104 > wminusmunu_backgrounds_${rs}.list
    
     

# Count event numbers
for file in *.list; do
    ./getEventNumbers.py $file
done

# Organize list files
mkdir -p Lists_${version}_${HMSITE}
mv *.list Lists_${version}_${HMSITE}
