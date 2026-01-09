#! /bin/bash
curpath=`readlink -f .`
array_ch=ARRAYCH
array_sqrt=ARRAYSQRT
array_ptW=ARRAYPTW
array_var_e=ARRAYVARE
array_var_mu=ARRAYVARMU
array_iso=("0.10" "0.20" "0.30" "0.40" "0.50")
len_ptW=${#array_ptW[@]}
len_ch=${#array_ch[@]}
len_sqrt=${#array_sqrt[@]}
len_iso=${#array_iso[@]}
tightcut=CUTTIGHT
loosecut=CUTLOOSE
i=0
while [ $i -lt $len_ptW ]
do
j=0
while [ $j -lt $len_sqrt ]
do
k=0
while [ $k -lt $len_ch ]
do
ch=${array_ch[$k]}
emu=$(echo $ch | grep "mu")
if [[ "$emu" != "" ]]
  then array_var=("${array_var_mu[@]}")
  else array_var=("${array_var_e[@]}")
fi
len_var=${#array_var[@]}
l=0
while [ $l -lt $len_var ]
do

  workpath="$curpath/"
  var=${array_var[$l]}
  if [[ "$var" = "Pt"* ]]
  then
  if [[ "$emu" != "" ]]
    then var="mu"$var
    else var="el"$var
  fi
  fi
  
   if [[ "$var" = "EtaSF" ]]
  then
  if [[ "$emu" != "" ]]
    then var="muEtaSF"
    else var="elEtaSF"
  fi
  fi

  if [[ "$var" = "Eta" ]]
  then
  if [[ "$emu" != "" ]]
    then var="muEta"
    else var="elEta"
  fi
  fi

  ptw=${array_ptW[$i]}
  sqrt=${array_sqrt[$j]}
  samplepath="$curpath/../Merge"
  subdir=$workpath/PTW_$ptw/${sqrt}TeV/$ch/$var
  echo ""
  echo "============================================================================================================================"
  echo " Variable: " $var "      CME : " ${sqrt} "      Channel : " $ch
  echo "============================================================================================================================"
  mkdir -p $subdir
cd $subdir
chcopy="W"${ch#w}
cat > $subdir/tempfit << EOF
Channel: $chcopy
Var: $var
SqrtS: ${sqrt}
isRooFit: 1
#MC_scale: 0.95
ut_cut: $ptw 
Data: $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/data.root
+MC:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/dibo.root
+MC_name: Di-Boson
+MC:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/top.root
+MC_name: Top
+MC:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/Wtau.root
+MC_name: W#to#tau#nu
+MC:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/Z.root
+MC_name: Z
+MC:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/flip.root
+MC_name: ChargeFlip
+MC:  $curpath/../Merge/MergeHist/${sqrt}TeV/$ch/W.root
+MC_name: Signal
cuttight: $tightcut
cutloose: $loosecut

EOF
runMJ --input tempfit  --fit 1
mv output/* ./
rm -rf output

cat > $workpath/PTW_$ptw/${sqrt}TeV/$ch/tempfit_$var << EOF
+Var: $var
EOF
b=0
while [ $b -lt $(( len_iso-1 )) ]
do
cat >> $workpath/PTW_$ptw/${sqrt}TeV/$ch/tempfit_$var << EOF
+Iso_up: ${array_iso[$(( b+1 ))]}
+Iso_down: ${array_iso[$b]}
+Result: $workpath/PTW_$ptw/${sqrt}TeV/$ch/$var/${array_iso[$b]}_${array_iso[$(( b+1 ))]}_MJoutput.txt
EOF

b=$(( b+1 ))
done

l=$(( l+1 ))
done
echo ""
echo "============================================================================================================================"
echo " Scanning " "      CME : " ${sqrt} "      Channel : " $ch
echo "============================================================================================================================"

cd $workpath/PTW_$ptw/${sqrt}TeV/$ch/
runMJ --scan 1 --input $workpath/PTW_$ptw/${sqrt}TeV/$ch/

k=$(( k+1 ))
done
j=$(( j+1 ))
done
i=$(( i+1 ))
done
cd $curpath


#  LiFit Result/$ch/
#  mv ScanFit/testFit.png ScanFit/${ch}.png
#  mv ScanFit/ScanFit.txt ScanFit/${ch}.txt

cd $curpath

