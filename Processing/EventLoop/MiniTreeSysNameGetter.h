#ifndef MINITREESYSNAMEGETTER
#define MINITREESYSNAMEGETTER

#include <vector>
#include <iostream>
#include <fstream>

#include "MiniTreeMakerCommon.h"
#include "TransientTree.h"
#include "ConfigTool.h"
#include <set>

using namespace std;

class MiniTreeSysNameGetter {

 protected : 
  MiniTreeMakerCommon* m_treeIn; 

 public:
 
  MiniTreeSysNameGetter(MiniTreeMakerCommon* treeIn, ConfigTool *m_config);
  ~MiniTreeSysNameGetter() {}
  bool writeSysNameFiles;
  std::string filepath;

  std::map<std::string, std::set<std::string> > allSyst;

  void updateSysNames();
  void saveSysNames();

};

#endif
