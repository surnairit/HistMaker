# produce list_data.py

import argparse

parser = argparse.ArgumentParser()
parser.add_argument('--input',
                    type=str,
                    default="/cvmfs/atlas.cern.ch/repo/sw/database/GroupData/dev/PMGTools/PMGxsecDB_mc16.txt",
                    help="Input xsec DB from PMG")
args = parser.parse_args()


# a function
def shortname(s):
    if "ggToee" in s:
        return "ggee"
    elif "ggTomumu" in s:
        return "ggmumu"
    elif "ggTotautau" in s:
        return "ggtautau"
    elif "bbTo" in s or "ccTo" in s or "423300" in s:
        return "multijet"
    elif "_top" in s or "_antitop" in s:
        return "singletop"
    elif "ttbar" in s or "_tt_" in s:
        return "ttbar"
    elif "Wminenu" in s or "Wminusenu" in s or "Wenu_minus" in s:
        return "Wminusenu"
    elif "Wplusenu" in s or "Wplusenu" in s or "Wenu_plus" in s:
        return "Wplusenu"
    elif "Wminmunu" in s or "Wminusmunu" in s or "Wmunu_minus" in s:
        return "Wminusmunu"
    elif "Wplusmunu" in s or "Wplusmunu" in s or "Wmunu_plus" in s:
        return "Wplusmunu"
    elif "Wmintaunu" in s or "Wminustaunu" in s or "Wtaunu_minus" in s:
        return "Wminustaunu"
    elif "Wplustaunu" in s or "Wplustaunu" in s or "Wtaunu_plus" in s:
        return "Wplustaunu"
    elif "Wenu" in s:
        return "Wenu"
    elif "Wmunu" in s:
        return "Wmunu"
    elif "Wtaunu" in s:
        return "Wtaunu"
    elif "_Wt_" in s:
        return "Wtop"
    elif "WW" in s:
        return "WW"
    elif "WZ" in s:
        return "WZ"
    elif "ZZ" in s:
        return "ZZ"
    elif "Zee" in s:
        return "Zee"
    elif "Zmumu" in s:
        return "Zmumu"
    elif "Ztautau" in s:
        return "Ztautau"
    else:
        return "Unknown"


# main part
import ROOT

tr = ROOT.TTree('tr', '')
tr.ReadFile(args.input, "", "\t")
for e in tr:
    s = shortname(e.physics_short)
    if s == "Unknown":  # unknown / irrelevant process
        continue
    #  print(str(e.dataset_number) + " " + str(e.crossSection_pb/1000.) + " " + str(e.kFactor) + " " + str((float(e.relUncertUP)+float(e.relUncertDOWN))/2.) + " " + s + " " + e.physics_short)
    print(
        str(e.dataset_number) + " " + str(e.crossSection_pb * e.kFactor / 1000.) + " " + str(e.genFiltEff) + " " +
        str((float(e.relUncertUP) + float(e.relUncertDOWN)) / 2.) + " " + s + " " + e.physics_short)
