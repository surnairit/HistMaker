#ifndef CONFIGTOOL_H
#define CONFIGTOOL_H

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "TFile.h"
#include "TRegexp.h"
#include "Yaml/yaml.h"

using namespace std;

class ConfigTool {

   public:
    // Constructors
    ConfigTool() {}
    ConfigTool(string inputFile, string inputModifier = "none",
               string path = "", bool debug = false);
    ConfigTool(string name, const YAML::Node& node, bool debug = false);

    // Destructors
    virtual ~ConfigTool();

    static string substEnvironmentVariables(const string val);
    static void setOptInclude(bool optinc = false);

    string getName() const;

    int getIntParam(string name, int deflt = 0);
    int getIntParam_0(string name);
    bool getBoolParam(string name, bool deflt = false);
    float getFloatParam(string name, float deflt = -1);
    double getDoubleParam(string name, double deflt = -1);
    string getStringParam(string name, string deflt = "");
    string getPathParam(
        string name,
        string deflt = "");  // like previous one, but substitute environment
                             // variables by their value

    vector<int> getIntParamVec(string name);
    vector<float> getFloatParamVec(string name);
    vector<double> getDoubleParamVec(string name);
    vector<string> getStringParamVec(string name);

    void setIntParam(string name, int val);
    void setBoolParam(string name, bool val);
    void setFloatParam(string name, float val);
    void setDoubleParam(string name, double val);
    void setStringParam(string name, string val);

    void setIntParamVec(string name, vector<int> val);
    void setFloatParamVec(string name, vector<float> val);
    void setDoubleParamVec(string name, vector<double> val);
    void setStringParamVec(string name, vector<string> val);

    const YAML::Node& getNode(string name) const;
    const YAML::Node& getNode(string name, bool* found) const;
    ConfigTool* getConfigTool(string name) const;
    void appendNode(string name, unique_ptr<YAML::Node> node);

    template <class T>
    vector<T> getParamVec(string name);

    template <class T>
    void setParam(string name, T val);

    void saveParamTree(TFile* file);

   protected:
    static bool m_optinclude;

   private:
    void includeYamlFile(const string& filename, string path = "",
                         int skiplines = 0);

    stringstream m_stream;
    YAML::Node m_doc;

    string m_name;

    bool m_debug;

    // record parameter values
    std::map<std::string, bool> m_params_bool;
    std::map<std::string, int> m_params_int;
    std::map<std::string, float> m_params_float;
    std::map<std::string, double> m_params_double;
    std::map<std::string, std::string> m_params_string;
    std::map<std::string, std::vector<int>> m_params_intVec;
    std::map<std::string, std::vector<float>> m_params_floatVec;
    std::map<std::string, std::vector<double>> m_params_doubleVec;
    std::map<std::string, std::vector<std::string>> m_params_stringVec;
};

#endif
