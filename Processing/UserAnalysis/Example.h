#ifndef EXAMPLE_H
#define EXAMPLE_H

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "UserBase.h"

class Example : public UserBase {

   public:
    Example(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
            ConfigTool* config);

    bool ExecuteBeforeSelection();
    bool ExecuteAfterSelection();
    bool ExecuteAfterSelectionFail();
    bool Initialize();
    bool Finalize();

   private:
    // Define your histograms here
    TH1F* m_histAll;
    TH1F* m_histSel;
    // weighted histos
    vector<TH1F*> m_histAll_wt;
    vector<TH1F*> m_histSel_wt;
};

#endif
