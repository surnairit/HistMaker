
#ifndef COSTHETASTAR_H
#define COSTHETASTAR_H

#include "ConfigTool.h"
#include "MiniTreeMakerCommon.h"
#include "TGraphErrors.h"
#include "TH1F.h"
#include "TransientTree.h"
#include "UserBase.h"

class CosThetaStar : public UserBase {

   public:
    CosThetaStar(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                 ConfigTool* config);

    bool ExecuteBeforeSelection();
    bool ExecuteAfterSelection();
    bool ExecuteAfterSelectionFail();
    bool Initialize();
    bool Finalize();

    static TGraphErrors* compute_afb(TH1F* h_forward, TH1F* h_backward);

   private:
    vector<double> m_rapbins;
    vector<double> m_massbins;

    // Define your histos here
    vector<TH1F*> m_costhetastar;
    vector<TH1F*> m_forward;
    vector<TH1F*> m_backward;
};

#endif
