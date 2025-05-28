#!/bin/bash
#Type of analysis: MultijetEval or WmassAnalysis
analysis="MJ_Wmass" #"MJ_Wmass"
array_cme=("5" "13")
array_process=("minusenu" "plusenu" "minusmunu" "plusmunu")
for i_cme in ${array_cme[*]}
do
  for i_process in ${array_process[*]}
  do
    if [ -d $1"/"${analysis}"_w"${i_process}"_MC_"${i_cme}"TeV/" ]; then
      ${WZDIR}/Scripts/haddall.sh $1"/"${analysis}"_w"${i_process}"_MC_"${i_cme}"TeV/"
    else
      echo "Path doesn't exist!!!"
    fi
    if [ -d $1"/"${analysis}"_w"${i_process}"_DATA_"${i_cme}"TeV/Nominal/" ]; then
      cd $1"/"${analysis}"_w"${i_process}"_DATA_"${i_cme}"TeV/Nominal/"
      hadd data.root *.root
      cd -
    else
      echo "Path doesn't exist!!!"
    fi
  done
done
