#! /bin/bash
curpath=`readlink -f .`
array_ch=ARRAYCH
array_sqrt=ARRAYSQRT
array_var_e=ARRAYVARE
array_var_mu=ARRAYVARMU
array_ptW=ARRAYPTW
len_ch=${#array_ch[@]}
len_sqrt=${#array_sqrt[@]}
len_ptW=${#array_ptW[@]}
tightcut=CUTTIGHT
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
mkdir -p   $curpath/${sqrt}TeV/
cd $curpath/${sqrt}TeV/
chcopy="W"${ch#w}
cat > ${ch}.config << EOF
scanvalue: $curpath/../MJfit/PTW_${ptW}/${sqrt}TeV/$ch/ScanFit/ScanFit.txt
Channel: $chcopy
+data: $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/data.root
+EW:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/ew.root
EOF

if [[ "$emu" == "mu" ]]; then
  array_var=("${array_var_mu[@]}")
else 
  array_var=("${array_var_e[@]}")
fi
len_var=${#array_var[@]}


for var in "${array_var[@]}"; do
  if [[ $var == Pt* ]]; then
    if [[ $ch == *mu* ]]; then
      var="mu$var"
    else
      var="el$var"
    fi
  fi
  echo "+Vars:$var" >> ${ch}.config
done

echo "cuttight: $tightcut" >> ${ch}.config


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
