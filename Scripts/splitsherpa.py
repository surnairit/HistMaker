#!/usr/bin/env python

import ROOT, sys, glob, argparse
import numpy as np
from array import array
import csv

parser = argparse.ArgumentParser()
parser.add_argument('--inputfiles',
                    type=str,
                    default='../Processing/Inputs/liverpool/*Sherpa*Wenu*txt',
                    help='list of txt files with input minitrees')
parser.add_argument('--outputfile1', type=str, default='Wplus', help='Output file base1')
parser.add_argument('--outputfile2', type=str, default='', help='Output file base2, leave empty for no split')
args = parser.parse_args()

maxEvt = -1

inputfiles = []
for infile in glob.glob(args.inputfiles):
    for inputs in open(infile):
        inputfiles.append(inputs.strip())
inputfiles.sort()

print inputfiles

outputfile1 = args.outputfile1
outputfile2 = args.outputfile2

xsecdb = {}
for row in open('PMGxsecDB_mc16.txt'):
    sprow = row.split()
    if len(sprow) < 5: continue
    xsecdb[int(sprow[0])] = float(sprow[2]) * float(sprow[3]) * float(sprow[4])
xsecdb[364384] = 1.
xsecdb[364385] = 1.

#print xsecdb

sumWDB = {}
wgtDB = {}
firstInList = 0

# pre-loop to get sum weights
for infile in inputfiles:
    print "Processing", infile

    f = ROOT.TFile.Open(infile)

    cfhist = f.Get("CutFlow")

    mtree = f.Get("treeAnaWZ")
    mtree.GetEntry(0)
    channel = mtree.mcChannelNumber
    print "Xsec*filter*kfact for", channel, "is", xsecdb[channel]
    if channel in sumWDB:
        print "Additional file of channel", channel
        sumWDB[channel] += cfhist.GetBinContent(41)
    else:
        print "First file of channel", channel
        sumWDB[channel] = cfhist.GetBinContent(41)

    if firstInList == 0:
        print "Master channel!"
        firstInList = channel

    f.Close()

for k, w in sumWDB.iteritems():
    wgtDB[k] = (sumWDB[firstInList] / xsecdb[firstInList]) / (w / xsecdb[k])
    print k, w, xsecdb[k], wgtDB[k]

mcChannelNumber = [np.zeros(1, dtype=np.uint32), np.zeros(1, dtype=np.uint32)]
www = [ROOT.std.map('string', 'float')(), ROOT.std.map('string', 'float')()]
ifile = 0

for infile in inputfiles:
    print "Processing", infile

    outfile = []
    outfile.append(ROOT.TFile(outputfile1 + "_" + str(ifile) + ".root", 'recreate'))
    if len(outputfile2) > 0:
        outfile.append(ROOT.TFile(outputfile2 + "_" + str(ifile) + ".root", 'recreate'))

    f = ROOT.TFile.Open(infile)
    cfhist = f.Get("CutFlow")
    mtree = f.Get("treeAnaWZ")

    ntree = []
    cfcopy = []
    for of in outfile:
        of.cd()
        ntree.append(mtree.CloneTree(0))
        cfcopy.append(cfhist.Clone())
    for i in range(len(outfile)):
        ntree[i].SetBranchAddress('mcChannelNumber', mcChannelNumber[i])
        ntree[i].SetBranchAddress('EventWeight', www[i])
        cfcopy[i].Reset()

    maxEvtFile = mtree.GetEntries()
    if maxEvt > 0: maxEvtFile = maxEvt
    for i in range(maxEvtFile):
        if (i % 10000 == 0): print "%s / %s " % (i, maxEvtFile)
        mtree.GetEntry(i)

        idx = 0
        if len(outfile) > 1 and mtree.tneutrino_pdgId[0] < 0:
            idx = 1

        # copy and possibly modify weights
        # reject large-weight events
        for w in mtree.EventWeight:
            #print w.first, w.second
            if w.first == "gen":  # Main generator event
                x = w.second
                if abs(x) > 100:
                    print "Reset large wgt event", x
                    x = 1.
                x *= wgtDB[mtree.mcChannelNumber]
                www[idx][w.first] = x
                cfcopy[idx].Fill(1, 1.)
                cfcopy[idx].Fill(40, x)
                cfcopy[idx].Fill(41, x**2)
            else:  # other weights
                www[idx][w.first] = w.second

        # change mcChannelNumber
        mcChannelNumber[idx][0] = firstInList + 100000 * (idx + 1)
        #print idx, sumW

        ntree[idx].Fill()

    print ifile, cfcopy[0].GetBinContent(41), cfcopy[-1].GetBinContent(41)
    ifile += 1

    for of in outfile:
        of.Write('', ROOT.TObject.kOverwrite)
        of.Close()
