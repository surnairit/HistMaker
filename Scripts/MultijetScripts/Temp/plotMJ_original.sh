#! /bin/bash
curpath=`readlink -f .`
array_ch=ARRAYCH
array_sqrt=ARRAYSQRT
array_ptW=ARRAYPTW
len_ch=${#array_ch[@]}
len_sqrt=${#array_sqrt[@]}
len_ptW=${#array_ptW[@]}
path="$curpath/.."
i=0
while [ $i -lt $(( len_ch )) ]
do
j=0
while [ $j -lt $(( len_sqrt )) ]
do
k=0
while [ $k -lt $(( len_ptW )) ]
do
ptW=${array_ptW[$k]}
ch=${array_ch[$i]}
emu=$(echo $ch | grep "mu")
  if [[ "$emu" != "" ]]
    then emu="mu"
    else emu="el"
  fi
sqrt=${array_sqrt[$j]}
mkdir -p   $curpath/PTW_${ptW}/${sqrt}TeV/
cd $curpath/PTW_${ptW}/${sqrt}TeV/
chcopy="W"${ch#w}
cat > ${ch}.config << EOF
scanvalue: $curpath/../MJfit/PTW_${ptW}/${sqrt}TeV/$ch/ScanFit/ScanFit.txt
Channel: $chcopy
+data: $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/data.root
+EW:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/ew.root
+Vars: ${emu}Pt
+Vars: ${emu}EtaSF
+Vars: ${emu}Phi
+Vars: mT
+Vars: met
+Vars: SET
+Vars: SETUE
+Vars: WpT_Reco
EOF
runMJ --input ./${ch}.config  --obtain 1

mv Out_plotMJ/${chcopy}.root ./
rm -rf Out_plotMJ

k=$(( k+1 ))
done
j=$(( j+1 ))
done
i=$(( i+1 ))
done

cd $curpath
