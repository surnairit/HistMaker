import ROOT, sys
from array import array
from argparse import ArgumentParser


def combine_PtY_M_to_PtYM(hPtY, hM):
    '''
    Combine a PtY (2D) histo and a (1D) M histo into a (3D) PtYM histo

    Arguments:
    - hPtY (TH2D): PtY histo (2D)
    - hM (TH1D): M histo (1D)

    Returns the PtYM (3D) histo
    '''
    print(hPtY.GetNbinsY())
    print(hPtY.GetYaxis().GetNbins())
    ptbins = hPtY.GetXaxis().GetXbins()
    # ybins = hPtY.GetYaxis().GetXbins() # does not work ?????
    ybins = [hPtY.GetYaxis().GetBinLowEdge(bin) for bin in range(1, hPtY.GetNbinsY() + 1)]
    ybins.append(hPtY.GetYaxis().GetBinUpEdge(hPtY.GetNbinsY() + 1))
    mbins = hM.GetXaxis().GetXbins()

    # conversion ot numpy arrays
    ptbins = array('d', [x for x in ptbins])
    ybins = array('d', [x for x in ybins])
    mbins = array('d', [x for x in mbins])
    print(len(ptbins), len(ybins), len(mbins))

    hPtYM = ROOT.TH3D("ptymzloose", "", len(mbins) - 1, mbins, len(ptbins) - 1, ptbins, len(ybins) - 1, ybins)

    # fill histo
    tot = hM.Integral()
    for im in range(0, len(mbins) + 2):
        cm = hM.GetBinContent(im) / tot
        # ce = hM.GetBinError(im)

        for ipt in range(0, len(ptbins) + 2):
            for iy in range(0, len(ybins) + 2):
                c = hPtY.GetBinContent(ipt, iy) * cm
                hPtYM.SetBinContent(im, ipt, iy, c)

    return hPtYM


# TODO
# For now, this script only merges PtY and M histos into PtYM.
# If needed, in the future, we could generalise to more use cases.

parser = ArgumentParser()
parser.add_argument('--inPtY', type=str, help='Input file with 2D pT-Y histos')
parser.add_argument('--inM', type=str, help='Input file with 1D M histos')
parser.add_argument('--outPtYM', type=str, help='Output with 3D PtYM histos')
parser.add_argument('--dirSourcePtY', type=str, nargs='+', help='Source directory[ies] for PtY')
parser.add_argument('--dirTargetPtY', type=str, nargs='+', help='Target directory[ies] for PtY')
parser.add_argument('--hnamePtY', type=str, default='ptyzloose', help='Name of PtY histo to combine (default: ptyzloose)')
parser.add_argument('--dirSourceM', type=str, nargs='+', help='Source directory[ies] for M')
parser.add_argument('--dirTargetM', type=str, nargs='+', help='Target directory[ies] for M')
parser.add_argument('--hnameM', type=str, default='mzloose', help='Name of M histo to combine (default: mzloose)')
args = parser.parse_args()

tf_pty = ROOT.TFile.Open(args.inPtY)
if not tf_pty.IsOpen():
    print("Error opening " + args.inPtY)
    sys.exit(1)
tf_m = ROOT.TFile.Open(args.inM)
if not tf_m.IsOpen():
    print("Error opening " + args.inM)
    sys.exit(1)
tf_out = ROOT.TFile.Open(args.outPtYM, "RECREATE")

# combine the sources
for dpty in args.dirSourcePtY:
    for dm in args.dirSourceM:
        name = "PtY_" + dpty + "_M_" + dm
        tf_out.cd()
        tdir = tf_out.mkdir(name)
        tdir.cd()
        # print(dpty+'/'+args.hnamePtY)
        # print(dm+'/'+args.hnameM)
        hpty = tf_pty.Get(dpty + '/' + args.hnamePtY)
        hm = tf_m.Get(dm + '/' + args.hnameM)
        h3d = combine_PtY_M_to_PtYM(hpty, hm)
        h3d.Write(h3d.GetName())

# combine the target
for dpty in args.dirTargetPtY:
    for dm in args.dirTargetM:
        name = "PtY_" + dpty + "_M_" + dm
        tf_out.cd()
        tdir = tf_out.mkdir(name)
        tdir.cd()
        # print(dpty+'/'+args.hnamePtY)
        # print(dm+'/'+args.hnameM)
        hpty = tf_pty.Get(dpty + '/' + args.hnamePtY)
        hm = tf_m.Get(dm + '/' + args.hnameM)
        h3d = combine_PtY_M_to_PtYM(hpty, hm)
        h3d.Write(h3d.GetName())

# tf_out.Write()
tf_out.Close()
