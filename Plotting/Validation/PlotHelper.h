#ifndef PLOTHELPER_H
#define PLOTHELPER_H

#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "TCanvas.h"
#include "TFile.h"
#include "TH1.h"
#include "TLatex.h"
#include "TLegend.h"
#include "TSystem.h"

class PlotVar {

   public:
    PlotVar(string name, double xmin, double xmax, int rebin = 1, double ymin = 0.9, double ymax = 1.1);
    ~PlotVar();

    string m_name;
    double m_xmin, m_xmax, m_ymin, m_ymax;
    int m_rebin;
};

class PlotHelper {

   public:
    PlotHelper();
    ~PlotHelper();

    void labelize(string label = "ATLAS");
    void compare(const vector<TH1*> const_vh, string xtitle = "", string ytitle = "", double xmin = -999, double xmax = -999, double ymin = -999, double ymax = -999, string prefix = "");

    bool allBlack = false;

    bool noLegend = false;
    double legendXmin = 0.18;
    double legendYmin = 0.18;
    string legendOption = "lep";

    bool logy = false;
    bool norm = false;
    bool ratio = false;
    bool quadsum = false;

    bool noLabel = true;
    double labelX = 0.19;
    double labelY = 0.88;
};
#endif
