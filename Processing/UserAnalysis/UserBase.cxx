#ifndef  USERBASE_CXX
#define  USERBASE_CXX

#include "UserBase.h"

UserBase::UserBase(MiniTreeMakerCommon* treeIn,
                   TransientTree* treeOut,
                   ConfigTool* config) :
  m_treeIn(treeIn),
  m_treeOut(treeOut),
  m_config(config) {
}

UserBase::~UserBase() {
}

#endif
