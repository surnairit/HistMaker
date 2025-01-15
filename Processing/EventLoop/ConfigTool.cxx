#ifndef CONFIGTOOL_CXX
#define CONFIGTOOL_CXX

#include "ConfigTool.h"

#include <cstdlib>

#include "TString.h"
#include "TSystem.h"
#include "TTree.h"

bool ConfigTool::m_optinclude = false;

ConfigTool::ConfigTool(string inputFile, string inputModifier, string path,
                       bool debug)
    : m_name(inputFile), m_debug(debug) {

    cout << inputFile << " " << inputModifier << " " << path << endl;

    includeYamlFile(inputFile, path);

    if (m_debug) {
        cout << endl << endl;
        cout << "ConfigTool : full configuration - BEGIN 1" << endl;
        cout << endl;
        cout << m_stream.str() << endl;
        cout << endl;
        cout << "ConfigTool : full configuration - END 1" << endl;
        cout << endl << endl;
    }

    if (inputModifier != "none") {

        int _rand = rand();
        string tcfg = Form("mod.config_%d", _rand);
        string tcfg2 = Form("tmp.config_%d", _rand);
        ofstream ofs(tcfg.c_str());
        ofs << m_stream.str();
        ofs.close();

        stringstream sss(inputModifier);
        string token;
        while (getline(sss, token, ';')) {
            string key = token.substr(0, token.find(":"));
            string cmd;
            cmd = "grep -v " + key + " " + tcfg + " > " + tcfg2 + " ; echo " +
                  token + " >> " + tcfg2 + "; mv " + tcfg2 + " " + tcfg;
            gSystem->Exec(cmd.c_str());
        }

        m_stream.str(std::string());
        m_stream.clear();
        std::ifstream ifs(tcfg.c_str());
        m_stream << ifs.rdbuf();
        ifs.close();
    }

    // if(inputModifier!="none") {

    //   ofstream ofs("mod.config");
    //   ofs << m_stream.str();
    //   ofs.close();

    //   stringstream sss(inputModifier);
    //   string token;
    //   while(getline(sss, token, ';')) {
    //     string key = token.substr(0, token.find(":"));
    //     string cmd; cmd = "grep -v " + key + " mod.config > tmp.config; echo
    //     " + token + " >> tmp.config; mv tmp.config mod.config";
    //     gSystem->Exec(cmd.c_str());
    //   }

    //   m_stream.str(std::string());
    //   m_stream.clear();
    //   std::ifstream ifs("mod.config");
    //   m_stream << ifs.rdbuf();
    //   ifs.close();

    // }

    if (m_debug) {
        cout << endl << endl;
        cout << "ConfigTool : full configuration - BEGIN 2" << endl;
        cout << endl;
        cout << m_stream.str() << endl;
        cout << endl;
        cout << "ConfigTool : full configuration - END 2" << endl;
        cout << endl << endl;
    }

    try {
        YAML::Parser parser(m_stream);
        parser.GetNextDocument(m_doc);
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
}

void ConfigTool::includeYamlFile(const string& filename, string path,
                                 int skiplines) {

    if (path == "")
        path = getenv("CONFPATH");

    cout << filename << " path : " << path << endl;

    ifstream file(filename);
    if (!file.good()) {
        cout << "Opening parameter file " << filename << " failed - exit."
             << endl;
        exit(10);
    }

    string line;
    while (getline(file, line)) {

        skiplines--;
        if (skiplines >= 0)
            continue;

        if (line.compare(0, 8, "include:") == 0 ||
            line.compare(0, 12, "include_opt:") == 0) {

            if (line.compare(0, 12, "include_opt:") == 0 && !m_optinclude)
                continue;

            istringstream iss(line);
            string include;
            iss >> include >> include;

            int skip = 0;
            iss >> skip;

            // add path of parent file so includes are relative to parent
            //      include.insert(0, filename.substr(0,
            //      filename.find_last_of("/\\")+1));
            include = path + include;

            if (skip > 0) {
                cout << "Including file '" << include << "' skipping first "
                     << skip << " lines of file." << endl;
            } else {
                cout << "Including file '" << include << "'." << endl;
            }
            includeYamlFile(include, path, skip);
            continue;
        }
        m_stream << line << endl;
    }
}

ConfigTool::ConfigTool(string name, const YAML::Node& node, bool debug)
    : m_stream(""), m_name(name), m_debug(debug) {

    try {
        // first write a new document
        // whether the key does not exist yet
        YAML::Emitter emitter;
        emitter << YAML::BeginMap;
        for (YAML::Iterator it = node.begin(); it != node.end(); ++it) {
            emitter << YAML::Key << it.first();
            emitter << YAML::Value << it.second();
        }
        emitter << YAML::EndMap;
        // then replace m_doc with the new document
        stringstream stream(emitter.c_str());
        YAML::Parser parser(stream);
        parser.GetNextDocument(m_doc);
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
}

ConfigTool::~ConfigTool() {}

string ConfigTool::getName() const {
    return m_name;
}

string ConfigTool::substEnvironmentVariables(const string val) {
    TString s(val.c_str());
    TRegexp r1("\\${.+}");
    TRegexp r2("\\$[^{}/]+");
    int len = 0;

    while (s.Contains(r1)) {
        int pos = r1.Index(s, &len);
        TString before = s(0, pos);
        TString after = s(len + pos, s.Length() - (len + pos));
        TString var = s(pos + 2, len - 3);
        TString value(getenv(var.Data()));
        s = before + value + after;
    }

    while (s.Contains(r2)) {
        int pos = r2.Index(s, &len);
        TString before = s(0, pos);
        TString after = s(len + pos, s.Length() - (len + pos));
        TString var = s(pos + 1, len - 1);
        TString value(getenv(var.Data()));
        s = before + value + after;
    }

    return string(s.Data());
}

int ConfigTool::getIntParam(string name, int deflt) {
    int i;
    if (!m_doc.FindValue(name)) {
        if (m_debug)
            cout << "Key " << name << " not found ! Return " << deflt << endl;
        m_params_int[name] = deflt;
        return deflt;
    }
    try {
        m_doc[name] >> i;
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    m_params_int[name] = i;
    return i;
}

bool ConfigTool::getBoolParam(string name, bool deflt) {
    bool b;
    if (!m_doc.FindValue(name)) {
        if (m_debug)
            cout << "Key " << name << " not found ! Return " << deflt << endl;
        m_params_bool[name] = deflt;
        return deflt;
    }
    try {
        m_doc[name] >> b;
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    m_params_bool[name] = b;
    return b;
}

float ConfigTool::getFloatParam(string name, float deflt) {
    float f;
    if (!m_doc.FindValue(name)) {
        if (m_debug)
            cout << "Key " << name << " not found ! Return " << deflt << endl;
        m_params_float[name] = deflt;
        return deflt;
    }
    try {
        m_doc[name] >> f;
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    m_params_float[name] = f;
    return f;
}

double ConfigTool::getDoubleParam(string name, double deflt) {
    double f;
    if (!m_doc.FindValue(name)) {
        if (m_debug)
            cout << "Key " << name << " not found ! Return " << deflt << endl;
        m_params_double[name] = deflt;
        return deflt;
    }
    try {
        m_doc[name] >> f;
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    m_params_double[name] = f;
    return f;
}

string ConfigTool::getStringParam(string name, string deflt) {
    string f;
    if (!m_doc.FindValue(name)) {
        if (m_debug)
            cout << "Key " << name << " not found ! Return \"" << deflt << "\""
                 << endl;
        m_params_string[name] = deflt;
        return deflt;
    }
    try {
        if (m_doc[name].GetType() == YAML::CT_NONE)
            f = "";
        else
            m_doc[name] >> f;
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    m_params_string[name] = f;
    return f;
}

string ConfigTool::getPathParam(string name, string deflt) {
    return substEnvironmentVariables(getStringParam(name, deflt));
}

template <class T>
vector<T> ConfigTool::getParamVec(string name) {
    vector<T> v;
    if (!m_doc.FindValue(name)) {
        if (m_debug)
            cout << "Key " << name << " not found ! Return empty vector"
                 << endl;
        return v;
    }
    try {
        m_doc[name] >> v;
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    return v;
}

vector<int> ConfigTool::getIntParamVec(string name) {
    auto ret = getParamVec<int>(name);
    m_params_intVec[name] = ret;
    return ret;
}

vector<float> ConfigTool::getFloatParamVec(string name) {
    auto ret = getParamVec<float>(name);
    m_params_floatVec[name] = ret;
    return ret;
}

vector<double> ConfigTool::getDoubleParamVec(string name) {
    auto ret = getParamVec<double>(name);
    m_params_doubleVec[name] = ret;
    return ret;
}

vector<string> ConfigTool::getStringParamVec(string name) {
    auto ret = getParamVec<string>(name);
    m_params_stringVec[name] = ret;
    return ret;
}

template <class T>
void ConfigTool::setParam(string name, T val) {
    try {
        // first write a new document
        // whether the key does not exist yet
        YAML::Emitter emitter;
        if (!m_doc.FindValue(name)) {
            emitter << YAML::BeginMap;
            for (YAML::Iterator it = m_doc.begin(); it != m_doc.end(); ++it) {
                emitter << YAML::Key << it.first();
                emitter << YAML::Value << it.second();
            }
            emitter << YAML::Key << name;
            emitter << YAML::Value << val;
            emitter << YAML::EndMap;
            cout << "Key " << name << " added !" << endl;
        }
        // or if it is already here
        else {
            emitter << YAML::BeginMap;
            for (YAML::Iterator it = m_doc.begin(); it != m_doc.end(); ++it) {
                emitter << YAML::Key << it.first();
                emitter << YAML::Value;
                if (it.first() == name)
                    emitter << val;
                else
                    emitter << it.second();
            }
            emitter << YAML::EndMap;
            cout << "Key " << name << " replaced !" << endl;
        }
        // then replace m_doc with the new document
        stringstream stream(emitter.c_str());
        YAML::Parser parser(stream);
        parser.GetNextDocument(m_doc);
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
}

void ConfigTool::setIntParam(string name, int val) {
    setParam<int>(name, val);
}

void ConfigTool::setBoolParam(string name, bool val) {
    setParam<bool>(name, val);
}

void ConfigTool::setFloatParam(string name, float val) {
    setParam<float>(name, val);
}

void ConfigTool::setDoubleParam(string name, double val) {
    setParam<double>(name, val);
}

void ConfigTool::setStringParam(string name, string val) {
    setParam<string>(name, val);
}

void ConfigTool::setIntParamVec(string name, vector<int> val) {
    setParam<vector<int> >(name, val);
}

void ConfigTool::setFloatParamVec(string name, vector<float> val) {
    setParam<vector<float> >(name, val);
}

void ConfigTool::setDoubleParamVec(string name, vector<double> val) {
    setParam<vector<double> >(name, val);
}

void ConfigTool::setStringParamVec(string name, vector<string> val) {
    setParam<vector<string> >(name, val);
}

const YAML::Node& ConfigTool::getNode(string name) const {
    if (!m_doc.FindValue(name)) {
        cout << "Key " << name << " not found ! Return the whole document !"
             << endl;
        return m_doc;
    }
    try {
        if (m_doc[name].GetType() == YAML::CT_NONE)
            throw YAML::ParserException(YAML::Mark::null(), "Empty Node");
        else
            return m_doc[name];
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    return m_doc;
}

const YAML::Node& ConfigTool::getNode(string name, bool* found) const {
    if (!m_doc.FindValue(name)) {
        *found = false;
        return m_doc;
    }
    try {
        if (m_doc[name].GetType() == YAML::CT_NONE)
            throw YAML::ParserException(YAML::Mark::null(), "Empty Node");
        else
            return m_doc[name];
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
    return m_doc;
}

ConfigTool* ConfigTool::getConfigTool(string name) const {
    const YAML::Node& doc = getNode(name);
    ConfigTool* lp = new ConfigTool(name, doc);
    return lp;
}

void ConfigTool::appendNode(string name, unique_ptr<YAML::Node> node) {
    try {
        // first write a new document
        // whether the key does not exist yet
        YAML::Emitter emitter;
        if (!m_doc.FindValue(name)) {
            emitter << YAML::BeginMap;
            for (YAML::Iterator it = m_doc.begin(); it != m_doc.end(); ++it) {
                emitter << YAML::Key << it.first();
                emitter << YAML::Value << it.second();
            }
            emitter << YAML::Key << name;
            emitter << YAML::Value << *node;
            emitter << YAML::EndMap;
            cout << "Key " << name << " added !" << endl;
        }
        // or if it is already here
        else {
            emitter << YAML::BeginMap;
            for (YAML::Iterator it = m_doc.begin(); it != m_doc.end(); ++it) {
                emitter << YAML::Key << it.first();
                emitter << YAML::Value;
                if (it.first() == name)
                    emitter << *node;
                else
                    emitter << it.second();
            }
            emitter << YAML::EndMap;
            cout << "Key " << name << " replaced !" << endl;
        }
        // then replace m_doc with the new document
        stringstream stream(emitter.c_str());
        YAML::Parser parser(stream);
        parser.GetNextDocument(m_doc);
    } catch (YAML::ParserException& e) {
        std::cout << e.what() << endl;
    }
}

void ConfigTool::setOptInclude(bool optinc) {

    m_optinclude = optinc;
}

void ConfigTool::saveParamTree(TFile* file) {
    auto old_pwd = gDirectory;
    file->cd();

    TTree* tr = new TTree("config", "Configuration parameters");

    // branches
    for (auto& it : m_params_bool)
        tr->Branch(it.first.c_str(), &(it.second), (it.first + "/O").c_str());
    for (auto& it : m_params_int)
        tr->Branch(it.first.c_str(), &(it.second), (it.first + "/I").c_str());
    for (auto& it : m_params_float)
        tr->Branch(it.first.c_str(), &(it.second), (it.first + "/F").c_str());
    for (auto& it : m_params_double)
        tr->Branch(it.first.c_str(), &(it.second), (it.first + "/D").c_str());
    for (auto& it : m_params_string)
        tr->Branch(it.first.c_str(), &(it.second));

    for (auto& it : m_params_intVec)
        tr->Branch(it.first.c_str(), &(it.second));
    for (auto& it : m_params_floatVec)
        tr->Branch(it.first.c_str(), &(it.second));
    for (auto& it : m_params_doubleVec)
        tr->Branch(it.first.c_str(), &(it.second));
    for (auto& it : m_params_stringVec)
        tr->Branch(it.first.c_str(), &(it.second));

    // fill
    tr->Fill();
    tr->Write();

    // go back to where we were
    old_pwd->cd();
}

#endif
