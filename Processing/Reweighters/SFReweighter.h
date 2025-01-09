#ifndef SFREWEIGHTER_H
#define SFREWEIGHTER_H

#include <regex>
#include <string>
#include <vector>

#include "Corrections/LocalSF.h"
#include "Reweighter.h"
#include "Utils/ParamMC.h"

class SFReweighter : public Reweighter {

   public:
    SFReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                 string name, ConfigTool* config, LocalSF* m_localSF);

    ~SFReweighter() {}

    // maybe not the cleanest to have this as member variable but ok..
    bool m_isZMC;
    bool m_userMuonSFs;
    bool m_userElecSFs;

    void calculateWeights();

    std::map<std::string, std::vector<std::map<std::string, float>>>
        sysvectorsmap;
    std::map<std::string, std::vector<float>> nomSFmap;

   private:
    std::map<std::string, double>* m_Weights;
    LocalSF* m_SF;
    ParamsMC* m_mcpar;
    std::vector<std::string> muonSFsysts;
    std::vector<std::string> elecSFsysts;
    std::vector<std::string> elecSysSources;
    std::vector<std::string> muonSysSources;
    std::string el_recoWP;
    std::string mu_recoWP;
    float getMiniTreeNomWeight(int index, std::string leptype,
                               std::string source);
    std::map<std::string, float> getMiniTreeVariations(int index,
                                                       std::string leptype,
                                                       std::string source);

    std::map<std::string, std::vector<std::string>> SystematicsList;
    std::string configToSys(std::string leptype, std::string source);
    void readSystematicsList(std::string sysfile_str);

    void updateSFMaps();

    void filterSysts(std::vector<std::string> patterns);
    std::vector<std::string> filterNames(
        const std::vector<std::string>& names,
        const std::vector<std::string>& patterns);
};

#endif
