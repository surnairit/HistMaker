#ifndef MINITREESYSNAMEGETTER
#define MINITREESYSNAMEGETTER

#include <fstream>
#include <iostream>
#include <set>
#include <vector>

#include "ConfigTool.h"
#include "MiniTreeMakerCommon.h"
#include "TransientTree.h"

using namespace std;

class MiniTreeSysNameGetter {

   protected:
    MiniTreeMakerCommon* m_treeIn;

   public:
    MiniTreeSysNameGetter(MiniTreeMakerCommon* treeIn, ConfigTool* m_config);
    ~MiniTreeSysNameGetter() {}
    bool writeSysNameFiles;
    std::string filepath;

    std::map<std::string, std::set<std::string> > allSyst;

    void updateSysNames();
    void saveSysNames();
};

#endif
