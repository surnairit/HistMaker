#!/bin/bash

old='davs://ccdavatlas.in2p3.fr:2880/atlaslocalgroupdisk/rucio/user/fballi'
new='/data/silo01/users/backes/W_Samples/fballi'

for file in *.txt; do
    sed -i "s|$old|$new|g" "$file"
done
