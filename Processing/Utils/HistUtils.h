#ifndef HistUtils_h
#define HistUtils_h

#include <string>

#include "TFile.h"
#include "TH2.h"

namespace HistUtils {
TH2D* Convert1DTo2D(TFile* file, std::string name);
}

#endif  // ifndef HistUtils_h
