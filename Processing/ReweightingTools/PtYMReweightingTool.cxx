#include "PtYMReweightingTool.h"

#include <TF1.h>
#include <TFile.h>
#include <TMath.h>
#include <TROOT.h>
#include <TRandom.h>
#include <TString.h>

#include <iostream>
#include <map>
#include <sstream>
#include <string>

using namespace std;

PtYMReweightingTool::PtYMReweightingTool(std::string source, std::string target,
                                         std::string weightsFileName,
                                         RwtMode mode) {

    m_source = source;
    m_target = target;
    m_weightsFileName = weightsFileName;
    m_mode = mode;  // see header file for enum definitions
    m_useAbsY = true;
}

PtYMReweightingTool::~PtYMReweightingTool() {

    if (m_h_Ptweights)
        delete m_h_Ptweights;
    if (m_h_Yweights)
        delete m_h_Yweights;
    if (m_h_PtY_source)
        delete m_h_PtY_source;
    if (m_h_PtY_target)
        delete m_h_PtY_target;
    if (m_h_YM_source)
        delete m_h_YM_source;
    if (m_h_YM_target)
        delete m_h_YM_target;
    if (m_h_PtYM_source)
        delete m_h_PtYM_source;
    if (m_h_PtYM_target)
        delete m_h_PtYM_target;
}

bool PtYMReweightingTool::initialize(string btype, double sqrts) {

    TFile *weightsFile = TFile::Open(m_weightsFileName.c_str());
    if (!weightsFile) {
        std::cout << std::endl
                  << "ERROR: could not open file with weights: "
                  << m_weightsFileName << " -> Exiting!!" << std::endl;
        exit(10);
    } else {
        std::cout << std::endl << "PtYMReweightingTool" << std::endl;
        std::cout << "Successfully opened file: " << m_weightsFileName
                  << std::endl;
    }

    if (btype != "W+" && btype != "W-" && btype != "Z") {
        std::cout << std::endl
                  << "ERROR: incorrect boson type: " << btype << std::endl;
        std::cout << std::endl << "       should be W+, W- or Z " << std::endl;
        return false;
    }

    string bname;
    if (btype == "Z")
        bname = "zloose";
    if (btype == "W+")
        bname = "wplus";
    if (btype == "W-")
        bname = "wminus";

    if (m_source.find("TeV") == string::npos && sqrts > 0)
        m_source += "_" + to_string(int(sqrts)) + "TeV";
    if (m_target.find("TeV") == string::npos && sqrts > 0)
        m_target += "_" + to_string(int(sqrts)) + "TeV";

    std::cout << "PtYMReweightingTool will reweight: " << m_source << " => "
              << m_target << std::endl;
    std::cout << "  File:                            " << m_weightsFileName
              << std::endl;
    std::cout << "  Boson type:                      " << btype << std::endl;
    std::cout << "  Mode:                            " << m_mode << std::endl;
    std::cout << "  Check integrals" << std::endl;

    // Initialize histogram pointers

    // ... 1D pT, Y and M histograms

    m_h_Ptweights = 0;
    TH1 *sss = (TH1 *)weightsFile->Get((m_source + "/pt" + bname).c_str());
    TH1 *ddd = (TH1 *)weightsFile->Get((m_target + "/pt" + bname).c_str());
    if (sss && ddd && m_mode == Dim1_pT) {

        sss->Scale(1. / sss->Integral(0, -1));
        ddd->Scale(1. / ddd->Integral(0, -1));
        std::cout << "    pT source/target: " << sss->Integral(0, -1) << " / "
                  << ddd->Integral(0, -1) << std::endl;

        m_h_Ptweights = (TH1 *)ddd->Clone((m_source + "_pt" + bname).c_str());
        m_h_Ptweights->Divide(sss);
        m_h_Ptweights->SetDirectory(gROOT);

    } else if (m_mode == Dim1_pT) {
        std::cout << " Histogram(s) " << m_source + "/pt" + bname << " or "
                  << m_target + "/pt" + bname << " not found. Exiting!!"
                  << std::endl;
        exit(10);
    }

    m_h_Yweights = 0;
    sss = (TH1 *)weightsFile->Get((m_source + "/y" + bname).c_str());
    ddd = (TH1 *)weightsFile->Get((m_target + "/y" + bname).c_str());
    if (sss && ddd && m_mode == Dim1_Y) {

        sss->Scale(1. / sss->Integral(0, -1));
        ddd->Scale(1. / ddd->Integral(0, -1));
        std::cout << "    y source/target: " << sss->Integral(0, -1) << " / "
                  << ddd->Integral(0, -1) << std::endl;

        m_h_Yweights = (TH1 *)ddd->Clone((m_source + "_y" + bname).c_str());
        m_h_Yweights->Divide(sss);
        m_h_Yweights->SetDirectory(gROOT);

    } else if (m_mode == Dim1_Y) {
        std::cout << " Histogram(s) " << m_source + "/y" + bname << " or "
                  << m_target + "/y" + bname << " not found. Exiting!!"
                  << std::endl;
        exit(10);
    }

    m_h_Mweights =
        0;  // to be implemented. Potentially useful, eg. QCD/EW K-factors
    sss = (TH1 *)weightsFile->Get((m_source + "/m" + bname).c_str());
    ddd = (TH1 *)weightsFile->Get((m_target + "/m" + bname).c_str());
    if (sss && ddd && m_mode == Dim1_M) {

        sss->Scale(1. / sss->Integral(0, -1));
        ddd->Scale(1. / ddd->Integral(0, -1));
        std::cout << "    M source/target: " << sss->Integral(0, -1) << " / "
                  << ddd->Integral(0, -1) << std::endl;

        m_h_Mweights = (TH1 *)ddd->Clone((m_source + "_m" + bname).c_str());
        m_h_Mweights->Divide(sss);
        m_h_Mweights->SetDirectory(gROOT);

    } else if (m_mode == Dim1_M) {
        std::cout << " Histogram(s) " << m_source + "/m" + bname << " or "
                  << m_target + "/m" + bname << " not found. Exiting!!"
                  << std::endl;
        exit(10);
    }

    // ... 2D, 3D histograms

    // ...... (pT,y)

    m_h_PtYweights.clear();
    m_h_PtY_source =
        (TH2 *)weightsFile->Get((m_source + "/pty" + bname).c_str());
    m_h_PtY_target =
        (TH2 *)weightsFile->Get((m_target + "/pty" + bname).c_str());

    if (m_h_PtY_source && m_h_PtY_target &&
        (m_mode == Dim1_pTvsY || m_mode == Dim2_pTY)) {

        m_h_PtY_source->Scale(1. / m_h_PtY_source->Integral(0, -1, 0, -1));
        m_h_PtY_target->Scale(1. / m_h_PtY_target->Integral(0, -1, 0, -1));
        std::cout << "    pT,Y source/target: "
                  << m_h_PtY_source->Integral(0, -1, 0, -1) << " / "
                  << m_h_PtY_target->Integral(0, -1, 0, -1) << std::endl;

        TH1 *test_source;
        TH1 *test_target;
        stringstream buf;

        for (int ibin = 1; ibin <= m_h_PtY_source->GetNbinsY(); ibin++) {

            buf.str("");
            buf << "proj_source_wminus_" << ibin << endl;
            test_source = (TH1 *)m_h_PtY_source->ProjectionX(buf.str().c_str(),
                                                             ibin, ibin);
            if (m_mode == Dim1_pTvsY) {
                test_source->Scale(1 / test_source->Integral(0, -1));
            }

            buf.str("");
            buf << "proj_target_wminus_" << ibin << endl;
            test_target = (TH1 *)m_h_PtY_target->ProjectionX(buf.str().c_str(),
                                                             ibin, ibin);
            if (m_mode == Dim1_pTvsY) {
                test_target->Scale(1 / test_target->Integral(0, -1));
            }

            m_h_PtYweights.push_back(test_target);
            m_h_PtYweights.back()->Divide(test_source);
            m_h_PtYweights.back()->SetDirectory(gROOT);
        }

        m_h_PtY_source->SetDirectory(gROOT);
        m_h_PtY_target->SetDirectory(gROOT);
        m_h_PtY_target->Divide(m_h_PtY_source);

    } else if (m_mode == Dim1_pTvsY || m_mode == Dim2_pTY) {
        std::cout << " Histogram(s) " << m_source + "/pty" + bname << " or "
                  << m_target + "/pty" + bname << " not found. Exiting!!"
                  << std::endl;
        exit(10);
    }

    // ...... (y,M)

    m_h_YM_source = (TH2 *)weightsFile->Get((m_source + "/ym" + bname).c_str());
    m_h_YM_target = (TH2 *)weightsFile->Get((m_target + "/ym" + bname).c_str());

    if (m_h_YM_source && m_h_YM_target && m_mode == Dim2_YM) {

        m_h_YM_source->Scale(1. / m_h_YM_source->Integral(0, -1, 0, -1));
        m_h_YM_target->Scale(1. / m_h_YM_target->Integral(0, -1, 0, -1));
        std::cout << "    Y,M source/target: "
                  << m_h_YM_source->Integral(0, -1, 0, -1) << " / "
                  << m_h_YM_target->Integral(0, -1, 0, -1) << std::endl;

        m_h_YM_source->SetDirectory(gROOT);
        m_h_YM_target->SetDirectory(gROOT);
        m_h_YM_target->Divide(m_h_YM_source);

    } else if (m_mode == Dim2_YM) {
        std::cout << " Histogram(s) " << m_source + "/ym" + bname << " or "
                  << m_target + "/ym" + bname << " not found. Exiting!!"
                  << std::endl;
        exit(10);
    }

    // ...... (pT,M)

    m_h_YM_source =
        (TH2 *)weightsFile->Get((m_source + "/ptm" + bname).c_str());
    m_h_YM_target =
        (TH2 *)weightsFile->Get((m_target + "/ptm" + bname).c_str());

    if (m_h_YM_source && m_h_YM_target && m_mode == Dim2_pTM) {

        m_h_YM_source->Scale(1. / m_h_YM_source->Integral(0, -1, 0, -1));
        m_h_YM_target->Scale(1. / m_h_YM_target->Integral(0, -1, 0, -1));
        std::cout << "   pT,M source/target: "
                  << m_h_YM_source->Integral(0, -1, 0, -1) << " / "
                  << m_h_YM_target->Integral(0, -1, 0, -1) << std::endl;

        m_h_YM_source->SetDirectory(gROOT);
        m_h_YM_target->SetDirectory(gROOT);
        m_h_YM_target->Divide(m_h_YM_source);

    } else if (m_mode == Dim2_pTM) {
        std::cout << " Histogram(s) " << m_source + "/ptm" + bname << " or "
                  << m_target + "/ptm" + bname << " not found. Exiting!!"
                  << std::endl;
        exit(10);
    }

    // ...... (pT,y,M)

    m_h_PtYM_source =
        (TH3 *)weightsFile->Get((m_source + "/ptym" + bname).c_str());
    m_h_PtYM_target =
        (TH3 *)weightsFile->Get((m_target + "/ptym" + bname).c_str());

    if (m_h_PtYM_source && m_h_PtYM_target && m_mode == Dim3_pTYM) {

        m_h_PtYM_source->Scale(1. /
                               m_h_PtYM_source->Integral(0, -1, 0, -1, 0, -1));
        m_h_PtYM_target->Scale(1. /
                               m_h_PtYM_target->Integral(0, -1, 0, -1, 0, -1));
        std::cout << "    pT,Y,M source/target: "
                  << m_h_PtYM_source->Integral(0, -1, 0, -1, 0, -1) << " / "
                  << m_h_PtYM_target->Integral(0, -1, 0, -1, 0, -1)
                  << std::endl;

        m_h_PtYM_source->SetDirectory(gROOT);
        m_h_PtYM_target->SetDirectory(gROOT);
        m_h_PtYM_target->Divide(m_h_PtYM_source);

    } else if (m_mode == Dim3_pTYM) {
        std::cout << " Histogram(s) " << m_source + "/ptym" + bname << " or "
                  << m_target + "/ptym" + bname << " not found. Exiting!!"
                  << std::endl;
        exit(10);
    }

    return true;
}

double PtYMReweightingTool::GetPtWeight(double ptGen) const {

    if (!m_h_Ptweights)
        return 1.;

    int bin = m_h_Ptweights->FindBin(ptGen / 1000);  // weight histo is in GeV
    double weight = m_h_Ptweights->GetBinContent(bin);

    return weight;
}

double PtYMReweightingTool::GetPtYWeight(double mGen, double ptGen,
                                         double yGen) {

    double ayGen = yGen;
    if (m_useAbsY)
        ayGen = fabs(yGen);

    double weight = 1.;
    if (!m_h_PtY_source && !m_h_PtY_target)
        return 1.;

    if (m_mode == Dim1_pTvsY) {

        unsigned int bin_source = m_h_PtY_source->GetYaxis()->FindBin(ayGen);
        if (bin_source <= m_h_PtYweights.size()) {
            int bin = m_h_PtYweights.at(bin_source - 1)->FindBin(ptGen / 1000);
            weight = m_h_PtYweights.at(bin_source - 1)->GetBinContent(bin);
        }

    } else if (m_mode == Dim2_pTY) {

        unsigned int bin_source = m_h_PtY_source->FindBin(ptGen / 1000, ayGen);
        weight = m_h_PtY_target->GetBinContent(bin_source);

    } else if (m_mode == Dim3_pTYM) {

        unsigned int bin_source =
            m_h_PtYM_source->FindBin(mGen / 1000, ptGen / 1000, ayGen);
        weight = m_h_PtYM_target->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double PtYMReweightingTool::GetRapidityWeight(double mGen, double yGen) {

    double ayGen = yGen;
    if (m_useAbsY)
        ayGen = fabs(yGen);

    double weight = 1.;
    if (!m_h_Yweights)
        return weight;

    if (m_mode == Dim1_Y) {

        unsigned int bin_source = m_h_Yweights->FindBin(ayGen);
        weight = m_h_Yweights->GetBinContent(bin_source);

    } else if (m_mode == Dim2_YM) {

        unsigned int bin_source = m_h_YM_source->FindBin(mGen / 1000, ayGen);
        weight = m_h_YM_target->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double PtYMReweightingTool::GetWeight(double mGen, double ptGen, double yGen) {

    double ayGen = yGen;
    if (m_useAbsY)
        ayGen = fabs(yGen);

    double weight = 1.;

    if (m_mode == Dim1_pT) {

        if (!m_h_Ptweights)
            return weight;

        int bin = m_h_Ptweights->FindBin(ptGen / 1000);
        weight = m_h_Ptweights->GetBinContent(bin);

    } else if (m_mode == Dim1_Y) {

        if (!m_h_Yweights)
            return weight;

        int bin = m_h_Yweights->FindBin(ayGen);
        weight = m_h_Yweights->GetBinContent(bin);

        //    cout << "ptym " << m_useAbsY << " " << yGen << " " << ayGen << " "
        //    << bin << " " << weight << endl;

    } else if (m_mode == Dim1_M) {

        // to do

    } else if (m_mode == Dim1_pTvsY) {

        if (!m_h_PtY_target)
            return weight;

        int biny = m_h_PtY_target->GetYaxis()->FindBin(ayGen);
        if (biny <= (int)m_h_PtYweights.size()) {
            int binpt = m_h_PtYweights.at(biny - 1)->FindBin(ptGen / 1000);
            weight = m_h_PtYweights.at(biny - 1)->GetBinContent(binpt);
        }

    } else if (m_mode == Dim2_pTY) {

        if (!m_h_PtY_target)
            return weight;

        int bin = m_h_PtY_target->FindBin(ptGen / 1000, ayGen);
        weight = m_h_PtY_target->GetBinContent(bin);

        //    cout << "ptym " << m_useAbsY << " " << yGen << " " << ayGen << " "
        //    << bin << " " << weight << endl;

    } else if (m_mode == Dim2_YM) {

        if (!m_h_YM_target)
            return weight;

        int bin = m_h_YM_target->FindBin(mGen / 1000, ayGen);
        weight = m_h_YM_target->GetBinContent(bin);

    } else if (m_mode == Dim2_pTM) {

        // to do

    } else if (m_mode == Dim3_pTYM) {

        if (!m_h_PtYM_target)
            return weight;

        int bin = m_h_PtYM_target->FindBin(mGen / 1000, ptGen / 1000, ayGen);
        weight = m_h_PtYM_target->GetBinContent(bin);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

PtYMReweightingTool::RwtMode PtYMReweightingTool::toEnum(std::string mode) {

    if (mode == "Dim1_pT")
        return Dim1_pT;
    if (mode == "Dim1_Y")
        return Dim1_Y;
    if (mode == "Dim1_M")
        return Dim1_M;
    if (mode == "Dim1_pTvsY")
        return Dim1_pTvsY;
    if (mode == "Dim2_pTY")
        return Dim2_pTY;
    if (mode == "Dim2_YM")
        return Dim2_YM;
    if (mode == "Dim2_pTM")
        return Dim2_pTM;
    if (mode == "Dim3_pTYM")
        return Dim3_pTYM;
    return Unknown;
}
