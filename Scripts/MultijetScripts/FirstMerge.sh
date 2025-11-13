#!/bin/bash
#Type of analysis: MultijetEval or WmassAnalysis
analysis="MJ_Wmass" #"MJ_Wmass"
array_cme=("13")
array_process=("minusenu") # "plusenu" "minusmunu" "plusmunu")
for i_cme in ${array_cme[*]}
do
  for i_process in ${array_process[*]}
  do 
    if [ -d "$1/${analysis}_w${i_process}_MC_${i_cme}TeV/" ] || [ -d "$1/${analysis}_w${i_process}_MC_17_${i_cme}TeV/" ]; then
      if [ "$i_cme" == "5" ]; then
        ${WZDIR}/Scripts/haddall.sh $1"/"${analysis}"_w"${i_process}"_MC_"${i_cme}"TeV/"
      elif [ "$i_cme" == "13" ]; then
        ${WZDIR}/Scripts/haddall.sh $1"/"${analysis}"_w"${i_process}"_MC_17_"${i_cme}"TeV/"
        ${WZDIR}/Scripts/haddall.sh $1"/"${analysis}"_w"${i_process}"_MC_18_"${i_cme}"TeV/"
      fi

    else
      echo "Path doesn't exist!!! $i_process"
    fi
    if [ -d $1"/"${analysis}"_w"${i_process}"_DATA_"${i_cme}"TeV/Nominal/" ]; then
      cd $1"/"${analysis}"_w"${i_process}"_DATA_"${i_cme}"TeV/Nominal/"
    if [ "$i_cme" == "5" ]; then
        hadd data17_WZ_lowMu_5TeV.root *.root
    elif [ "$i_cme" == "13" ]; then
        hadd data17_18_WZ_lowMu_13TeV.root *.root
    fi
      cd -
    else
      echo "Path doesn't exist!!!"
    fi
  done
done
