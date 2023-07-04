#!/bin/bash

if [ "$#" -lt 1 ]; then
  echo "Usage: $0 SOURCEDIR"
  exit 1
fi
SOURCE=$1
if [ -f $SOURCE/Bootstrap/data17_WZ_lowMu_repro_13TeV.root ] && [ -f $SOURCE/Bootstrap/data18_WZ_lowMu_13TeV.root ]; then
  hadd -f $SOURCE/Bootstrap/data1718_WZ_lowMu_repro_13TeV.root $SOURCE/Bootstrap/data17_WZ_lowMu_repro_13TeV.root $SOURCE/Bootstrap/data18_WZ_lowMu_13TeV.root
else
  echo "files missing under Bootstrap repository"
fi
if [ -f $SOURCE/Nominal/data17_WZ_lowMu_repro_13TeV.root ] && [ -f $SOURCE/Nominal/data18_WZ_lowMu_13TeV.root ]; then
  hadd -f $SOURCE/Nominal/data1718_WZ_lowMu_repro_13TeV.root $SOURCE/Nominal/data17_WZ_lowMu_repro_13TeV.root $SOURCE/Nominal/data18_WZ_lowMu_13TeV.root
else
  echo "files missing under Nominal repository"
fi

