import argparse

parser = argparse.ArgumentParser()
parser.add_argument('input', type=str, help='Input ROOT file')
parser.add_argument('output', type=str, help='Output ROOT file')
args = parser.parse_args()

print("Going to copy objects from " + args.input + " to " + args.output)

import ROOT


def copy(source, dest):
    keyList = source.GetListOfKeys()
    for key in keyList:
        cl = ROOT.gROOT.GetClass(key.GetClassName())
        if cl.InheritsFrom("TDirectoryFile"):
            dest2 = dest.mkdir(key.GetName())
            dest2.cd()
            copy(key.ReadObj(), dest2)
            dest.cd()
        else:
            key.ReadObj().Write(key.GetName())


tf_in = ROOT.TFile(args.input)
tf_out = ROOT.TFile(args.output, 'RECREATE')

copy(tf_in, tf_out)

tf_out.Close()
tf_in.Close()
print("Done!")
