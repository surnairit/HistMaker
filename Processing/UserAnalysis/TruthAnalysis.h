
#ifndef TRUTHANALYSIS_H
#define TRUTHANALYSIS_H

#include "MiniTreeMakerCommon.h"
#include "TransientTree.h"
#include "ConfigTool.h"
#include "UserBase.h"
#include "AiMoments.h"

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
