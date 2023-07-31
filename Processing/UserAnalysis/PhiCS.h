
#ifndef PHICS_H
#define PHICS_H

#include "MiniTreeMakerCommon.h"
#include "TransientTree.h"
#include "ConfigTool.h"
#include "UserBase.h"

#include "TH1F.h"
#include "TLorentzVector.h"

#include <tuple>
#include <map>
   
using Triplet = std::tuple<int, int, int>;

class PhiCS : public UserBase {

   public:
      PhiCS(MiniTreeMakerCommon* treeIn,
            TransientTree* treeOut,
            ConfigTool* config);

      bool ExecuteBeforeSelection();  
      bool ExecuteAfterSelection();
      bool ExecuteAfterSelectionFail();
      bool Initialize(); 
      bool Finalize();

   private:
      vector<float> m_betavalues;
      vector<float> m_etabins;
      unsigned int m_nsmear;
      bool m_2Detabinning;
      bool m_isMC;
      //Define your histos here
      map<Triplet, TH1F*> m_hists;
};

#endif
