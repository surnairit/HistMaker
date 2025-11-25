#ifndef SELECTOR_CXX
#define SELECTOR_CXX

#include "Selector.h"

Selector::Selector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                   string cutname, string cutfile, string selectortype,
                   ConfigTool* config, bool isMC, double sqrts, int year)
    : m_treeIn(treeIn),
      m_treeOut(treeOut),
      m_selectorType(selectortype),
      m_config(config),
      m_cutName(cutname),
      m_cutFile(cutfile),
      m_objectCuts(cutname, cutfile, selectortype),
      m_isMC(isMC),
      m_sqrts(sqrts),
      m_year(year) {

    // clear counters

    nselObject.resize(m_objectCuts.cutList().size());
    nselObject.clear();
    nwselObject.resize(m_objectCuts.cutList().size());
    nwselObject.clear();
    nwselObjectSW2.resize(m_objectCuts.cutList().size());
    nwselObjectSW2.clear();
    m_objectTTF =
        new TTreeFormula("TTF", m_objectCuts.finalCut(), m_treeIn->getTree());

    // prepare TTreeFormulas : sequential cuts, for counters

    int ncut = m_objectCuts.cutSequence().size();
    for (int icut = 0; icut < ncut; icut++) {
        char name[99];
        sprintf(name, "objectcut%d", icut);
        m_objectTTFs.push_back(new TTreeFormula(
            name, m_objectCuts.getSingleCut(icut), m_treeIn->getTree()));
    }

    // settings and flags

    // ... calibration data

    m_calibPath = m_config->getStringParam(
        "CALIBCORRPATH",
        "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/");
    m_calibTag = m_config->getStringParam("CALIBCORRTAG", "2018_v00/");
    std::cout << "CALIBCORRPATH/CALIBCORRTAG = "
              << (m_calibPath + "/" + m_calibTag).c_str() << std::endl;
    m_drawVariations = m_config->getBoolParam(
        "DRAW_WEIGHTS", false);  // plot variations weights
    m_VarWeightAbsCut = m_config->getFloatParam(
        "VARWEIGHT_ABSCUT",
        1e6);  // cut on the variation weights in the replicas only

    // ... spam

    m_DEBUG = abs(m_config->getIntParam("DEBUG"));
}

Selector::~Selector() {

    if (m_selectorType != "Event") {
        delete m_objectTTF;
        for (vector<TTreeFormula*>::iterator it = m_objectTTFs.begin();
             it != m_objectTTFs.end(); it++)
            delete *it;
        for (vector<HistManager*>::iterator it = m_histmgr.begin();
             it != m_histmgr.end(); it++)
            delete *it;
    }
}

void Selector::UpdateTTFNames(string name) {

    stringstream ss;
    ss << name << "TTF";
    m_objectTTF->SetName(ss.str().c_str());

    int ncut = m_objectCuts.cutSequence().size();
    for (int icut = 0; icut < ncut; icut++) {
        stringstream sst;
        sst << name << "cut" << icut;
        m_objectTTFs[icut]->SetName(sst.str().c_str());
    }
}

void Selector::UpdateFormulaLeaves() {

    m_objectTTF->UpdateFormulaLeaves();
    for (unsigned int icut = 0; icut < m_objectCuts.cutSequence().size();
         icut++)
        m_objectTTFs[icut]->UpdateFormulaLeaves();
    for (unsigned int ihist = 0; ihist < m_histmgr.size(); ihist++)
        m_histmgr[ihist]->UpdateFormulaLeaves();
}

void Selector::Summary(float scale) {

    int cutsize = m_objectCuts.cutSequence().size();
    std::cout << std::endl
              << "Selector : " << getType() << " / " << getName() << std::endl;
    for (int i = 0; i < cutsize; i++)
        std::cout << "  Nmc = " << setw(12) << nselObject[i]
                  << "  | Nmc,wt. = " << setw(12) << nwselObject[i]
                  << "  | Nexp = " << setw(12) << nwselObject[i] * scale
                  << "  | CUT : " << m_objectCuts.cutList()[i] << std::endl;
    std::cout << std::endl;
}

void Selector::WriteHists(string substr, float scale, string dirsuffix,
                          string hsuffix, bool doAll, bool doWeights) {

    if (m_histmgr.size() == 0)
        return;

    string dirname = m_cutName + dirsuffix;

    if (doAll) {
        for (unsigned int ihist = 0; ihist < m_histmgr.size(); ihist++)
            if (hsuffix == "")
                m_histmgr[ihist]->Write(dirname, substr, scale);
            else
                m_histmgr[ihist]->Write(dirname, substr, scale, hsuffix);
    } else {
        unsigned int ihist = m_histmgr.size() - 1;
        if (hsuffix == "")
            m_histmgr[ihist]->Write(dirname, substr, scale);
        else
            m_histmgr[ihist]->Write(dirname, substr, scale, hsuffix);
    }

    if (doWeights && m_weightVariations.size() > 0) {
        dirname += "_WeightVariations";
        for (unsigned int ihist = 0; ihist < m_histmgr.size(); ihist++) {
            m_histmgr[ihist]->WriteReplicas(dirname, substr, scale);
            if (m_drawVariations)
                m_histmgr[ihist]->WriteWeightHists(dirname, substr, scale);
        }
    }
}

void Selector::WriteHistsVeto(string substr, float scale, string dirsuffix) {

    if (m_histmgr.size() == 0)
        return;

    string dirname = m_cutName + dirsuffix;
    for (unsigned int ihist = 0; ihist < m_histmgr.size(); ihist++)
        m_histmgr[ihist]->WriteVeto(dirname, substr, scale);
}

void Selector::setHistograms(string path, string name, string type,
                             int nlevels) {

    int cutsize = m_objectCuts.cutSequence().size();
    m_nLevels = min(nlevels, cutsize);

    for (int i = 0; i < cutsize; i++) {
        if (i < cutsize - m_nLevels)
            continue;
        string suffix = "cut" + std::to_string(i);
        m_histmgr.push_back(new HistManager(m_treeIn->getTree(), path, name,
                                            type, suffix, m_DEBUG));
    }
}

void Selector::addHistogramVariations(vector<string> names,
                                      vector<string> wildcards,
                                      vector<string> veto) {

    // for now, add variations only for last cut level
    int ilast = (int)m_histmgr.size() - 1;

    if (ilast >= 0) {
        m_histmgr[ilast]->setReweightFlags(wildcards, veto);
        m_histmgr[ilast]->BookReplicas(names, m_DEBUG);
    }

    if (m_drawVariations)
        m_histmgr[ilast]->BookWeightHists(names, m_DEBUG);
}

void Selector::addWeightVariations(vector<double> values) {

    for (int i = 0; i < (int)values.size(); i++)
        m_weightVariations.push_back(values[i]);
}

TH1D* Selector::getCutFlow(float scale) {

    int cutsize = m_objectCuts.cutSequence().size();
    CutFlow = new TH1D((m_cutName + "CutFlow").c_str(),
                       (m_cutName + "CutFlow").c_str(), cutsize, -0.5,
                       -0.5 + cutsize);
    CutFlow->Sumw2(kTRUE);
    for (int i = 1; i <= cutsize; i++) {
        CutFlow->SetBinContent(i, nwselObject[i - 1]);
        CutFlow->SetBinError(i, TMath::Sqrt(nwselObjectSW2[i - 1]));
        CutFlow->GetXaxis()->SetBinLabel(
            i, m_objectCuts.getTLatexDescription(i - 1));
    }
    CutFlow->Scale(scale);
    return CutFlow;
}

bool Selector::checkNdata(int n_obj) {

    unsigned int cutsize = m_objectCuts.cutSequence().size();
    int ndat = m_objectTTF->GetNdata();

    if (ndat != n_obj) {
        std::cout << m_selectorType << "::checkNdata problem - ndat = " << ndat
                  << " / " << m_selectorType << "_n = " << n_obj
                  << "  ==> Cut(s) badly defined" << std::endl;
        return false;
    }

    if (cutsize > 1) {
        for (unsigned int icut = 0; icut < cutsize; icut++)
            m_objectTTFs[icut]->GetNdata();
    }

    return true;
}

bool Selector::selectionLoop() {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    if (!fillAll()) {
        WHEREAMI();
        std::cout << "\t fillAll() returned FALSE - shouldn't happen, check!"
                  << std::endl;
        return false;
    }

    m_indexPass.clear();
    m_indexFail.clear();

    // Get cut size
    int partmax = 0;

    if (print_debug) {
        WHEREAMI();
        std::cout << "  Selector type: " << m_selectorType
                  << "; name: " << m_cutName << "; looping over cuts"
                  << std::endl;
    }

    int cutsize = (int)m_objectCuts.cutSequence().size();
    for (int icut = 0; icut < cutsize; icut++) {

        //      Run over all particles remaining
        partmax = m_objectTTFs[icut]->GetNdata();

        if (print_debug)
            std::cout << "  - cut: " << icut
                      << "; description: " << m_objectCuts.getDescription(icut)
                      << "; " << partmax << " instances" << std::endl;

        for (int ipart = 0; ipart < partmax; ipart++) {

            if (icut > 0 && find(m_indexFail.begin(), m_indexFail.end(),
                                 ipart) != m_indexFail.end())
                continue;

            if (m_objectTTFs[icut]->EvalInstance(ipart)) {

                double weight = getWeight(Selector::Total, ipart);
                nselObject[icut] += 1;
                nwselObject[icut] += weight;
                nwselObjectSW2[icut] += weight * weight;

                if (print_debug) {
                    std::cout << "    Instance nb: " << ipart << " / "
                              << partmax << " -> selected for this cut"
                              << std::endl;
                    std::cout << "    Weight:      " << weight << std::endl;
                    std::cout << "    Counter:     " << nselObject[icut]
                              << std::endl;
                    std::cout << "    Counter,wt.: " << nwselObject[icut]
                              << std::endl;
                    std::cout << "    SumW2:     " << nwselObjectSW2[icut]
                              << std::endl;
                }

                if (m_histmgr.size() > 0 && icut >= cutsize - m_nLevels) {

                    int ihist = icut - cutsize + m_nLevels;

                    if (partmax == 1) {

                        m_histmgr[ihist]->Fill(
                            weight, false);  // 1 object -> one weighted entry
                        if (icut == cutsize - 1 &&
                            m_weightVariations.size() > 0) {
                            m_histmgr[ihist]->FillReplicas(
                                weight, m_weightVariations, m_VarWeightAbsCut,
                                false);  // 1 object -> one weighted entry
                            if (m_drawVariations)
                                m_histmgr[ihist]->FillWeightHists(
                                    m_weightVariations);
                        }

                    } else

                        m_histmgr[ihist]->Fill(
                            ipart, weight,
                            false);  // several objects -> fill each. Should
                                     // merge this code
                }

                if (icut == cutsize - 1) {

                    if (print_debug) {
                        std::cout << "    Instance " << ipart
                                  << " -> fully selected " << std::endl;
                        std::cout << "    Event : " << m_treeIn->RunNumber
                                  << " / " << m_treeIn->EvtNumber
                                  << " ; Selector : " << m_cutName << endl;
                    }

                    m_indexPass.push_back(ipart);
                }

            } else {

                if (print_debug)
                    std::cout << "    Instance " << ipart << " / " << partmax
                              << " -> rejected for this cut" << std::endl;

                m_indexFail.push_back(ipart);
            }
        }
    }

    if (!fillSelected()) {
        WHEREAMI();
        std::cout
            << "\t fillSelected() returned FALSE - shouldn't happen, check!"
            << std::endl;
        return false;
    }

    if (!m_indexPass.empty())
        return true;
    return false;
}

int Selector::getCutSize() {

    return m_objectCuts.cutSequence().size() - 1;
}

bool Selector::passPtVarConeIso(string conetype, float minval, float maxval,
                                std::map<std::string, float> isomap, float pt,
                                float pt_cap_value, bool dividebypt = false,
                                bool applyptcap = false) {
    if (conetype == "")
        return true;
    if (!dividebypt)
        pt = 1.;
    if (applyptcap)
        pt = pt > pt_cap_value ? pt_cap_value : pt;
    if (conetype != "ptvarcone20" && conetype != "ptvarcone30" &&
        conetype != "ptvarcone40" && conetype != "ptcone20") {
        WHEREAMI();
        std::cout << "Isolation cone type " << conetype
                  << " not supported. Must be ptvarcone20/30/40 or ptcone20."
                  << std::endl;
        throw std::exception();
    }
    return isomap[conetype] / pt > minval && isomap[conetype] / pt < maxval;
}

bool Selector::passTopoEtConeIso(string conetype, float minval, float maxval,
                                 std::map<std::string, float> isomap, float pt,
                                 bool dividebypt = false) {
    if (conetype == "")
        return true;
    if (!dividebypt)
        pt = 1.;
    if (conetype != "topoetcone20" && conetype != "topoetcone30" &&
        conetype != "topoetcone40" && conetype != "topoetcone20ptCorrection" &&
        conetype != "topoetcone30ptCorrection" &&
        conetype != "topoetcone40ptCorrection") {
        WHEREAMI();
        std::cout << "Isolation cone type " << conetype
                  << " not supported. Must be topoetcone20/30/40 or "
                     "topoetcone20/30/40ptCorrection"
                  << std::endl;
        throw std::exception();
    }
    return isomap[conetype] / pt > minval && isomap[conetype] / pt < maxval;
}

#endif
