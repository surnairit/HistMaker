#!/usr/bin/env python

# copy full tree (to compress!)
import ROOT, sys, argparse
from array import array

parser = argparse.ArgumentParser()
parser.add_argument('--inputfile', type=str, help='Input .root File (HistMaker Output)')
parser.add_argument('--outputfile', type=str, default='out.root', help='Output .root File')
parser.add_argument('--lumiscale', type=float, default=0., help='Luminosity [pb^-1] to Scale genWeight')
args = parser.parse_args()

inputfile = args.inputfile
outputfile = args.outputfile
lumiscale = args.lumiscale

print "Compressing Microtree from %s to %s" % (inputfile, outputfile)

f = ROOT.TFile.Open(inputfile)
f.ls()
Dir = f.Get("MicroTree")
f.ls()
mtree = Dir.Get("microtree")
f.ls()
mtree.Show()
if (lumiscale != 0):
    lumiscale = lumiscale * (10**(12)) / ((f.Get("MicroTree").Get("microtree").GetEntries() * (10**(9))))

else:
    lumiscale = 1.
    print lumiscale

outputfile = ROOT.TFile(outputfile, 'recreate')
ntree = ROOT.TTree("ntree", "ntree")
ntree = mtree.CloneTree(0)

genWeightLumi = array('f', [0])
ntree.Branch('genWeightLumi', genWeightLumi, 'genWeightLumi/F')

for i in range(mtree.GetEntries()):
    if (i % 10000 == 0): print "%s / %s " % (i, mtree.GetEntries())
    mtree.GetEntry(i)
    genWeightLumi[0] = (mtree.genWeight) * lumiscale
    ntree.Fill()

ntree.GetListOfBranches().Sort()
outputfile.Write('', ROOT.TObject.kOverwrite)
outputfile.Close()
