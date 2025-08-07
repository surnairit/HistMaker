#include "HistManager.h"

#include "ConfigTool.h"
#include "Yaml/yaml.h"

int HistManager::counter = 0;

// CONSTRUCTORS
///////////////

// default constructor

HistManager::HistManager() : m_ncounts(0) {

    counter++;
    m_instanceCounter = counter;
}

// constructor with ntuple pointer

HistManager::HistManager(TTree* ptr) : m_ncounts(0), m_ntuplePointer(ptr) {

    counter++;
    m_instanceCounter = counter;
}

// constructor with ntuple pointer and file name; booking done

HistManager::HistManager(TTree* ptr, TString fileName, bool DEBUG)
    : m_ncounts(0),
      m_ntuplePointer(ptr),
      m_fileName(ConfigTool::substEnvironmentVariables((string)fileName)),
      m_nodeName("") {

    counter++;
    m_instanceCounter = counter;
    Book("", DEBUG);
}

// constructor with ntuple pointer and file name, type name; booking done

HistManager::HistManager(TTree* ptr, TString path, TString fileName,
                         TString type, string suffix, bool DEBUG)
    : m_ncounts(0),
      m_ntuplePointer(ptr),
      m_fileName(fileName),
      m_path(path),
      m_nodeName(type) {

    counter++;
    m_instanceCounter = counter;

    Book(suffix, DEBUG);
}

// destructor - nothing special

HistManager::~HistManager() {

    for (vector<TH1D*>::iterator it = m_histArray1D.begin();
         it != m_histArray1D.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_varArray1D.begin();
         it != m_varArray1D.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_cutArray1D.begin();
         it != m_cutArray1D.end(); it++)
        delete *it;

    for (vector<TProfile*>::iterator it = m_profArray.begin();
         it != m_profArray.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_varArrayProfX.begin();
         it != m_varArrayProfX.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_varArrayProfY.begin();
         it != m_varArrayProfY.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_cutArrayProf.begin();
         it != m_cutArrayProf.end(); it++)
        delete *it;

    for (vector<TH2D*>::iterator it = m_histArray2D.begin();
         it != m_histArray2D.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_varArray2DX.begin();
         it != m_varArray2DX.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_varArray2DY.begin();
         it != m_varArray2DY.end(); it++)
        delete *it;
    for (vector<TTreeFormula*>::iterator it = m_cutArray2D.begin();
         it != m_cutArray2D.end(); it++)
        delete *it;
}

// PROPERTIES
/////////////

// set ntuple pointer

void HistManager::setNtuplePointer(TTree* ptr) {
    m_ntuplePointer = ptr;
}

// set file name

void HistManager::setFileName(string name) {
    m_fileName = name;
}

// set file name

void HistManager::setNodeName(string name) {
    m_nodeName = name;
}

// print contents

void HistManager::print() {
    cout << endl << "Histograms read from " << m_fileName << endl;
    cout << "List for " << m_nodeName << ":" << endl;
    for (unsigned int i = 0; i < m_histArray1D.size(); i++) {
        if (i == 0)
            cout << "1D histograms: " << endl;
        cout << i << ") " << m_histArray1D[i]->GetName() << endl;
    }
    for (unsigned int i = 0; i < m_histArray2D.size(); i++) {
        if (i == 0)
            cout << "2D histograms: " << endl;
        cout << i << ") " << m_histArray2D[i]->GetName() << endl;
    }
    for (unsigned int i = 0; i < m_profArray.size(); i++) {
        if (i == 0)
            cout << "Profiles: " << endl;
        cout << i << ") " << m_profArray[i]->GetName() << endl;
    }
}

// TOOLS
//////////

// load histograms

bool HistManager::Book(string suffix, bool DEBUG) {

    if (m_fileName == "") {
        cout << "fileName not set" << endl;
        return false;
    }

    vector<string> Files;
    Files.clear();
    size_t cutAt = m_fileName.find_first_of(",");

    while (cutAt != m_fileName.npos) {
        if (cutAt > 0)
            Files.push_back(ConfigTool::substEnvironmentVariables(
                m_path + m_fileName.substr(0, cutAt)));
        m_fileName = m_fileName.substr(cutAt + 1);
        cutAt = m_fileName.find_first_of(",");
    }
    if (m_fileName.length() > 0)
        Files.push_back(
            ConfigTool::substEnvironmentVariables(m_path + m_fileName));

    if (!m_ntuplePointer) {
        cout << "ntuple pointer not set" << endl;
        return false;
    }

    bool addDir = TH1::AddDirectoryStatus();
    TH1::AddDirectory(kFALSE);
    bool defSw2 = TH1::GetDefaultSumw2();
    TH1::SetDefaultSumw2(kTRUE);

    for (vector<string>::iterator iFile = Files.begin(); iFile != Files.end();
         iFile++) {

        ConfigTool lp(*iFile);
        const YAML::Node& histos = lp.getNode(m_nodeName);

        try {

            for (unsigned int i = 0; i < histos.size(); i++) {

                string readTitle, readCut, readVariableX, readVariableY;
                int nBinsX, nBinsY;
                float xMin, xMax, yMin, yMax;
                vector<double> bins, bins2;
                bins.clear();
                bins2.clear();

                histos[i][0] >> readTitle;
                histos[i][1] >> readCut;
                histos[i][2] >> readVariableX;

                vector<double> checkbins;
                StringSplit(histos[i][3], ",", checkbins);

                if (histos[i].size() == (unsigned int)(4) ||
                    histos[i].size() == (unsigned int)(5) ||
                    histos[i].size() == (unsigned int)(8))
                    StringSplit(histos[i][3], ",", bins);
                else {
                    histos[i][3] >> nBinsX;
                    // if( nBinsX==0 && histos[i].size() == (unsigned int)(6) )
                    // {
                    if (checkbins.size() > 1 &&
                        histos[i].size() == (unsigned int)(6)) {

                        StringSplit(histos[i][3], ",", bins);
                        StringSplit(histos[i][5], ",", bins2);

                        //} else if( nBinsX==0 && histos[i].size() == (unsigned
                        // int)(7) )
                    } else if (checkbins.size() > 1 &&
                               histos[i].size() == (unsigned int)(7))
                        StringSplit(histos[i][3], ",", bins);
                    else {
                        histos[i][4] >> xMin;
                        histos[i][5] >> xMax;
                    }
                }

                // define and store histograms, observables, and cuts
                char hIndex[99];
                sprintf(hIndex, "h_%d_%d", m_instanceCounter, i);
                string readName = readTitle;
                size_t found = readName.find(';');
                if (found != string::npos)
                    readName = readTitle.substr(0, found);
                char varIdxX[99];
                char varIdxY[99];
                sprintf(varIdxX, "varx_%d", i);
                sprintf(varIdxY, "vary_%d", i);
                char cutIndex[99];
                sprintf(cutIndex, "cut%d", i);
                char theName[100];
                strcpy(theName, (readName + "_" + suffix).c_str());

                switch (histos[i].size()) {
                    case 4: {  // TH1D with defined binning
                        double* buf = &bins[0];
                        TH1D* hist = new TH1D(theName, readTitle.c_str(),
                                              bins.size() - 1, buf);
                        hist->SetDirectory(0);
                        hist->SetOption("HIST");
                        m_histArray1D.push_back(hist);

                        if (!readVariableX.compare("mult")) {
                            m_varArray1D.push_back(
                                new TTreeFormula("mult", "", m_ntuplePointer));
                            m_varArray1D[i]->SetName("mult");
                        } else
                            m_varArray1D.push_back(
                                new TTreeFormula(varIdxX, readVariableX.c_str(),
                                                 m_ntuplePointer));

                        m_cutArray1D.push_back(new TTreeFormula(
                            cutIndex, readCut.c_str(), m_ntuplePointer));
                        break;
                    }
                    case 5: {  // Profile : end parsing
                        histos[i][4] >> readVariableY;
                        double* buf = &bins[0];
                        TProfile* prof = new TProfile(
                            theName, readTitle.c_str(), bins.size() - 1, buf);
                        prof->SetDirectory(0);
                        m_profArray.push_back(prof);

                        m_varArrayProfX.push_back(new TTreeFormula(
                            varIdxX, readVariableX.c_str(), m_ntuplePointer));
                        m_varArrayProfY.push_back(new TTreeFormula(
                            varIdxY, readVariableY.c_str(), m_ntuplePointer));

                        m_cutArrayProf.push_back(new TTreeFormula(
                            cutIndex, readCut.c_str(), m_ntuplePointer));
                        break;
                    }
                    case 6: {  // 1D
                        if (bins.size() == 0 && bins2.size() == 0) {
                            TH1D* hist = new TH1D(theName, readTitle.c_str(),
                                                  nBinsX, xMin, xMax);
                            hist->SetDirectory(0);
                            hist->SetOption("HIST");
                            m_histArray1D.push_back(hist);

                            if (!readVariableX.compare("mult")) {
                                m_varArray1D.push_back(new TTreeFormula(
                                    "mult", "", m_ntuplePointer));
                                m_varArray1D[i]->SetName("mult");
                            } else
                                m_varArray1D.push_back(new TTreeFormula(
                                    varIdxX, readVariableX.c_str(),
                                    m_ntuplePointer));

                            m_cutArray1D.push_back(new TTreeFormula(
                                cutIndex, readCut.c_str(), m_ntuplePointer));
                        } else {
                            histos[i][4] >> readVariableY;
                            double* buf = &bins[0];
                            double* buf2 = &bins2[0];
                            TH2D* hist2 = new TH2D(theName, readTitle.c_str(),
                                                   bins.size() - 1, buf,
                                                   bins2.size() - 1, buf2);

                            hist2->SetDirectory(0);
                            hist2->SetOption("colZ");
                            m_histArray2D.push_back(hist2);

                            m_varArray2DX.push_back(
                                new TTreeFormula(varIdxX, readVariableX.c_str(),
                                                 m_ntuplePointer));
                            m_varArray2DY.push_back(
                                new TTreeFormula(varIdxY, readVariableY.c_str(),
                                                 m_ntuplePointer));

                            m_cutArray2D.push_back(new TTreeFormula(
                                cutIndex, readCut.c_str(), m_ntuplePointer));
                        }
                        break;
                    }
                    case 7: {  // Profile : end parsing
                        if (bins.size() == 0) {
                            histos[i][6] >> readVariableY;
                            TProfile* prof = new TProfile(
                                theName, readTitle.c_str(), nBinsX, xMin, xMax);
                            prof->SetDirectory(0);
                            m_profArray.push_back(prof);

                            m_varArrayProfX.push_back(
                                new TTreeFormula(varIdxX, readVariableX.c_str(),
                                                 m_ntuplePointer));
                            m_varArrayProfY.push_back(
                                new TTreeFormula(varIdxY, readVariableY.c_str(),
                                                 m_ntuplePointer));

                            m_cutArrayProf.push_back(new TTreeFormula(
                                cutIndex, readCut.c_str(), m_ntuplePointer));
                        } else {
                            double* buf = &bins[0];
                            histos[i][4] >> readVariableY;
                            histos[i][5] >> yMin;
                            histos[i][6] >> yMax;
                            TProfile* prof =
                                new TProfile(theName, readTitle.c_str(),
                                             bins.size() - 1, buf, yMin, yMax);
                            prof->SetDirectory(0);
                            m_profArray.push_back(prof);

                            m_varArrayProfX.push_back(
                                new TTreeFormula(varIdxX, readVariableX.c_str(),
                                                 m_ntuplePointer));
                            m_varArrayProfY.push_back(
                                new TTreeFormula(varIdxY, readVariableY.c_str(),
                                                 m_ntuplePointer));

                            m_cutArrayProf.push_back(new TTreeFormula(
                                cutIndex, readCut.c_str(), m_ntuplePointer));
                        }
                        break;
                    }
                    case 8: {  // 2D : end parsing
                        histos[i][4] >> readVariableY;
                        histos[i][5] >> nBinsY;
                        histos[i][6] >> yMin;
                        histos[i][7] >> yMax;
                        double* buf = &bins[0];
                        TH2D* hist2 =
                            new TH2D(theName, readTitle.c_str(),
                                     bins.size() - 1, buf, nBinsY, yMin, yMax);

                        hist2->SetDirectory(0);
                        hist2->SetOption("colZ");
                        m_histArray2D.push_back(hist2);

                        m_varArray2DX.push_back(new TTreeFormula(
                            varIdxX, readVariableX.c_str(), m_ntuplePointer));
                        m_varArray2DY.push_back(new TTreeFormula(
                            varIdxY, readVariableY.c_str(), m_ntuplePointer));

                        m_cutArray2D.push_back(new TTreeFormula(
                            cutIndex, readCut.c_str(), m_ntuplePointer));
                        break;
                    }
                    case 9: {  // Profile : end parsing
                        histos[i][6] >> readVariableY;
                        histos[i][7] >> yMin;
                        histos[i][8] >> yMax;
                        TProfile* prof =
                            new TProfile(theName, readTitle.c_str(), nBinsX,
                                         xMin, xMax, yMin, yMax);
                        prof->SetDirectory(0);
                        m_profArray.push_back(prof);

                        m_varArrayProfX.push_back(new TTreeFormula(
                            varIdxX, readVariableX.c_str(), m_ntuplePointer));
                        m_varArrayProfY.push_back(new TTreeFormula(
                            varIdxY, readVariableY.c_str(), m_ntuplePointer));

                        m_cutArrayProf.push_back(new TTreeFormula(
                            cutIndex, readCut.c_str(), m_ntuplePointer));
                        break;
                    }
                    case 10: {  // 2D : end parsing
                        histos[i][6] >> readVariableY;
                        histos[i][7] >> nBinsY;
                        histos[i][8] >> yMin;
                        histos[i][9] >> yMax;
                        TH2D* hist2 =
                            new TH2D(theName, readTitle.c_str(), nBinsX, xMin,
                                     xMax, nBinsY, yMin, yMax);
                        hist2->SetDirectory(0);
                        hist2->SetOption("colZ");
                        m_histArray2D.push_back(hist2);

                        m_varArray2DX.push_back(new TTreeFormula(
                            varIdxX, readVariableX.c_str(), m_ntuplePointer));
                        m_varArray2DY.push_back(new TTreeFormula(
                            varIdxY, readVariableY.c_str(), m_ntuplePointer));

                        m_cutArray2D.push_back(new TTreeFormula(
                            cutIndex, readCut.c_str(), m_ntuplePointer));
                        break;
                    }
                    default:
                        cout << "HistManager: wrong number of arguments for "
                                "histogram "
                             << i << endl;
                }
            }

        } catch (YAML::ParserException& e) {
            std::cout << e.what() << endl;
        }
    }

    TH1::AddDirectory(addDir);
    TH1::SetDefaultSumw2(defSw2);

    // counters

    m_nTH1 = m_histArray1D.size();
    m_nTH2 = m_histArray2D.size();
    m_nProf = m_profArray.size();

    // reweighting applies to all histograms by default

    m_nReweight1D = m_nTH1;
    m_nReweight2D = m_nTH2;
    m_nReweightProf = m_nProf;
    for (unsigned int i = 0; i < m_nTH1; i++)
        m_reweightFlag1D.push_back(true);
    for (unsigned int i = 0; i < m_nTH2; i++)
        m_reweightFlag2D.push_back(true);
    for (unsigned int i = 0; i < m_nProf; i++)
        m_reweightFlagProf.push_back(true);

    // spam

    if (DEBUG)
        print();

    return true;
}

// reset reweighting flags if requested

void HistManager::setReweightFlags(vector<string> wildcards,
                                   vector<string> veto) {

    if (wildcards.size() == 0 && veto.size() == 0)
        return;

    for (unsigned int i = 0; i < m_nTH1; i++) {
        if (wildcards.size() > 0) {
            m_reweightFlag1D[i] = false;
            for (unsigned int j = 0; j < wildcards.size(); j++)
                if (((string)m_histArray1D[i]->GetName()).find(wildcards[j]) !=
                    std::string::npos)
                    m_reweightFlag1D[i] = true;
        }
        for (unsigned int j = 0; j < veto.size(); j++)
            if (((string)m_histArray1D[i]->GetName()).find(veto[j]) !=
                std::string::npos)
                m_reweightFlag1D[i] = false;
    }
    m_nReweight1D =
        count(m_reweightFlag1D.begin(), m_reweightFlag1D.end(), true);

    for (unsigned int i = 0; i < m_nTH2; i++) {
        if (wildcards.size() > 0) {
            m_reweightFlag2D[i] = false;
            for (unsigned int j = 0; j < wildcards.size(); j++)
                if (((string)m_histArray2D[i]->GetName()).find(wildcards[j]) !=
                    std::string::npos)
                    m_reweightFlag2D[i] = true;
        }
        for (unsigned int j = 0; j < veto.size(); j++)
            if (((string)m_histArray2D[i]->GetName()).find(veto[j]) !=
                std::string::npos)
                m_reweightFlag2D[i] = false;
    }
    m_nReweight2D =
        count(m_reweightFlag2D.begin(), m_reweightFlag2D.end(), true);

    for (unsigned int i = 0; i < m_nProf; i++) {
        if (wildcards.size() > 0) {
            m_reweightFlagProf[i] = false;
            for (unsigned int j = 0; j < wildcards.size(); j++)
                if (((string)m_profArray[i]->GetName()).find(wildcards[j]) !=
                    std::string::npos)
                    m_reweightFlagProf[i] = true;
        }
        for (unsigned int j = 0; j < veto.size(); j++)
            if (((string)m_profArray[i]->GetName()).find(veto[j]) !=
                std::string::npos)
                m_reweightFlagProf[i] = false;
    }
    m_nReweightProf =
        count(m_reweightFlagProf.begin(), m_reweightFlagProf.end(), true);
}

// Replicate histograms (for variations)

bool HistManager::BookReplicas(vector<string> suffixes, bool DEBUG) {

    for (unsigned int j = 0; j < suffixes.size(); j++) {

        for (unsigned int i = 0; i < m_nTH1; i++)
            if (m_reweightFlag1D[i]) {
                string name =
                    (string)m_histArray1D[i]->GetName() + "_" + suffixes[j];
                m_histArray1D.push_back(
                    (TH1D*)m_histArray1D[i]->Clone(name.c_str()));
            }

        for (unsigned int i = 0; i < m_nTH2; i++)
            if (m_reweightFlag2D[i]) {
                string name =
                    (string)m_histArray2D[i]->GetName() + "_" + suffixes[j];
                m_histArray2D.push_back(
                    (TH2D*)m_histArray2D[i]->Clone(name.c_str()));
            }

        for (unsigned int i = 0; i < m_nProf; i++)
            if (m_reweightFlagProf[i]) {
                string name =
                    (string)m_profArray[i]->GetName() + "_" + suffixes[j];
                m_profArray.push_back(
                    (TProfile*)m_profArray[i]->Clone(name.c_str()));
            }
    }

    if (DEBUG)
        print();

    return true;
}

// Replicate histograms (to draw the weights)

bool HistManager::BookWeightHists(vector<string> suffixes, bool DEBUG) {

    for (unsigned int j = 0; j < suffixes.size(); j++) {
        string name = "Weight_" + suffixes[j];
        m_histWeightArray1D.push_back(new TH1D(
            name.c_str(), (";" + suffixes[j]).c_str(), 20000, -100, 100));
    }

    if (DEBUG)
        print();

    return true;
}

// Fill histograms, looping over array variables

void HistManager::Fill(double weight, bool DEBUG) {

    m_ncounts++;

    // 1D histograms
    for (unsigned int i = 0; i < m_nTH1; i++) {

        if ((TString)m_varArray1D[i]->GetName() == "mult") {

            int npass = 0;
            int cutVarDim = m_cutArray1D[i]->GetNdata();

            for (int j = 0; j < cutVarDim; j++)
                if (m_cutArray1D[i]->EvalInstance(j))
                    npass++;
            m_histArray1D[i]->Fill(npass, weight);

        } else {

            int plotVarDim = m_varArray1D[i]->GetNdata();
            if (DEBUG)
                cout << "Histo::plotVarDim  " << plotVarDim << "  "
                     << m_cutArray1D[i]->GetNdata() << endl;
            m_cutArray1D[i]->GetNdata();

            for (int j = 0; j < plotVarDim; j++) {
                if (m_cutArray1D[i]->EvalInstance(j)) {
                    m_histArray1D[i]->Fill(m_varArray1D[i]->EvalInstance(j),
                                           weight);
                    if (DEBUG)
                        cout << "Histo::tobefilled  "
                             << m_histArray1D[i]->GetName() << " "
                             << m_varArray1D[i]->EvalInstance(j) << "  "
                             << weight << endl;
                }
            }
        }
    }

    // 2D histograms
    for (unsigned int i = 0; i < m_nTH2; i++) {

        int plotVarDimX = m_varArray2DX[i]->GetNdata();
        int plotVarDimY = m_varArray2DY[i]->GetNdata();
        m_cutArray2D[i]->GetNdata();

        int minDim = min(plotVarDimX, plotVarDimY);
        for (int j = 0; j < minDim; j++) {
            if (m_cutArray2D[i]->EvalInstance(j))
                m_histArray2D[i]->Fill(m_varArray2DX[i]->EvalInstance(j),
                                       m_varArray2DY[i]->EvalInstance(j),
                                       weight);
        }
    }

    // Profiles
    for (unsigned int i = 0; i < m_nProf; i++) {

        int plotVarDimX = m_varArrayProfX[i]->GetNdata();
        int plotVarDimY = m_varArrayProfY[i]->GetNdata();
        m_cutArrayProf[i]->GetNdata();

        int minDim = min(plotVarDimX, plotVarDimY);
        for (int j = 0; j < minDim; j++) {
            if (m_cutArrayProf[i]->EvalInstance(j))
                m_profArray[i]->Fill(m_varArrayProfX[i]->EvalInstance(j),
                                     m_varArrayProfY[i]->EvalInstance(j),
                                     weight);
        }
    }
}

// Fill replicas, looping over array variables

void HistManager::FillReplicas(double weight, vector<double> reweights,
                               float wCut, bool DEBUG) {

    for (unsigned int iwt = 0; iwt < reweights.size(); iwt++) {

        // just skip instead of filling with 0
        if (reweights[iwt] == 0)
            continue;

        // cut large weights
        if (fabs(reweights[iwt]) > wCut)
            continue;

        // 1D histograms
        int iweight = -1;
        for (unsigned int i = 0; i < m_nTH1; i++) {

            if (!m_reweightFlag1D[i])
                continue;

            iweight++;
            unsigned int hidx = m_nTH1 + m_nReweight1D * iwt + iweight;

            if (hidx >= m_histArray1D.size()) {
                WHEREAMI();
                cout << "  1D histograms : hidx out of range" << endl;
                cout << "     hidx = " << hidx << " ; nTH1  = " << m_nTH1
                     << " iwt / reweights.size() = " << iwt << " / "
                     << reweights.size() << endl;
            }

            if ((TString)m_varArray1D[i]->GetName() == "mult") {

                int npass = 0;
                int cutVarDim = m_cutArray1D[i]->GetNdata();

                for (int j = 0; j < cutVarDim; j++)
                    if (m_cutArray1D[i]->EvalInstance(j))
                        npass++;
                m_histArray1D[hidx]->Fill(npass, weight * reweights[iwt]);

            } else {

                int plotVarDim = m_varArray1D[i]->GetNdata();
                if (DEBUG)
                    cout << "Histo::plotVarDim  " << plotVarDim << "  "
                         << m_cutArray1D[i]->GetNdata() << endl;
                m_cutArray1D[i]->GetNdata();

                for (int j = 0; j < plotVarDim; j++) {
                    if (m_cutArray1D[i]->EvalInstance(j)) {
                        m_histArray1D[hidx]->Fill(
                            m_varArray1D[i]->EvalInstance(j),
                            weight * reweights[iwt]);
                        if (DEBUG)
                            cout << "Histo::tobefilled  "
                                 << m_histArray1D[hidx]->GetName() << " "
                                 << m_varArray1D[i]->EvalInstance(j) << "  "
                                 << reweights[iwt] << endl;
                    }
                }
            }
        }

        // 2D histograms
        iweight = -1;
        for (unsigned int i = 0; i < m_nTH2; i++) {

            if (!m_reweightFlag2D[i])
                continue;

            iweight++;
            unsigned int hidx = m_nTH2 + m_nReweight2D * iwt + iweight;

            if (hidx >= m_histArray2D.size()) {
                WHEREAMI();
                cout << "  2D histograms : hidx out of range" << endl;
                cout << "     hidx = " << hidx << "  nTH2  = " << m_nTH2
                     << " iwt / reweights.size() = " << iwt << " / "
                     << reweights.size() << endl;
            }

            int plotVarDimX = m_varArray2DX[i]->GetNdata();
            int plotVarDimY = m_varArray2DY[i]->GetNdata();
            m_cutArray2D[i]->GetNdata();

            int minDim = min(plotVarDimX, plotVarDimY);
            for (int j = 0; j < minDim; j++) {
                if (m_cutArray2D[i]->EvalInstance(j))
                    m_histArray2D[hidx]->Fill(m_varArray2DX[i]->EvalInstance(j),
                                              m_varArray2DY[i]->EvalInstance(j),
                                              weight * reweights[iwt]);
            }
        }

        // Profiles
        iweight = -1;
        for (unsigned int i = 0; i < m_nProf; i++) {

            if (!m_reweightFlag2D[i])
                continue;

            iweight++;
            unsigned int hidx = m_nProf + m_nReweightProf * iwt + iweight;

            if (hidx >= m_profArray.size()) {
                WHEREAMI();
                cout << "  TProfiles : hidx out of range" << endl;
                cout << "     hidx = " << hidx << "  nProf  = " << m_nProf
                     << " iwt / reweights.size() = " << iwt << " / "
                     << reweights.size() << endl;
            }

            int plotVarDimX = m_varArrayProfX[i]->GetNdata();
            int plotVarDimY = m_varArrayProfY[i]->GetNdata();
            m_cutArrayProf[i]->GetNdata();

            int minDim = min(plotVarDimX, plotVarDimY);
            for (int j = 0; j < minDim; j++) {
                if (m_cutArrayProf[i]->EvalInstance(j))
                    m_profArray[hidx]->Fill(m_varArrayProfX[i]->EvalInstance(j),
                                            m_varArrayProfY[i]->EvalInstance(j),
                                            weight * reweights[iwt]);
            }
        }
    }
}

void HistManager::FillWeightHists(vector<double> reweights) {

    for (unsigned int iwt = 0; iwt < reweights.size(); iwt++)
        m_histWeightArray1D[iwt]->Fill(reweights[iwt]);
    return;
}

// Fill histograms, for given array entry

void HistManager::Fill(int ivar, double weight, bool DEBUG) {

    m_ncounts++;

    // 1D histograms
    for (unsigned int i = 0; i < m_nTH1; i++) {

        // ... this also fills the formulas... now called for each array entry:
        // not optimal
        int plotVarDim =
            m_varArray1D[i]->GetNdata();  // TODO - factorize this out?
        if (DEBUG)
            cout << "Histo::" << ivar << "::plotVarDim  " << plotVarDim << "  "
                 << m_cutArray1D[i]->GetNdata() << endl;
        m_cutArray1D[i]->GetNdata();

        // check we are within range
        if (ivar >= plotVarDim)
            continue;

        // fill
        if (m_cutArray1D[i]->EvalInstance(ivar)) {
            m_histArray1D[i]->Fill(m_varArray1D[i]->EvalInstance(ivar), weight);
            if (DEBUG)
                cout << "Histo::" << ivar << "::tobefilled  "
                     << m_varArray1D[i]->EvalInstance(ivar) << endl;
        }
    }

    // 2D histograms
    for (unsigned int i = 0; i < m_nTH2; i++) {

        // ... this also fills the formulas... now called for each array entry:
        // not optimal
        int plotVarDimX = m_varArray2DX[i]->GetNdata();
        int plotVarDimY = m_varArray2DY[i]->GetNdata();
        m_cutArray2D[i]->GetNdata();

        // check we are within range
        if (ivar >= plotVarDimX || ivar >= plotVarDimY)
            continue;

        // fill
        if (m_cutArray2D[i]->EvalInstance(ivar))
            m_histArray2D[i]->Fill(m_varArray2DX[i]->EvalInstance(ivar),
                                   m_varArray2DY[i]->EvalInstance(ivar),
                                   weight);
    }

    // Profiles
    for (unsigned int i = 0; i < m_nProf; i++) {

        // ... this also fills the formulas... now called for each array entry:
        // not optimal
        int plotVarDimX = m_varArrayProfX[i]->GetNdata();
        int plotVarDimY = m_varArrayProfY[i]->GetNdata();
        m_cutArrayProf[i]->GetNdata();

        // check we are within range
        if (ivar >= plotVarDimX || ivar >= plotVarDimY)
            continue;

        // fill
        if (m_cutArrayProf[i]->EvalInstance(ivar))
            m_profArray[i]->Fill(m_varArrayProfX[i]->EvalInstance(ivar),
                                 m_varArrayProfY[i]->EvalInstance(ivar),
                                 weight);
    }
}

// Fill replicas, for given array entry

void HistManager::FillReplicas(int ivar, double weight,
                               vector<double> reweights, bool DEBUG) {

    for (unsigned int iwt = 0; iwt < reweights.size(); iwt++) {

        // 1D histograms
        for (unsigned int i = 0; i < m_nTH1; i++) {

            unsigned int hidx = m_nTH1 * (1 + iwt) + i;
            if (hidx >= m_histArray1D.size()) {
                WHEREAMI();
                cout << "  1D histograms : hidx out of range" << endl;
                cout << "     hidx = " << hidx << "  nTH1  = " << m_nTH1
                     << " iwt / reweights.size() = " << iwt << " / "
                     << reweights.size() << endl;
            }

            // ... this also fills the formulas... now called for each array
            // entry: not optimal
            int plotVarDim =
                m_varArray1D[i]->GetNdata();  // TODO - factorize this out?
            if (DEBUG)
                cout << "Histo::" << ivar << "::plotVarDim  " << plotVarDim
                     << "  " << m_cutArray1D[i]->GetNdata() << endl;
            m_cutArray1D[i]->GetNdata();

            // check we are within range
            if (ivar >= plotVarDim)
                continue;

            // fill
            if (m_cutArray1D[i]->EvalInstance(ivar)) {
                m_histArray1D[hidx]->Fill(m_varArray1D[i]->EvalInstance(ivar),
                                          weight * reweights[iwt]);
                if (DEBUG)
                    cout << "Histo::" << ivar << "::tobefilled  "
                         << m_varArray1D[i]->EvalInstance(ivar) << endl;
            }
        }

        // 2D histograms
        for (unsigned int i = 0; i < m_nTH2; i++) {

            unsigned int hidx = m_nTH2 * (1 + iwt) + i;
            if (hidx >= m_histArray2D.size()) {
                WHEREAMI();
                cout << "  2D histograms : hidx out of range" << endl;
                cout << "     hidx = " << hidx << "  nTH2  = " << m_nTH2
                     << " iwt / reweights.size() = " << iwt << " / "
                     << reweights.size() << endl;
            }

            // ... this also fills the formulas... now called for each array
            // entry: not optimal
            int plotVarDimX = m_varArray2DX[i]->GetNdata();
            int plotVarDimY = m_varArray2DY[i]->GetNdata();
            m_cutArray2D[i]->GetNdata();

            // check we are within range
            if (ivar >= plotVarDimX || ivar >= plotVarDimY)
                continue;

            // fill
            if (m_cutArray2D[i]->EvalInstance(ivar))
                m_histArray2D[hidx]->Fill(m_varArray2DX[i]->EvalInstance(ivar),
                                          m_varArray2DY[i]->EvalInstance(ivar),
                                          weight * reweights[iwt]);
        }

        // Profiles
        for (unsigned int i = 0; i < m_nProf; i++) {

            unsigned int hidx = m_nProf * (1 + iwt) + i;
            if (hidx >= m_profArray.size()) {
                WHEREAMI();
                cout << "  TProfiles : hidx out of range" << endl;
                cout << "     hidx = " << hidx << "  nProf  = " << m_nProf
                     << " iwt / reweights.size() = " << iwt << " / "
                     << reweights.size() << endl;
            }

            // ... this also fills the formulas... now called for each array
            // entry: not optimal
            int plotVarDimX = m_varArrayProfX[i]->GetNdata();
            int plotVarDimY = m_varArrayProfY[i]->GetNdata();
            m_cutArrayProf[i]->GetNdata();

            // check we are within range
            if (ivar >= plotVarDimX || ivar >= plotVarDimY)
                continue;

            // fill
            if (m_cutArrayProf[i]->EvalInstance(ivar))
                m_profArray[hidx]->Fill(m_varArrayProfX[i]->EvalInstance(ivar),
                                        m_varArrayProfY[i]->EvalInstance(ivar),
                                        weight * reweights[iwt]);
        }
    }
}

// Write histograms

void HistManager::Write(string dirname, string substr, float scale,
                        string suffix) {

    if (dirname != "" && !gFile->GetDirectory(dirname.c_str())) {
        gFile->mkdir(dirname.c_str());
        gFile->cd(dirname.c_str());
        gDirectory->pwd();
    } else
        gFile->cd(dirname.c_str());

    for (unsigned int i = 0; i < m_nTH1; i++)
        if (((TString)(m_histArray1D[i]->GetName())).Contains(substr)) {
            m_histArray1D[i]->Scale(scale);
            if (suffix == "")
                m_histArray1D[i]->Write();
            else {
                string newname = m_histArray1D[i]->GetName();
                newname += suffix;
                m_histArray1D[i]->Write(newname.c_str());
            }
            m_histArray1D[i]->Scale(1. / scale);
        }

    for (unsigned int i = 0; i < m_nTH2; i++)
        if (((TString)(m_histArray2D[i]->GetName())).Contains(substr)) {
            m_histArray2D[i]->Scale(scale);
            if (suffix == "")
                m_histArray2D[i]->Write();
            else {
                string newname = m_histArray2D[i]->GetName();
                newname += suffix;
                m_histArray2D[i]->Write(newname.c_str());
            }
            m_histArray2D[i]->Scale(1. / scale);
        }

    for (unsigned int i = 0; i < m_nProf; i++)
        if (((TString)(m_profArray[i]->GetName())).Contains(substr))
            m_profArray[i]->Write();
}

void HistManager::WriteReplicas(string dirname, string substr, float scale) {

    if (dirname != "" && !gFile->GetDirectory(dirname.c_str())) {
        gFile->mkdir(dirname.c_str());
        gFile->cd(dirname.c_str());
        gDirectory->pwd();
    } else
        gFile->cd(dirname.c_str());

    for (unsigned int i = m_nTH1; i < m_histArray1D.size(); i++)
        if (((TString)(m_histArray1D[i]->GetName())).Contains(substr)) {
            m_histArray1D[i]->Scale(scale);
            m_histArray1D[i]->Write();
            m_histArray1D[i]->Scale(1. / scale);
        }

    for (unsigned int i = m_nTH2; i < m_histArray2D.size(); i++)
        if (((TString)(m_histArray2D[i]->GetName())).Contains(substr)) {
            m_histArray2D[i]->Scale(scale);
            m_histArray2D[i]->Write();
            m_histArray2D[i]->Scale(1. / scale);
        }

    for (unsigned int i = m_nProf; i < m_profArray.size(); i++)
        if (((TString)(m_profArray[i]->GetName())).Contains(substr))
            m_profArray[i]->Write();
}

void HistManager::WriteWeightHists(string dirname, string substr, float scale) {

    if (dirname != "" && !gFile->GetDirectory(dirname.c_str())) {
        gFile->mkdir(dirname.c_str());
        gFile->cd(dirname.c_str());
        gDirectory->pwd();
    } else
        gFile->cd(dirname.c_str());

    for (unsigned int i = 0; i < m_histWeightArray1D.size(); i++)
        if (((TString)(m_histWeightArray1D[i]->GetName())).Contains(substr)) {
            m_histWeightArray1D[i]->Scale(scale);
            m_histWeightArray1D[i]->Write();
            m_histWeightArray1D[i]->Scale(1. / scale);
        }

    return;
}

// Write histograms, except those containing "substr"

void HistManager::WriteVeto(string dirname, string substr, float scale) {

    if (dirname != "" && !gFile->GetDirectory(dirname.c_str())) {
        gFile->mkdir(dirname.c_str());
        gDirectory->pwd();
    }
    gFile->cd(dirname.c_str());

    for (unsigned int i = 0; i < m_nTH1; i++)
        if (!((TString)(m_histArray1D[i]->GetName())).Contains(substr)) {
            m_histArray1D[i]->Scale(scale);
            m_histArray1D[i]->Write();
            m_histArray1D[i]->Scale(1. / scale);
        }

    for (unsigned int i = 0; i < m_nTH2; i++)
        if (!((TString)(m_histArray2D[i]->GetName())).Contains(substr)) {
            m_histArray2D[i]->Scale(scale);
            m_histArray2D[i]->Write();
            m_histArray2D[i]->Scale(1. / scale);
        }

    for (unsigned int i = 0; i < m_nProf; i++)
        if (!((TString)(m_profArray[i]->GetName())).Contains(substr))
            m_profArray[i]->Write();
}

void HistManager::WriteReplicasVeto(string dirname, string substr,
                                    float scale) {

    if (dirname != "" && !gFile->GetDirectory(dirname.c_str())) {
        gFile->mkdir(dirname.c_str());
        gDirectory->pwd();
    }
    gFile->cd(dirname.c_str());

    for (unsigned int i = m_nTH1; i < m_histArray1D.size(); i++)
        if (!((TString)(m_histArray1D[i]->GetName())).Contains(substr)) {
            m_histArray1D[i]->Scale(scale);
            m_histArray1D[i]->Write();
            m_histArray1D[i]->Scale(1. / scale);
        }

    for (unsigned int i = m_nTH2; i < m_histArray2D.size(); i++)
        if (!((TString)(m_histArray2D[i]->GetName())).Contains(substr)) {
            m_histArray2D[i]->Scale(scale);
            m_histArray2D[i]->Write();
            m_histArray2D[i]->Scale(1. / scale);
        }

    for (unsigned int i = m_nProf; i < m_profArray.size(); i++)
        if (!((TString)(m_profArray[i]->GetName())).Contains(substr))
            m_profArray[i]->Write();
}

// update formulas
void HistManager::UpdateFormulaLeaves() {

    for (unsigned int i = 0; i < m_varArray1D.size(); i++) {
        if (strcmp(m_varArray1D[i]->GetName(), "mult") != 0)
            m_varArray1D[i]->UpdateFormulaLeaves();
        m_cutArray1D[i]->UpdateFormulaLeaves();
    }

    for (unsigned int i = 0; i < m_varArray2DX.size(); i++) {
        m_varArray2DX[i]->UpdateFormulaLeaves();
        m_varArray2DY[i]->UpdateFormulaLeaves();
        m_cutArray2D[i]->UpdateFormulaLeaves();
    }

    for (unsigned int i = 0; i < m_varArrayProfX.size(); i++) {
        m_varArrayProfX[i]->UpdateFormulaLeaves();
        m_varArrayProfY[i]->UpdateFormulaLeaves();
        m_cutArrayProf[i]->UpdateFormulaLeaves();
    }
}

void HistManager::StringSplit(string str, string delim, vector<double>& res) {

    int cutAt;
    while ((cutAt = str.find_first_of(delim)) != (int)str.npos) {
        if (cutAt > 0)
            res.push_back(atof(str.substr(0, cutAt).c_str()));
        str = str.substr(cutAt + 1);
    }

    if (str.length() > 0)
        res.push_back(atof(str.c_str()));
}
