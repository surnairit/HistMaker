#!/bin/bash

for file in *.list; do
    sed -i 's|^/srv/Processing/Inputs/||' "$file"
done

