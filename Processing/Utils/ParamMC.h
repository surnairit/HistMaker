#ifndef ParamsMC_h
#define ParamsMC_h
#include <map>
#include <sstream>
#include <vector>

class ParamsMC {

   public:
    // Constructor
    ParamsMC(const std::string& input_file);
    // Destructor
    ~ParamsMC();
    double getCrossSectionByFileName(
        const std::string&
            fileName);  // gets a MC sample file name, returns cross-section
    double getFiltEfficiencyByFileName(
        const std::string& fileName);  // returns GenFilterEfficiency
    double getCrossSectionByMCID(
        int energy, int mcID);  // gets energy (5 or 13) and MCID, returns CS
    double getFiltEfficiencyByMCID(int energy,
                                   int mcID);  // returns GenFilterEfficiency
    std::string getProcessTypeByMCID(int energy,
                                     int mcID);  // returns type of the process
    std::string getProcessTypeByMCID(int mcID);  // returns type of the process
    std::string getProcessTypeByFileName(
        const std::string& fileName);  // returns GenFilterEfficiency
    std::string getGeneratorTypeByFileName(
        const std::string& fileName);  // returns GenFilterEfficiency
    std::string getGeneratorTypeByMCID(int mcID);  // Sherpa or Powheg

    double getUpVarByFileName(
        const std::string& fileName);  // gets a MC sample file name, returns
                                       // cross-section + uncertainty
    double getDownVarByFileName(
        const std::string& fileName);  // gets a MC sample file name, returns
                                       // cross-section - uncertainty

    double getUpVarByMCID(
        int energy,
        int mcID);  // gets energy (5 or 13) and MCID, returns CS + uncertainty
    double getDownVarByMCID(
        int energy,
        int mcID);  // gets energy (5 or 13) and MCID, returns CS - uncertainty

   private:
    struct ListString {
        std::string fileName;
        int mcID;
        double crossSection;
        double genFiltEff;
        double uncertainty;
        std::string processType;
    };
    std::vector<ListString> fileContents;
    std::map<int, float> mcIDCS_5TeV;
    std::map<int, float> mcIDCS_13TeV;
    std::map<int, float> mcIDUncertainty_5TeV;
    std::map<int, float> mcIDUncertainty_13TeV;
    std::map<int, float> mcIDFiltEff_5TeV;
    std::map<int, float> mcIDFiltEff_13TeV;
    std::map<int, std::string> mcIDProcessType_5TeV;
    std::map<int, std::string> mcIDProcessType_13TeV;
    std::map<int, std::string> mcIDGeneratorType;
    std::map<std::string, float> fileNameFiltEff;
    std::map<std::string, float> fileNameCS;
    std::map<std::string, float> fileNameUncertainty;
    std::map<std::string, std::string> fileNameProcessType;
};

#endif /* ParamsMC_h */
