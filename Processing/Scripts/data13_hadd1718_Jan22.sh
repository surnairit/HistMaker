#!/bin/bash

if [ "$#" -lt 1 ]; then
  echo "Usage: $0 SOURCEDIR"
  exit 1
fi
SOURCE=$1
if [ -f $SOURCE/Jan22/data17_WZ_lowMu_repro_13TeV.root ] && [ -f $SOURCE/Jan22/data18_WZ_lowMu_13TeV.root ]; then
  hadd -f $SOURCE/Jan22/data1718_WZ_lowMu_repro_13TeV.root $SOURCE/Jan22/data17_WZ_lowMu_repro_13TeV.root $SOURCE/Jan22/data18_WZ_lowMu_13TeV.root
else
  echo "files missing under Jan22 repository"
fi

