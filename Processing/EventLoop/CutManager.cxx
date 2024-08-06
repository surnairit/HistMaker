#include "CutManager.h"

#include "ConfigTool.h"
#include "Yaml/yaml.h"

// constructors and destructors

CutManager::CutManager() {}

CutManager::CutManager(TString cutname, TString filename, string type) {

    TCut tcut = "1>0";
    if (type == "Electron")
        tcut = "el_pt>0";
    if (type == "Muon")
        tcut = "mu_pt>0";
    if (type == "Jet")
        tcut = "jet_pt>0";
    m_cutList.push_back(tcut);
    m_cutDescription.push_back("No cut");
    m_isActive.push_back(true);
    m_cutSequence.push_back(tcut);

    if (cutname == "" || filename == "") {

        m_cutName = "default cut";
        m_fileName = "default cut";
        m_cutListForIdx.resize(m_cutList.size());
        m_cutSequenceForIdx.resize(m_cutSequence.size());

    } else {

        m_cutName = cutname;
        m_fileName = filename;
        string s(filename);
        string cname(cutname);
        ConfigTool lp(ConfigTool::substEnvironmentVariables(s));

        bool NodeFound = true;
        const YAML::Node &node = lp.getNode(cname, &NodeFound);

        // getNode makes enough tests, so we are quite sure to have what we
        // ordered
        if (NodeFound) {
            for (unsigned int i = 0; i < node.size(); i++) {
                if (!(node[i].GetType() == YAML::CT_SEQUENCE))
                    cout << "Bad formatting of cut entry ! Don't know what "
                            "will happen next..."
                         << endl;
                string name, descr;
                node[i][0] >> name;
                node[i][1] >> descr;
                m_cutDescription.push_back(descr);
                TString readExpr = name;

                TCut othercut = readExpr.Data();
                m_cutList.push_back(othercut);
                m_isActive.push_back(true);
                TCut cutsum = m_cutSequence[i] && othercut;
                m_cutSequence.push_back(cutsum);
            }
        }
        m_cutListForIdx.resize(m_cutList.size());
        m_cutSequenceForIdx.resize(m_cutSequence.size());
    }
}

CutManager::~CutManager() {}

// properties

void CutManager::setCutName(TString name) {
    m_cutName = name;
}

void CutManager::setFileName(TString name) {
    m_fileName = name;
}

void CutManager::switchOn(int /* icut */) {}

void CutManager::switchOff(int /* icut */) {}

void CutManager::Print() {
    cout << "CutManager " << m_cutName << " read from " << m_fileName << endl;

    cout << "List of cuts: " << endl;
    for (unsigned int i = 0; i < m_cutList.size(); i++)
        cout << i << ") " << m_cutList[i].GetTitle() << " "
             << m_cutDescription[i] << endl;

    cout << "Cut sequence:" << endl;
    for (unsigned int i = 0; i < m_cutSequence.size(); i++)
        m_cutSequence[i].Print();
}

vector<TCut> CutManager::cutList(int idx) {
    if (idx == -1)
        return m_cutList;
    else {
        for (unsigned int i = 0; i < m_cutList.size(); i++) {
            TCut tcut = m_cutList[i];
            TString scut(tcut);
            TString orig = "[]";
            TString repl = "[";
            repl += idx;
            repl += "]";
            scut.ReplaceAll(orig, repl);
            tcut.SetTitle(scut);
            m_cutListForIdx[i] = tcut;
        }
        return m_cutListForIdx;
    }
}

vector<TCut> CutManager::cutSequence(int idx) {
    if (idx == -1)
        return m_cutSequence;
    else {
        for (unsigned int i = 0; i < m_cutSequence.size(); i++) {
            TCut tcut = m_cutSequence[i];
            TString scut(tcut);
            TString orig = "[]";
            TString repl = "[";
            repl += idx;
            repl += "]";
            scut.ReplaceAll(orig, repl);
            tcut.SetTitle(scut);
            m_cutSequenceForIdx[i] = tcut;
        }
        return m_cutSequenceForIdx;
    }
}

TCut CutManager::cut(unsigned int icut, int idx) {
    if (icut > m_cutSequence.size() - 1)
        return 0;
    else if (idx == -1)
        return m_cutSequence[icut];
    else {
        TCut tcut = m_cutSequence[icut];
        TString scut(tcut);
        TString orig = "[]";
        TString repl = "[";
        repl += idx;
        repl += "]";
        scut.ReplaceAll(orig, repl);
        tcut.SetTitle(scut);
        m_cutSequenceForIdx[icut] = tcut;
        return m_cutSequenceForIdx[icut];
    }
}

TCut CutManager::getSingleCut(unsigned int icut) {
    if (icut > m_cutList.size() - 1)
        return 0;
    else
        return m_cutList[icut];
}

TCut CutManager::finalCut(int idx) {
    int ilast = m_cutSequence.size() - 1;
    return cut(ilast, idx);
}

TString CutManager::getDescription(int icut) {
    return m_cutDescription[icut];
}

TString CutManager::getTLatexDescription(int icut) {
    TString cutlatex = m_cutDescription[icut];
    cutlatex.ReplaceAll("$", "");
    string diese;
    diese = 0x23;
    string backslash;
    backslash = 0x5C;
    cutlatex.ReplaceAll(backslash.c_str(), diese.c_str());
    return cutlatex;
}
