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
    static void setOptInclude(bool optinc=false);

    string getName() const;

    int getIntParam(string name, int deflt = 0) const;
    int getIntParam_0(string name) const;
    bool getBoolParam(string name, bool deflt = false) const;
    float getFloatParam(string name, float deflt = -1) const;
    double getDoubleParam(string name, double deflt = -1) const;
    string getStringParam(string name, string deflt = "") const;
    string getPathParam(string name, string deflt = "")
        const;  // like previous one, but substitute environment variables by
                // their value

    vector<int> getIntParamVec(string name) const;
    vector<float> getFloatParamVec(string name) const;
    vector<double> getDoubleParamVec(string name) const;
    vector<string> getStringParamVec(string name) const;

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
    vector<T> getParamVec(string name) const;

    template <class T>
    void setParam(string name, T val);

   protected:

    static bool m_optinclude;
    
   private:

    void includeYamlFile(const string& filename, string path = "",
                         int skiplines = 0);

    stringstream m_stream;
    YAML::Node m_doc;

    string m_name;

    bool m_debug;
};

#endif
