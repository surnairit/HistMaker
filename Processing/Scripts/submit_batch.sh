# arguments
CONFIG=$1
INPUTS=$2

i=0

for aaa in `cat $INPUTS`; do

    (( i = $i + 1 ))
    rm -f split${i}_$INPUTS
    echo $aaa > split${i}_$INPUTS
    bsub -q 8nh -run_batch.sh `pwd`/$CONFIG `pwd`/split${i}_$INPUTS

done

