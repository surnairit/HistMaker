#!/bin/env python3

import argparse, os, subprocess, glob

files = glob.glob('subm*.sh')
fm = open("missing.txt","w")

for file in files:
    with open(file) as f:
        for line in f:
            for word in line.split():
                if "groups/WMass" in word:
                    dirname=word.replace("${OUTFILE}","")
                    break
        f.seek(0)
        for line in f:
            for word in line.split():
                if "OUTFILE=" in word:
                    outname=word.replace("OUTFILE=","").replace(";","")
                    if not os.path.exists(dirname+outname):
                        fm.write(dirname+outname + "\n")
                
