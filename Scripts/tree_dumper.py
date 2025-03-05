from argparse import ArgumentParser

parser = ArgumentParser()
parser.add_argument("input", type=str, nargs='+', help="Input file(s)")
parser.add_argument("--treename", type=str, help="Tree name", required=True)
parser.add_argument("--vars", type=str, nargs='+', help="Branch(es) to be printed", required=True)
parser.add_argument("--sel", type=str, help="Selection to be applied", default="")
parser.add_argument("--nmax", type=int, help="Maximum entries to print", default=10)
args = parser.parse_args()

import ROOT

#  ROOT.EnableImplicitMT()

# input files into a TChain
tch = ROOT.TChain(args.treename)
for f in args.input:
    f = f.strip()
    if f.endswith(".root"):
        tch.Add(f)
    else:
        lines = []
        with open(f) as file:
            lines = file.readlines()
        for l in lines:
            l = l.strip()
            if len(l) == 0: continue
            if l.startswith('#'): continue
            tf = ROOT.TFile.Open(l)
            if tf.Get(args.treename):
                tch.Add(l)
            else:
                print("Could not find tree " + args.treename + " in file " + l)

# the data frame
df = ROOT.RDataFrame(tch)

# progress bar
#  ROOT.RDF.Experimental.AddProgressBar(df)

# sanity check on the variables
vars_toprint = []
for v in args.vars:
    if df.HasColumn(v):
        vars_toprint.append(v)
    else:
        print("ERROR no such branch: ", v)

r = df.Report()
df = df.Filter(args.sel, args.sel)
d = df.Display(vars_toprint, args.nmax)
print(d.AsString())
r.Print()
