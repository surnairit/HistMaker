import os

cme = 5
lepton = "e"

Cat_uT = [5., 10., 15., 20., 25.]
Cat_lEta = [0.6, 1.2, 1.8, 2.47]

if cme == 13:
    Cat_uT = [5., 10., 15., 20., 25.]
if lepton == "mu":
    Cat_lEta = [0.8, 1.4, 2.0, 2.4]

#output file
cfgname = "W" + lepton + "nu.histos"

#observables
obs_uT = 'recoW_tlv.Pt()/1000.'
obs_lEta = 'abs(elcut_tlv.Eta())'
obs_mT = 'recoW_mT/1000.'
obs_ptl = 'elcut_tlv.Pt()/1000.'
fill_name_mT = 'mT'
fill_name_ptl = 'ptl'
fill_unit_mT = 'm_{T} [GeV]'
fill_unit_ptl = 'p_{T}^{e} [GeV]'
if lepton == "mu":
    obs_lEta = 'abs(mucut_tlv.Eta())'
    obs_ptl = 'mucut_tlv.Pt()/1000.'
    fill_unit_ptl = 'p_{T}^{#mu} [GeV]'

#binning
NBins_mT = 100
rangeMin_mT = 0  # [GeV]
rangeMax_mT = 200  # [GeV]
NBins_ptl = 100
rangeMin_ptl = 0  # [GeV]
rangeMax_ptl = 100  # [GeV]

cfgout = open(cfgname, "w")  #open the .histos file
cfgout.write('Event:\n')  #beginning of the .histos

# histograms for control plots
if lepton == "e":
    cfgout.write('- ["nel;       n_{cand}",                      "1>0",               "elcut_n", 5, 0, 5 ]\n')
    cfgout.write(
        '- ["elEta;     #eta_{e}",                      "1>0",               "elcut_tlv.Eta()", -2.47, -2.37, -2.01, -1.81, -1.52, -1.37, -1.15, -0.8, -0.6, -0.1, 0, 0.1, 0.6, 0.8, 1.15, 1.37, 1.52, 1.81, 2.01, 2.37, 2.47" ]\n'
    )
    cfgout.write('- ["elPt;      p_{T}^{e}",                     "1>0",               "elcut_tlv.Pt()/1000", 100, 0, 100 ]\n')
    cfgout.write(
        '- ["elPt_vs_Eta; p_{T}^{e} vs #eta_{e}",       "1>0",               "elcut_tlv.Pt()/1000.", 100, 0, 100, "elcut_tlv.Eta()", 50, -2.5, 2.5 ]\n'
    )
    cfgout.write('- ["uT;        u_{T} [GeV]",                   "1>0",               "recoW_tlv.Pt()/1000",  100, 0, 100 ]\n')
    cfgout.write('- ["met;       E_{T}^{miss} [GeV]",            "1>0",               "met_tlv.Pt()/1000", 100, 0, 100 ]\n')
    cfgout.write('- ["mT;        m_{T}^{W} [GeV]",               "1>0",               "recoW_mT/1000.", 100, 0, 200 ]\n')
    cfgout.write(
        '- ["elPt_vs_mT;  p_{T}^{e} vs mT [GeV]",       "1>0",               "elcut_tlv.Pt()/1000",  100, 0, 100,  "recoW_mT/1000.",  100, 0, 200]\n'
    )
    cfgout.write('- ["SET;       #Sum E_{T} [GeV]",              "1>0",               "sumEt/1000",  100, 0, 1000 ]\n')
    cfgout.write('- ["SETUE;     #Sum E_{T} - u_{T} [GeV]",      "1>0",               "sumEtUE/1000",  100, 0, 1000 ]\n')
else:
    cfgout.write('- ["nmu;       n_{cand}",                      "1>0",               "mucut_n", 5, 0, 5 ]\n')
    cfgout.write(
        '- ["muEta;     #eta_{#mu}",                    "1>0",               "mucut_tlv.Eta()", "-2.4, -1.918, -1.348, -1.1479, -1.05,  -0.908, -0.476, 0, 0.476, 0.908, 1.05, 1.1479, 1.348, 1.918, 2.4" ]\n'
    )
    cfgout.write('- ["muPt;      p_{T}^{#mu} [GeV]",             "1>0",               "mucut_tlv.Pt()/1000", 100, 0, 100 ]\n')
    cfgout.write(
        '- ["muPt_vs_Eta; p_{T}^{#mu} vs #eta_{#mu}",   "1>0",               "mucut_tlv.Pt()/1000.", 100, 0, 100, "mucut_tlv.Eta()", 50, -2.5, 2.5 ]\n'
    )
    cfgout.write('- ["uT;        u_{T} [GeV]",                   "1>0",               "recoW_tlv.Pt()/1000",  100, 0, 100 ]\n')
    cfgout.write('- ["met;       E_{T}^{miss} [GeV]",            "1>0",               "met_tlv.Pt()/1000", 100, 0, 100 ]\n')
    cfgout.write('- ["mT;        m_{T}^{W} [GeV]",               "1>0",               "recoW_mT/1000", 100, 0, 200 ]\n')
    cfgout.write(
        '- ["muPt_vs_mT; p_{T}^{#mu} vs mT [GeV]",      "1>0",               "mucut_tlv.Pt()/1000",  100, 0, 100,  "recoW_mT/1000.",  100, 0, 200]\n'
    )
    cfgout.write('- ["SET;       #Sum E_{T} [GeV]",              "1>0",               "sumEt/1000",  100, 0, 1000 ]\n')
    cfgout.write('- ["SETUE;     #Sum E_{T} - u_{T} [GeV]",      "1>0",               "sumEtUE/1000",  100, 0, 1000 ]\n')

# unrolled mT and ptl
for i_uT in range(len(Cat_uT)):  # loop over uT categories
    cond_uT = ''
    if i_uT == 0:
        cond_uT = obs_uT + '<' + str(Cat_uT[i_uT])
    else:
        cond_uT = obs_uT + '>' + str(Cat_uT[i_uT - 1]) + ' && ' + obs_uT + '<' + str(Cat_uT[i_uT])
    for i_lEta in range(len(Cat_lEta)):  # loop over lEta categories
        cond_lEta = ''
        if i_lEta == 0:
            cond_lEta = obs_lEta + '<' + str(Cat_lEta[i_lEta])
        else:
            cond_lEta = obs_lEta + '>' + str(Cat_lEta[i_lEta - 1]) + ' && ' + obs_lEta + '<' + str(Cat_lEta[i_lEta])
        lineout = '- [\"' + fill_name_mT + '_uT' + str(i_uT + 1) + '_lEta' + str(
            i_lEta + 1) + ';  ' + fill_unit_mT + '\", \"' + cond_uT + ' && ' + cond_lEta + '\",  \"' + obs_mT + '\",  ' + str(
                NBins_mT) + ', ' + str(rangeMin_mT) + ', ' + str(rangeMax_mT) + ']\n'
        cfgout.write(lineout)
        lineout = '- [\"' + fill_name_ptl + '_uT' + str(i_uT + 1) + '_lEta' + str(
            i_lEta + 1) + ';  ' + fill_unit_ptl + '\", \"' + cond_uT + ' && ' + cond_lEta + '\",  \"' + obs_ptl + '\",  ' + str(
                NBins_ptl) + ', ' + str(rangeMin_ptl) + ', ' + str(rangeMax_ptl) + ']\n'
        cfgout.write(lineout)
cfgout.close()  #close the .histos file
