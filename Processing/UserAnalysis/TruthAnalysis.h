
#ifndef TRUTHANALYSIS_H
#define TRUTHANALYSIS_H

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/TransientTree.h"
#include "EventLoop/ConfigTool.h"
#include "UserBase.h"
#include "Utils/AiMoments.h"

class TruthAnalysis : public UserBase {

 public:

  TruthAnalysis(MiniTreeMakerCommon* treeIn,
                  TransientTree* treeOut,
                  ConfigTool* config);

  bool ExecuteBeforeSelection();  
  bool ExecuteAfterSelection();
  bool ExecuteAfterSelectionFail();
  bool Initialize(); 
  bool Finalize();

 private:

  AiMoments* m_aimom;

};

#endif
