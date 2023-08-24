#include <iostream>
#include "ParamMC.h"
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>

// Initialized in the constructor - gets an input file as an argument
ParamsMC::ParamsMC (const std::string& input_file) {
    std::cout<<"ParamMC initialization started" << std::endl;
    std::string rawString;
    ListString structString;
    std::string parsedString[5];
    std::ifstream in;
    in.open(input_file);
    if (!in) {
        std::cerr << "Unable to open file datafile.txt";
        return;
    }
    
    while(!in.eof()){
      std::getline(in, rawString);
      if(rawString.size()==0)
	continue;      

      std::stringstream line(rawString);
      line >> structString.mcID;
      line >> structString.crossSection;
      line >> structString.genFiltEff;
      line >> structString.uncertainty;
      line >> structString.processType;
      line >> structString.fileName;

      fileContents.push_back(structString);
    }
    
    for (unsigned int j = 0; j < fileContents.size(); j++ ) {
      fileNameCS[fileContents[j].fileName]= fileContents[j].crossSection;
      fileNameUncertainty[fileContents[j].fileName]= fileContents[j].uncertainty;
      fileNameFiltEff[fileContents[j].fileName]= fileContents[j].genFiltEff;
  
      if (fileContents[j].fileName.find("Sherpa") != std::string::npos) {
        mcIDGeneratorType[fileContents[j].mcID] = "Sherpa";
      }
      else if( (fileContents[j].fileName.find("PowhegPythia") != std::string::npos) || (fileContents[j].fileName.find("PhPy") != std::string::npos) ) {	
        mcIDGeneratorType[fileContents[j].mcID] = "PowhegPythia";
      }
      else if (fileContents[j].fileName.find("PhH7") != std::string::npos) {
        mcIDGeneratorType[fileContents[j].mcID] = "PowhegHerwig7";
      }
      if (fileContents[j].fileName.find("5TeV") != std::string::npos) {
	mcIDCS_5TeV[fileContents[j].mcID] = fileContents[j].crossSection;
    mcIDUncertainty_5TeV[fileContents[j].mcID] = fileContents[j].uncertainty;

	mcIDFiltEff_5TeV[fileContents[j].mcID] = fileContents[j].genFiltEff;
	mcIDProcessType_5TeV[fileContents[j].mcID] = fileContents[j].processType;
      }
      else if (fileContents[j].fileName.find("13TeV") != std::string::npos || fileContents[j].fileName.find("13p6TeV") != std::string::npos) { // include 13.6 TeV into 13 TeV, ugly hack
	mcIDCS_13TeV[fileContents[j].mcID] = fileContents[j].crossSection;
    mcIDUncertainty_13TeV[fileContents[j].mcID] = fileContents[j].uncertainty;

	mcIDFiltEff_13TeV[fileContents[j].mcID] = fileContents[j].genFiltEff;
	mcIDProcessType_13TeV[fileContents[j].mcID] = fileContents[j].processType;
      }
      else std::cout<< "Unknown file name format. MCID search not available." << std::endl;
    }
    
    std::cout << "Initialization completed" << std::endl;
    
}

double ParamsMC::getCrossSectionByFileName(const std::string& fileName) {
    auto entry = fileNameCS.find(fileName);
    if (entry != fileNameCS.end())
    {
        return entry->second;
    }
    else
        
    {
        return 0;
    }
}
double ParamsMC::getUpVarByFileName(const std::string& fileName) {
    auto entry = fileNameCS.find(fileName);
    if ((entry != fileNameCS.end()))
    {
        return entry->second *(1 + fileNameUncertainty.find(fileName)->second);
    }
    else
        
    {
        return 0;
    }
}
double ParamsMC::getDownVarByFileName(const std::string& fileName) {
    auto entry = fileNameCS.find(fileName);
    if (entry != fileNameCS.end())
    {
        return entry->second *(1 - fileNameUncertainty.find(fileName)->second);
    }
    else
        
    {
        return 0;
    }
}
double ParamsMC::getFiltEfficiencyByFileName(const std::string& fileName) {
    auto entry = fileNameFiltEff.find(fileName);
    if (entry != fileNameFiltEff.end())
    {
        return entry->second;
    }
    else
        
    {
        return 0;
    }
}

std::string ParamsMC::getProcessTypeByFileName(const std::string& fileName) {
    auto entry = fileNameProcessType.find(fileName);
    if (entry != fileNameProcessType.end())
    {
        return entry->second;
    }
    else
        
    {
        return 0;
    }
}

std::string ParamsMC::getGeneratorTypeByFileName(const std::string& fileName) {
    if (fileName.find("Sherpa") != std::string::npos)
    {
        return "Sherpa";
    }

    if ( (fileName.find("PowhegPythia") != std::string::npos) || (fileName.find("PhPy") != std::string::npos) )
    {
        return "PowhegPythia";
    }

    if ( fileName.find("PhH7") != std::string::npos )
    {
        return "PowhegHerwig7";
    }

    else
    {
        std::cout << "ParamsMC: Generator type unknown" << std::endl;
        return "Unknown";
    }
}
std::string ParamsMC::getGeneratorTypeByMCID(int mcID) {
   auto entry = mcIDGeneratorType.find(mcID);
   if (entry != mcIDGeneratorType.end())
     return entry->second;
   else {
        std::cout << "ParamsMC: Generator type unknown" << std::endl;
        return "Unknown";
   }
}

double ParamsMC::getFiltEfficiencyByMCID(int energy, int mcID) {
    if (energy == 5) {
        auto entry = mcIDFiltEff_5TeV.find(mcID);
        if (entry != mcIDFiltEff_5TeV.end())
        {
            return entry->second;
        }
        else
            
        {
            return 0;
        }
    }
    else if (energy == 13) {
        auto entry = mcIDFiltEff_13TeV.find(mcID);
        if (entry != mcIDFiltEff_13TeV.end())
        {
            return entry->second;
        }
        else
            
        {
            return 0;
        }
    }
    else {
        std::cout << "Invalid energy" << std::endl;
        return 0;
        }
}

double ParamsMC::getCrossSectionByMCID(int energy, int mcID) {
    if (energy == 5) {
        auto entry = mcIDCS_5TeV.find(mcID);
        if (entry != mcIDCS_5TeV.end())
        {
            return entry->second;
        }
        else
            
        {
            return 0; //
        }
    }
    else if (energy == 13) {
        auto entry = mcIDCS_13TeV.find(mcID);
        if (entry != mcIDCS_13TeV.end())
        {
            return entry->second;
        }
        else
            
        {
            return 0; //
        }
    }
    else {
        std::cout << "Invalid energy" << std::endl;
        return 0;
    }
}

double ParamsMC::getUpVarByMCID(int energy, int mcID) {
    if (energy == 5) {
        auto entry = mcIDCS_5TeV.find(mcID);
        if (entry != mcIDCS_5TeV.end())

        {
            return entry->second*(1 + mcIDUncertainty_5TeV.find(mcID)->second);
        }
        else
            
        {
            return 0; //
        }
    }
    else if (energy == 13) {
        auto entry = mcIDCS_13TeV.find(mcID);
        if (entry != mcIDCS_13TeV.end() )
        {
            return entry->second*(1 + mcIDUncertainty_13TeV.find(mcID)->second);
        }
        else
            
        {
            return 0; //
        }
    }
    else {
        std::cout << "Invalid energy" << std::endl;
        return 0;
    }
}

double ParamsMC::getDownVarByMCID(int energy, int mcID) {
    if (energy == 5) {
        auto entry = mcIDCS_5TeV.find(mcID);
        if (entry != mcIDCS_5TeV.end())
        {
            return entry->second*(1 - mcIDUncertainty_5TeV.find(mcID)->second);
        }
        else
            
        {
            return 0; //
        }
    }
    else if (energy == 13) {
        auto entry = mcIDCS_13TeV.find(mcID);
        if (entry != mcIDCS_13TeV.end() )
        {
            return entry->second*(1 - mcIDUncertainty_13TeV.find(mcID)->second);
        }
        else
            
        {
            return 0; //
        }
    }
    else {
        std::cout << "Invalid energy" << std::endl;
        return 0;
    }
}

std::string  ParamsMC::getProcessTypeByMCID(int energy, int mcID) {
    if (energy == 5) {
        auto entry = mcIDProcessType_5TeV.find(mcID);
        if (entry != mcIDProcessType_5TeV.end())
        {
            return entry->second;
        }
        else
            
        {
            return 0; //
        }
    }
    else if (energy == 13) {
        auto entry = mcIDProcessType_13TeV.find(mcID);
        if (entry != mcIDProcessType_13TeV.end())
        {
            return entry->second;
        }
        else
            
        {
            return 0; //
        }
    }
    else {
        std::cout << "ParamsMC : Invalid energy" << std::endl;
        return 0;
    }
}

std::string  ParamsMC::getProcessTypeByMCID(int mcID) {
  
  std::string type5 = "";
  auto entry5 = mcIDProcessType_5TeV.find(mcID);
  if (entry5 != mcIDProcessType_5TeV.end())
    type5 = entry5->second;
  
  std::string type13 = "";
  auto entry13 = mcIDProcessType_13TeV.find(mcID);
  if (entry13 != mcIDProcessType_13TeV.end())
    type13 = entry13->second;
  
  if(type5!="" && type13=="")
    return type5;
  else if(type5=="" && type13!="")
    return type13;
  else if(type5!="" && type13!="" && type5!=type13) {
    std::cout << "ParamsMC : same ID / different types. Shouldn't happen!" << std::endl;
    return "InconsistentID";
  } else if(type5=="" && type13=="") {
    std::cout << "ParamsMC : ID not found" << std::endl;
    return "NotFound";
  }
  
  return type5;
  
}

ParamsMC::~ParamsMC () {}
