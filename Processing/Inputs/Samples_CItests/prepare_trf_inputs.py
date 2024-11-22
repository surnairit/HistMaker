import ROOT

# parameters
vars = ["met", "mT", "elPt", "muPt"]
cut = "cut7"
## bins
mtmin = 50000
mtmax = 100000
mtnbins = 25
metmin = 25000
metmax = 55000
metnbins = 30
ptmin = 25000
ptmax = 55000
ptnbins = 30


def rm_empty(h):
    for i in range(1, h.GetNbinsX() + 1):
        if h.GetBinContent(i) <= 0:
            h.SetBinContent(i, 1e-6)


def restrict_range(h, v="mT"):
    if v == "mT":
        nbins = mtnbins
        xmin = mtmin
        xmax = mtmax
    elif v == "met":
        nbins = metnbins
        xmin = metmin
        xmax = metmax
    else:
        nbins = ptnbins
        xmin = ptmin
        xmax = ptmax
    hnew = ROOT.TH1D("hnew", "", nbins, xmin, xmax)
    for inew in range(1, hnew.GetNbinsX() + 1):
        i = h.FindBin(hnew.GetBinCenter(inew))
        hnew.SetBinContent(inew, h.GetBinContent(i))
        hnew.SetBinError(inew, h.GetBinError(i))
    name = h.GetName()
    title = h.GetTitle()
    h = hnew
    h.SetName(name)
    h.SetTitle(title)
    rm_empty(h)
    return h


def prepare_inputs_1file(input_name, output_name, variables, norm={}):
    tf_in = ROOT.TFile(input_name)
    tf_out = ROOT.TFile(output_name, "RECREATE")

    hnom = {}

    keyList = tf_in.GetListOfKeys()
    for key in keyList:
        cl = ROOT.gROOT.GetClass(key.GetClassName())
        if not cl.InheritsFrom("TDirectoryFile"):
            continue
        if not "nuSelection" in key.GetName():
            continue
        key = key.ReadObj()
        keyList2 = key.GetListOfKeys()
        for key2 in keyList2:
            cl2 = ROOT.gROOT.GetClass(key2.GetClassName())
            if not cl2.InheritsFrom("TH1D"):
                continue
            hname = str(key2.GetName())
            for v in variables:
                if hname.startswith(v + "_" + cut):
                    # print(hname)
                    h = key.Get(hname)
                    h = restrict_range(h, v)
                    if hname == v + "_" + cut:
                        hnom[v] = h
                    else:
                        h.Add(hnom[v])
                    if v in norm.keys() and norm[v] > 0 and h.Integral() > 0:
                        h.Scale(norm[v] / h.Integral())
                    tf_out.cd()
                    h.Write()

    tf_out.Close()
    tf_in.Close()


prepare_inputs_1file("wenu_data.root", "wenu_data_trf.root", vars)
prepare_inputs_1file("wmunu_data.root", "wmunu_data_trf.root", vars)

# get the data histos for normalisation
tf_data_el = ROOT.TFile("wenu_data_trf.root")
hdata_el_norm = {}
for v in vars:
    hdata_el = tf_data_el.Get(v + "_cut7")
    if hdata_el:
        hdata_el_norm[v] = hdata_el.Integral()
    else:
        hdata_el_norm[v] = -1
tf_data_el.Close()
tf_data_mu = ROOT.TFile("wmunu_data_trf.root")
hdata_mu_norm = {}
for v in vars:
    hdata_mu = tf_data_mu.Get(v + "_cut7")
    if hdata_mu:
        hdata_mu_norm[v] = hdata_mu.Integral()
    else:
        hdata_mu_norm[v] = -1
tf_data_mu.Close()

prepare_inputs_1file("wenu_mc.root", "wenu_mc_trf.root", vars, hdata_el_norm)
prepare_inputs_1file("wmunu_mc.root", "wmunu_mc_trf.root", vars, hdata_mu_norm)
