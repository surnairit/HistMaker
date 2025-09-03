#ifndef TESTUSERANALYSIS_H
#define TESTUSERANALYSIS_H

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "UserBase.h"

class TestUserAnalysis : public UserBase {

    public:
        TestUserAnalysis(MiniTreeMakerCommon* treeIn,
                                    TransientTree* treeOut,
                                    ConfigTool* config);

        bool ExecuteBeforeSelection();
        bool ExecuteAfterSelection();
        bool ExecuteAfterSelectionFail();
        bool Initialize();
        bool Finalize();

    private:
        TH1D* m_hist_mll;
};

#endif
