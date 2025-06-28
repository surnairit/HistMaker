#!/bin/env python3

import os, glob, argparse
from tqdm import tqdm
import ROOT


def is_root_file_empty(file_path):
    root_file = None
    try:
        # Attempt to open the ROOT file
        root_file = ROOT.TFile.Open(file_path)
        ret = None
        if not root_file:
            print("Failed to open the ROOT file.")
            ret = None

        # Check if the file is empty
        keyList = root_file.GetListOfKeys()
        if not keyList:
            ret = None
        else:
            # check if at least one event was processed in one of the cutflow histos
            for key in keyList:
                if not key.GetName().endswith("CutFlow"):
                    continue
                if not ROOT.gROOT.GetClass(key.GetClassName()).InheritsFrom('TH1'):
                    continue
                h = key.ReadObj()
                if h.GetNbinsX() > 1 and h.GetBinContent(1) > 0:
                    ret = False
                    break
            ret = True
    except Exception as e:
        # Handle the exception (e.g., print an error message)
        print(f"An error occurred while opening the file: {e}")
        ret = None
    finally:
        # Ensure the file is closed after checking
        if root_file:
            root_file.Close()

    return ret


parser = argparse.ArgumentParser()
parser.add_argument('-cf', '--checkfiles', action='store_true', help='Check if output files are valid')
args = parser.parse_args()

files = glob.glob('subm*.sh')
filename_missing = "missing.txt"
filename_empty = "empty.txt"
fm = open(filename_missing, "w")
fe = open(filename_empty, "w")
nfile_missing = 0
nfile_empty = 0

for file in tqdm(files):
    with open(file) as f:
        for line in f:
            for word in line.split():
                if "groups/WMass" in word:
                    dirname = word.replace("${OUTFILE}", "")
                    break
        f.seek(0)
        for line in f:
            for word in line.split():
                if "OUTFILE=" in word:
                    ismissing = False
                    isempty = False
                    outname = word.replace("OUTFILE=", "").replace(";", "")
                    filename = dirname + outname
                    if not os.path.exists(filename):
                        ismissing = True
                    elif args.checkfiles:
                        # also check if file is not empty, if we need to
                        r = is_root_file_empty(filename)
                        if r is None:
                            ismissing = True
                        elif r is True:
                            isempty = True
                    if ismissing:
                        fm.write(filename + "\n")
                        nfile_missing += 1
                    elif isempty:
                        fe.write(filename + "\n")
                        nfile_empty += 1

print(str(nfile_missing) + " files found missing. See full list in " + filename_missing)
print(str(nfile_empty) + " files processed 0 event. See full list in " + filename_empty)
