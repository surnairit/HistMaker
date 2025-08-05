
#ifndef ISOLATIONEFFICIENCYANALYSIS_H
#define ISOLATIONEFFICIENCYANALYSIS_H

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "UserBase.h"

class IsolationEfficiencyAnalysis : public UserBase {

   public:
    IsolationEfficiencyAnalysis(MiniTreeMakerCommon* treeIn,
                                TransientTree* treeOut,
                                ConfigTool* config);

    bool ExecuteBeforeSelection();
    bool ExecuteAfterSelection();
    bool ExecuteAfterSelectionFail();
    bool Initialize();
    bool Finalize();

   private:
    // Define your histos here
    TH1F* m_hist_lep_pt;
    TH1F* m_hist_lep_eta;
    TH1F* m_hist_lep_phi;

    TH1F* m_hist_nJets;
};

#endif
