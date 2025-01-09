import argparse

parser = argparse.ArgumentParser()
parser.add_argument('inputs', type=str, nargs='+', help='Input .dat files')
parser.add_argument('output', type=str, help='Ouput ROOT file')
parser.add_argument('--tag', type=str, default='nominal', help='Tag for the histogram variation to read')
parser.add_argument('--prefix', type=str, default='', help='Prefix for each variation for the directory names in the output')
parser.add_argument('--suffix', type=str, default='', help='Suffix for each variation for the directory names in the output')
parser.add_argument('--smooth', action='store_true', help='Detect and fix jumps in the distribution')
args = parser.parse_args()

import ROOT
import numpy as np

tf_out = ROOT.TFile.Open(args.output, "RECREATE")


def smooth(y, dy):
    '''
    Detect and smooth out jumps in the distribution
    '''
    yout, dyout = [], []
    n = len(y)
    for i in range(n):
        ok = True
        if i > 0 and i < n - 1 and (dy[i] > 3 * dy[i - 1] or dy[i] > 3 * dy[i + 1]):  # looks like an outlier
            ok = False
        if ok:
            yout.append(y[i])
            dyout.append(dy[i])
        else:
            yout.append((y[i - 1] + y[i + 1]) / 2)
            dyout.append((dy[i - 1] + dy[i + 1]) / 2)
    return yout, dyout


for filename in args.inputs:
    inhist = False
    name = ""
    title = ""
    readdata = False
    x, y, dy = [], [], []
    with open(filename) as f:
        hname = filename.replace('.dat', '').split('/')[-1]
        if 'pt' in hname:
            hname = 'ptzloose'
        elif 'y' in hname:
            hname = 'yzloose'
        elif 'm' in hname:
            hname = 'mzloose'
        for l in f:
            l = l.strip()

            # if we are not inside an histo: look for "BEGIN HISTO1D" keyword
            if not inhist:
                if not "BEGIN HISTO1D" in l:
                    continue
                else:
                    tag = l.split('[')[1].split(']')[0]
                    if tag == args.tag:
                        inhist = True
                        name = l.split('/')[1].split('[')[0]
                        name = args.prefix + name + args.suffix
                    continue
            else:
                if not readdata:
                    if l.startswith("Title="):
                        title = l.split('=')[1]
                        continue
                    if 'errminus' in l:
                        readdata = True
                        x, y, dy = [], [], []
                        continue
                else:
                    if "END HISTO1D" in l:
                        readdata = False
                        inhist = False

                        # remove outliers if requested
                        if args.smooth:
                            y, dy = smooth(y, dy)

                        # make histo
                        x2 = [xx[0] for xx in x]
                        x2.append(x[-1][1])
                        x2 = sorted(x2)
                        xbins = np.array(x2, dtype='float64')
                        h = ROOT.TH1D(hname, title, len(xbins) - 1, xbins)
                        for i in range(0, len(y)):
                            h.SetBinContent(i + 1, y[i])
                            h.SetBinError(i + 1, dy[i])
                        #  if args.smooth:
                        #  h.Smooth()
                        if not tf_out.Get(name):
                            tf_out.cd()
                            tf_out.mkdir(name)
                        tf_out.cd(name)
                        h.Write()
                    else:
                        l = l.split('\t')
                        l = [float(x) for x in l]
                        x.append((l[0], l[1]))
                        y.append(l[2])
                        dy.append(l[3] + l[4] / 2)

tf_out.Close()
