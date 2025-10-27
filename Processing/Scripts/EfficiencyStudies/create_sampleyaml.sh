#!/bin/bash

sample_dir=$1
sample_yaml_path="samples.yaml"

lepchan=(zee zmumu wminusenu wplusenu wminusmunu wplusmunu)
sqrts=(5 13)

super_categories=( wminusenu wplusenu wminusmunu wplusmunu wminusenu_background wplusenu_background wminusmunu_background wplusmunu_background wlnu_background zee zmumu zee_background zmumu_background zbkg diboson top wtaunu)

echo "histfiles:" > ${sample_yaml_path}

function sample_block {
    local lep=$1
    local sq=$2
    local category=$3
    local sample_path=$4

    if [ "$category" == "DATA" ]; then
        local channel_mctype="DATA"
    else
        local channel_mctype="MC"
    fi

    if [ "$category" != "DATA" ] && [ "$category" != "MC" ]; then
        local prefix=${category}_
    else
        local prefix=""
    fi

    echo "  ${prefix}${lep}_${channel_mctype}_${sq}TeV:" >> ${sample_yaml_path}
    echo "    channel: \"${lep}_${sq}TeV\"" >> ${sample_yaml_path}
    echo "    mctype: \"${category,,}\"" >> ${sample_yaml_path}
    echo "    path: ${sample_path}" >> ${sample_yaml_path}
}

cd ${sample_dir}

for lep in ${lepchan[@]}; do
    for sq in ${sqrts[@]}; do
        s_DATA=$(realpath ${lep}_DATA_${sq}TeV.root)
        sample_block ${lep} ${sq} "DATA" ${s_DATA}

        s_MC=$(realpath ${lep}_MC_${sq}TeV.root)
        sample_block ${lep} ${sq} "MC" ${s_MC}

        for category in ${super_categories[@]}; do
            s_cat=$(realpath ${category}_${lep}_MC_${sq}TeV.root)
            if [ -f ${s_cat} ]; then
                sample_block ${lep} ${sq} ${category} ${s_cat}
            fi
        done

        s_SIGNAL=$(realpath ${lep}_${lep}_MC_${sq}TeV.root)
        sample_block ${lep} ${sq} "signal" ${s_SIGNAL}

        s_BKG=$(realpath ${lep}_background_${lep}_MC_${sq}TeV.root)
        sample_block ${lep} ${sq} "background" ${s_BKG}
    done
done