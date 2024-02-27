#include "BosonPtReweightingTool.h"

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

BosonPtReweightingTool::BosonPtReweightingTool(std::string source,
                                               std::string target,
                                               std::string weightsFileName,
                                               string RwtMode) {

    m_interpolateAi = false;
    m_impose_physical_pol_constraint = false;

    // RwtMode
    // = "0" : reweight pT in y slices (ie not a usual 2D or 3D reweighting)
    // = "1" : 2D (pT,y) reweighting
    // = "2" : 3D (M,pT,y) reweighting

    m_rwt2D = (RwtMode != "0");
    m_rwt3D = (m_rwt2D) ? ((RwtMode == "2") ? true : false) : false;

    // initialize histogram pointers

    m_h_Ptweights_Wplus = 0;
    m_h_Ptweights_Wminus = 0;
    m_h_Ptweights_Z = 0;

    m_h_PtYweights_Z.clear();
    m_h_PtY_source_Z = 0;
    m_h_PtY_target_Z = 0;

    m_h_PtYweights_Wplus.clear();
    m_h_PtY_source_Wplus = 0;
    m_h_PtY_target_Wplus = 0;

    m_h_PtYweights_Wminus.clear();
    m_h_PtY_source_Wminus = 0;
    m_h_PtY_target_Wminus = 0;

    m_h_PtY_source_Wplus = 0;
    m_h_PtY_source_Wminus = 0;
    m_h_PtY_source_Z = 0;
    m_h_PtY_target_Wplus = 0;
    m_h_PtY_target_Wminus = 0;
    m_h_PtY_target_Z = 0;
    m_h_MY_source_Wplus = 0;
    m_h_MY_source_Wminus = 0;
    m_h_MY_source_Z = 0;
    m_h_MY_target_Wplus = 0;
    m_h_MY_target_Wminus = 0;
    m_h_MY_target_Z = 0;

    m_h_Y_source_Wplus = 0;
    m_h_Y_source_Wminus = 0;
    m_h_Y_source_Z = 0;
    m_h_Y_target_Wplus = 0;
    m_h_Y_target_Wminus = 0;
    m_h_Y_target_Z = 0;

    m_h_Ptweights_Z_massbinned.clear();
    m_PtzCenters.clear();

    TFile *weightsFile = TFile::Open(weightsFileName.c_str());

    if (!weightsFile) {
        std::cout << std::endl
                  << "ERROR: could not open file with weights: "
                  << weightsFileName << std::endl;
        return;
    } else {
        std::cout << std::endl << "BosonPtReweightingTool" << std::endl;
        std::cout << "Successfully opened file: " << weightsFileName
                  << std::endl;
    }

    std::cout << "BosonPtReweightingTool will reweight: " << source << " => "
              << target << std::endl;
    std::cout << "  File:                    " << weightsFileName << std::endl;
    std::cout << "  Mode (sliced/2D/3D):     " << RwtMode << std::endl;
    std::cout << "  Check integrals" << std::endl;

    // Initialize weights

    // ... 1D pT histograms

    TH1 *sss, *ddd;
    sss = (TH1 *)weightsFile->Get((source + "/ptwplus").c_str());
    ddd = (TH1 *)weightsFile->Get((target + "/ptwplus").c_str());

    if (sss && ddd) {

        std::cout << "    pT W+ source/target: " << sss->Integral() << " / "
                  << ddd->Integral() << std::endl;
        m_h_Ptweights_Wplus = (TH1 *)ddd->Clone((source + "_ptwplus").c_str());
        m_h_Ptweights_Wplus->Divide(sss);
        m_h_Ptweights_Wplus->SetDirectory(gROOT);
    }

    sss = (TH1 *)weightsFile->Get((source + "/ptwminus").c_str());
    ddd = (TH1 *)weightsFile->Get((target + "/ptwminus").c_str());

    if (sss && ddd) {

        std::cout << "    pT W- source/target: " << sss->Integral() << " / "
                  << ddd->Integral() << std::endl;
        m_h_Ptweights_Wminus =
            (TH1 *)ddd->Clone((source + "_ptwminus").c_str());
        m_h_Ptweights_Wminus->Divide(sss);
        m_h_Ptweights_Wminus->SetDirectory(gROOT);
    }

    sss = (TH1 *)weightsFile->Get((source + "/ptztight").c_str());
    ddd = (TH1 *)weightsFile->Get((target + "/ptztight").c_str());

    if (sss && ddd) {

        std::cout << "    pT Z  source/target: " << sss->Integral() << " / "
                  << ddd->Integral() << std::endl;
        m_h_Ptweights_Z = (TH1 *)ddd->Clone((source + "_ptz").c_str());
        m_h_Ptweights_Z->Divide(sss);
        m_h_Ptweights_Z->SetDirectory(gROOT);
    }

    // ... 2D, 3D histograms

    // ...... Z

    m_h_PtY_source_Z =
        (TH2 *)weightsFile->Get((source + "/ptzyztight").c_str());
    m_h_PtY_target_Z =
        (TH2 *)weightsFile->Get((target + "/ptzyztight").c_str());

    if (m_h_PtY_source_Z && m_h_PtY_target_Z) {

        std::cout << "    pT,Y Z  source/target: "
                  << m_h_PtY_source_Z->Integral() << " / "
                  << m_h_PtY_target_Z->Integral() << std::endl;

        TH1 *test_source;
        TH1 *test_target;
        stringstream buf;

        for (int ibin = 1; ibin <= m_h_PtY_source_Z->GetNbinsY(); ibin++) {

            buf.str("");
            buf << "proj_source_z_" << ibin << endl;
            test_source = (TH1 *)m_h_PtY_source_Z->ProjectionX(
                buf.str().c_str(), ibin, ibin);
            if (!m_rwt2D)
                test_source->Scale(1 / test_source->Integral());

            buf.str("");
            buf << "proj_target_z_" << ibin << endl;
            test_target = (TH1 *)m_h_PtY_target_Z->ProjectionX(
                buf.str().c_str(), ibin, ibin);
            if (!m_rwt2D)
                test_target->Scale(1 / test_target->Integral());

            m_h_PtYweights_Z.push_back(test_target);
            m_h_PtYweights_Z.back()->Divide(test_source);
            m_h_PtYweights_Z.back()->SetDirectory(gROOT);
        }

        m_h_PtY_source_Z->SetDirectory(gROOT);
        m_h_PtY_target_Z->SetDirectory(gROOT);
        m_h_PtY_target_Z->Divide(m_h_PtY_source_Z);
    }

    m_h_MPtY_source_Z =
        (TH3 *)weightsFile->Get((source + "/mzptzyztight").c_str());
    m_h_MPtY_target_Z =
        (TH3 *)weightsFile->Get((target + "/mzptzyztight").c_str());

    if (m_h_MPtY_source_Z && m_h_MPtY_target_Z) {

        std::cout << "    pT,Y,M  Z  source/target: "
                  << m_h_MPtY_source_Z->Integral() << " / "
                  << m_h_MPtY_target_Z->Integral() << std::endl;

        m_h_MPtY_source_Z->SetDirectory(gROOT);
        m_h_MPtY_target_Z->SetDirectory(gROOT);
        m_h_MPtY_target_Z->Divide(m_h_MPtY_source_Z);
    }

    // Z y

    m_h_Y_source_Z = (TH1 *)weightsFile->Get((source + "/yztight").c_str());
    m_h_Y_target_Z = (TH1 *)weightsFile->Get((target + "/yztight").c_str());

    if (m_h_Y_source_Z && m_h_Y_target_Z) {

        m_h_Y_source_Z->Scale(1. / m_h_Y_source_Z->Integral());
        m_h_Y_target_Z->Scale(1. / m_h_Y_target_Z->Integral());

        std::cout << "    Y Z  source/target: " << m_h_Y_source_Z->Integral()
                  << " / " << m_h_Y_target_Z->Integral() << std::endl;

        m_h_Y_source_Z->SetDirectory(gROOT);
        m_h_Y_target_Z->SetDirectory(gROOT);
        m_h_Y_target_Z->Divide(m_h_Y_source_Z);
    }

    // Z y M

    m_h_MY_source_Z = (TH2 *)weightsFile->Get((source + "/mzyztight").c_str());
    m_h_MY_target_Z = (TH2 *)weightsFile->Get((target + "/mzyztight").c_str());

    if (m_h_MY_source_Z && m_h_MY_target_Z) {

        m_h_MY_source_Z->Scale(1. / m_h_MY_source_Z->Integral());
        m_h_MY_target_Z->Scale(1. / m_h_MY_target_Z->Integral());
        std::cout << "    M Y Z  source/target: " << m_h_MY_source_Z->Integral()
                  << " / " << m_h_MY_target_Z->Integral() << std::endl;

        m_h_MY_source_Z->SetDirectory(gROOT);
        m_h_MY_target_Z->SetDirectory(gROOT);
        m_h_MY_target_Z->Divide(m_h_MY_source_Z);

    } else
        m_rwt3D = false;

    // ...... W+

    m_h_PtY_source_Wplus =
        (TH2 *)weightsFile->Get((source + "/ptwywplus").c_str());
    m_h_PtY_target_Wplus =
        (TH2 *)weightsFile->Get((target + "/ptwywplus").c_str());

    if (m_h_PtY_source_Wplus && m_h_PtY_target_Wplus) {

        std::cout << "    pT,Y W+ source/target: "
                  << m_h_PtY_source_Wplus->Integral() << " / "
                  << m_h_PtY_target_Wplus->Integral() << std::endl;

        TH1 *test_source;
        TH1 *test_target;
        stringstream buf;

        for (int ibin = 1; ibin <= m_h_PtY_source_Wplus->GetNbinsY(); ibin++) {

            buf.str("");
            buf << "proj_source_wplus_" << ibin << endl;
            test_source = (TH1 *)m_h_PtY_source_Wplus->ProjectionX(
                buf.str().c_str(), ibin, ibin);
            if (!m_rwt2D)
                test_source->Scale(1 / test_source->Integral());

            buf.str("");
            buf << "proj_target_wplus_" << ibin << endl;
            test_target = (TH1 *)m_h_PtY_target_Wplus->ProjectionX(
                buf.str().c_str(), ibin, ibin);
            if (!m_rwt2D)
                test_target->Scale(1 / test_target->Integral());

            m_h_PtYweights_Wplus.push_back(test_target);
            m_h_PtYweights_Wplus.back()->Divide(test_source);
            m_h_PtYweights_Wplus.back()->SetDirectory(gROOT);
        }

        m_h_PtY_source_Wplus->SetDirectory(gROOT);
        m_h_PtY_target_Wplus->SetDirectory(gROOT);
        m_h_PtY_target_Wplus->Divide(m_h_PtY_source_Wplus);
    }

    m_h_MPtY_source_Wplus =
        (TH3 *)weightsFile->Get((source + "/mwptwywplus").c_str());
    m_h_MPtY_target_Wplus =
        (TH3 *)weightsFile->Get((target + "/mwptwywplus").c_str());

    if (m_h_MPtY_source_Wplus && m_h_MPtY_target_Wplus) {

        std::cout << "    pT,Y,M W+ source/target: "
                  << m_h_MPtY_source_Wplus->Integral() << " / "
                  << m_h_MPtY_target_Wplus->Integral() << std::endl;

        m_h_MPtY_source_Wplus->SetDirectory(gROOT);
        m_h_MPtY_target_Wplus->SetDirectory(gROOT);
        m_h_MPtY_target_Wplus->Divide(m_h_MPtY_source_Wplus);
    }

    // W+ y

    m_h_Y_source_Wplus = (TH1 *)weightsFile->Get((source + "/ywplus").c_str());
    m_h_Y_target_Wplus = (TH1 *)weightsFile->Get((target + "/ywplus").c_str());

    if (m_h_Y_source_Wplus && m_h_Y_target_Wplus) {

        m_h_Y_source_Wplus->Scale(1. / m_h_Y_source_Wplus->Integral());
        m_h_Y_target_Wplus->Scale(1. / m_h_Y_target_Wplus->Integral());
        std::cout << "    Y W+  source/target: "
                  << m_h_Y_source_Wplus->Integral() << " / "
                  << m_h_Y_target_Wplus->Integral() << std::endl;

        m_h_Y_source_Wplus->SetDirectory(gROOT);
        m_h_Y_target_Wplus->SetDirectory(gROOT);
        m_h_Y_target_Wplus->Divide(m_h_Y_source_Wplus);
    }

    // W+ y M

    m_h_MY_source_Wplus =
        (TH2 *)weightsFile->Get((source + "/mwywplus").c_str());
    m_h_MY_target_Wplus =
        (TH2 *)weightsFile->Get((target + "/mwywplus").c_str());

    if (m_h_MY_source_Wplus && m_h_MY_target_Wplus) {

        m_h_MY_source_Wplus->Scale(1. / m_h_MY_source_Wplus->Integral());
        m_h_MY_target_Wplus->Scale(1. / m_h_MY_target_Wplus->Integral());
        std::cout << "    M Y W+  source/target: "
                  << m_h_MY_source_Wplus->Integral() << " / "
                  << m_h_MY_target_Wplus->Integral() << std::endl;

        m_h_MY_source_Wplus->SetDirectory(gROOT);
        m_h_MY_target_Wplus->SetDirectory(gROOT);
        m_h_MY_target_Wplus->Divide(m_h_MY_source_Wplus);

    } else

        m_rwt3D = false;

    // ...... W-

    m_h_PtY_source_Wminus =
        (TH2 *)weightsFile->Get((source + "/ptwywminus").c_str());
    m_h_PtY_target_Wminus =
        (TH2 *)weightsFile->Get((target + "/ptwywminus").c_str());

    if (m_h_PtY_source_Wminus && m_h_PtY_target_Wminus) {

        std::cout << "    pT,Y W- source/target: "
                  << m_h_PtY_source_Wminus->Integral() << " / "
                  << m_h_PtY_target_Wminus->Integral() << std::endl;

        TH1 *test_source;
        TH1 *test_target;
        stringstream buf;

        for (int ibin = 1; ibin <= m_h_PtY_source_Wminus->GetNbinsY(); ibin++) {

            buf.str("");
            buf << "proj_source_wminus_" << ibin << endl;
            test_source = (TH1 *)m_h_PtY_source_Wminus->ProjectionX(
                buf.str().c_str(), ibin, ibin);
            if (!m_rwt2D)
                test_source->Scale(1 / test_source->Integral());

            buf.str("");
            buf << "proj_target_wminus_" << ibin << endl;
            test_target = (TH1 *)m_h_PtY_target_Wminus->ProjectionX(
                buf.str().c_str(), ibin, ibin);
            if (!m_rwt2D)
                test_target->Scale(1 / test_target->Integral());

            m_h_PtYweights_Wminus.push_back(test_target);
            m_h_PtYweights_Wminus.back()->Divide(test_source);
            m_h_PtYweights_Wminus.back()->SetDirectory(gROOT);
        }

        m_h_PtY_source_Wminus->SetDirectory(gROOT);
        m_h_PtY_target_Wminus->SetDirectory(gROOT);
        m_h_PtY_target_Wminus->Divide(m_h_PtY_source_Wminus);
    }

    m_h_MPtY_source_Wminus =
        (TH3 *)weightsFile->Get((source + "/mwptwywminus").c_str());
    m_h_MPtY_target_Wminus =
        (TH3 *)weightsFile->Get((target + "/mwptwywminus").c_str());

    if (m_h_MPtY_source_Wminus && m_h_MPtY_target_Wminus) {

        std::cout << "    pT,Y,M W- source/target: "
                  << m_h_MPtY_source_Wminus->Integral() << " / "
                  << m_h_MPtY_target_Wminus->Integral() << std::endl;

        m_h_MPtY_source_Wminus->SetDirectory(gROOT);
        m_h_MPtY_target_Wminus->SetDirectory(gROOT);
        m_h_MPtY_target_Wminus->Divide(m_h_MPtY_source_Wminus);
    }
    // W- y

    m_h_Y_source_Wminus =
        (TH1 *)weightsFile->Get((source + "/ywminus").c_str());
    m_h_Y_target_Wminus =
        (TH1 *)weightsFile->Get((target + "/ywminus").c_str());

    if (m_h_Y_source_Wminus && m_h_Y_target_Wminus) {

        m_h_Y_source_Wminus->Scale(1. / m_h_Y_source_Wminus->Integral());
        m_h_Y_target_Wminus->Scale(1. / m_h_Y_target_Wminus->Integral());
        std::cout << "    Y W-  source/target: "
                  << m_h_Y_source_Wminus->Integral() << " / "
                  << m_h_Y_target_Wminus->Integral() << std::endl;

        m_h_Y_source_Wminus->SetDirectory(gROOT);
        m_h_Y_target_Wminus->SetDirectory(gROOT);
        m_h_Y_target_Wminus->Divide(m_h_Y_source_Wminus);
    }

    // W- y M

    m_h_MY_source_Wminus =
        (TH2 *)weightsFile->Get((source + "/mwywminus").c_str());
    m_h_MY_target_Wminus =
        (TH2 *)weightsFile->Get((target + "/mwywminus").c_str());

    if (m_h_MY_source_Wminus && m_h_MY_target_Wminus) {

        m_h_MY_source_Wminus->Scale(1. / m_h_MY_source_Wminus->Integral());
        m_h_MY_target_Wminus->Scale(1. / m_h_MY_target_Wminus->Integral());
        std::cout << "    M Y W-  source/target: "
                  << m_h_MY_source_Wminus->Integral() << " / "
                  << m_h_MY_target_Wminus->Integral() << std::endl;

        m_h_MY_source_Wminus->SetDirectory(gROOT);
        m_h_MY_target_Wminus->SetDirectory(gROOT);
        m_h_MY_target_Wminus->Divide(m_h_MY_source_Wminus);

    } else

        m_rwt3D = false;
}
}

//===============================================================================================================
BosonPtReweightingTool::~BosonPtReweightingTool() {
    if (m_h_Ptweights_Wplus)
        delete m_h_Ptweights_Wplus;
    if (m_h_Ptweights_Wminus)
        delete m_h_Ptweights_Wminus;
    if (m_h_Ptweights_Z)
        delete m_h_Ptweights_Z;

    if (m_h_PtY_source_Wplus)
        delete m_h_PtY_source_Wplus;
    if (m_h_PtY_source_Wminus)
        delete m_h_PtY_source_Wminus;
    if (m_h_PtY_source_Z)
        delete m_h_PtY_source_Z;

    if (m_h_PtY_target_Wplus)
        delete m_h_PtY_target_Wplus;
    if (m_h_PtY_target_Wminus)
        delete m_h_PtY_target_Wminus;
    if (m_h_PtY_target_Z)
        delete m_h_PtY_target_Z;

    if (m_h_MPtY_source_Wplus)
        delete m_h_MPtY_source_Wplus;
    if (m_h_MPtY_source_Wminus)
        delete m_h_MPtY_source_Wminus;
    if (m_h_MPtY_source_Z)
        delete m_h_MPtY_source_Z;

    if (m_h_MPtY_target_Wplus)
        delete m_h_MPtY_target_Wplus;
    if (m_h_MPtY_target_Wminus)
        delete m_h_MPtY_target_Wminus;
    if (m_h_MPtY_target_Z)
        delete m_h_MPtY_target_Z;

    if (m_h_Y_target_Wplus)
        delete m_h_Y_target_Wplus;
    if (m_h_Y_target_Wminus)
        delete m_h_Y_target_Wminus;
    if (m_h_Y_target_Z)
        delete m_h_Y_target_Z;

    if (m_h_MY_target_Wplus)
        delete m_h_MY_target_Wplus;
    if (m_h_MY_target_Wminus)
        delete m_h_MY_target_Wminus;
    if (m_h_MY_target_Z)
        delete m_h_MY_target_Z;

    for (unsigned int i = 0; i < m_h_aimom_source.size(); i++)
        if (m_h_aimom_source[i] != 0)
            delete m_h_aimom_source[i];
    m_h_aimom_source.clear();
    for (unsigned int i = 0; i < m_h_aimom_target.size(); i++)
        if (m_h_aimom_target[i] != 0)
            delete m_h_aimom_target[i];
    m_h_aimom_target.clear();

    for (unsigned int i = 0; i < m_h_Ptweights_Z_massbinned.size(); i++)
        if (m_h_Ptweights_Z_massbinned[i] != 0)
            delete m_h_Ptweights_Z_massbinned[i];
    m_h_Ptweights_Z_massbinned.clear();
}

double BosonPtReweightingTool::GetPtWeightWplus(double ptWGen) const {

    if (!m_h_Ptweights_Wplus)
        return 1.;

    int bin =
        m_h_Ptweights_Wplus->FindBin(ptWGen / 1000);  // weight histo is in GeV
    double weight = m_h_Ptweights_Wplus->GetBinContent(bin);

    return weight;
}

double BosonPtReweightingTool::GetPtWeightWminus(double ptWGen) const {

    if (!m_h_Ptweights_Wminus)
        return 1.;

    int bin =
        m_h_Ptweights_Wminus->FindBin(ptWGen / 1000);  // weight histo is in GeV
    double weight = m_h_Ptweights_Wminus->GetBinContent(bin);

    return weight;
}

double BosonPtReweightingTool::GetPtWeightZ(double ptZGen, double mZGen) const {

    double weight = 1.;
    if (!m_h_Ptweights_Z)
        return weight;

    int bin =
        m_h_Ptweights_Z->FindBin(ptZGen / 1000.);  // weight histo is in GeV
    weight = m_h_Ptweights_Z->GetBinContent(bin);

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double BosonPtReweightingTool::GetPtYWeightWplus(double mGen, double ptWGen,
                                                 double yWGen) {

    double weight = 1.;
    if (!m_h_PtY_source_Wplus && !m_h_PtY_target_Wplus)
        return weight;

    if (!m_rwt2D) {

        unsigned int bin_source =
            m_h_PtY_source_Wplus->GetYaxis()->FindBin(fabs(yWGen));
        if (bin_source <= m_h_PtYweights_Wplus.size()) {
            int bin =
                m_h_PtYweights_Wplus.at(bin_source - 1)->FindBin(ptWGen / 1000);
            weight =
                m_h_PtYweights_Wplus.at(bin_source - 1)->GetBinContent(bin);
        }

    } else {

        unsigned int bin_source =
            (!m_rwt3D)
                ? m_h_PtY_source_Wplus->FindBin(ptWGen / 1000, fabs(yWGen))
                : m_h_MPtY_source_Wplus->FindBin(mGen / 1000, ptWGen / 1000,
                                                 fabs(yWGen));
        weight = (!m_rwt3D) ? m_h_PtY_target_Wplus->GetBinContent(bin_source)
                            : m_h_MPtY_target_Wplus->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double BosonPtReweightingTool::GetPtYWeightWminus(double mGen, double ptWGen,
                                                  double yWGen) {

    double weight = 1.;
    if (!m_h_PtY_source_Wminus && !m_h_PtY_target_Wminus)
        return 1.;

    if (!m_rwt2D) {

        unsigned int bin_source =
            m_h_PtY_source_Wminus->GetYaxis()->FindBin(fabs(yWGen));
        if (bin_source <= m_h_PtYweights_Wminus.size()) {
            int bin = m_h_PtYweights_Wminus.at(bin_source - 1)
                          ->FindBin(ptWGen / 1000);
            weight =
                m_h_PtYweights_Wminus.at(bin_source - 1)->GetBinContent(bin);
        }

    } else {

        unsigned int bin_source =
            (!m_rwt3D)
                ? m_h_PtY_source_Wminus->FindBin(ptWGen / 1000, fabs(yWGen))
                : m_h_MPtY_source_Wminus->FindBin(mGen / 1000, ptWGen / 1000,
                                                  fabs(yWGen));
        weight = (!m_rwt3D) ? m_h_PtY_target_Wminus->GetBinContent(bin_source)
                            : m_h_MPtY_target_Wminus->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double BosonPtReweightingTool::GetPtYWeightZ(double mGen, double ptZGen,
                                             double yZGen) {

    double weight = 1.;
    if (!m_h_PtY_source_Z && !m_h_PtY_target_Z)
        return weight;

    if (!m_rwt2D) {

        unsigned int bin_source =
            m_h_PtY_source_Z->GetYaxis()->FindBin(fabs(yZGen));
        if (bin_source <= m_h_PtYweights_Z.size()) {
            int bin =
                m_h_PtYweights_Z.at(bin_source - 1)->FindBin(ptZGen / 1000);
            weight = m_h_PtYweights_Z.at(bin_source - 1)->GetBinContent(bin);
        }

    } else {

        unsigned int bin_source =
            (!m_rwt3D) ? m_h_PtY_source_Z->FindBin(ptZGen / 1000, fabs(yZGen))
                       : m_h_MPtY_source_Z->FindBin(mGen / 1000, ptZGen / 1000,
                                                    fabs(yZGen));
        weight = (!m_rwt3D) ? m_h_PtY_target_Z->GetBinContent(bin_source)
                            : m_h_MPtY_target_Z->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double BosonPtReweightingTool::GetRapidityWeightZ(double mGen, double yZGen) {

    double weight = 1.;

    if (!m_h_Y_source_Z && !m_h_Y_target_Z)
        return 1.;

    if (!m_rwt2D) {

        unsigned int bin_source = m_h_Y_source_Z->FindBin(fabs(yZGen));
        weight = m_h_Y_target_Z->GetBinContent(bin_source);

    } else {

        unsigned int bin_source =
            m_h_MY_source_Z->FindBin(mGen / 1000, fabs(yZGen));
        weight = m_h_MY_target_Z->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double BosonPtReweightingTool::GetRapidityWeightWplus(double mGen,
                                                      double yWGen) {

    double weight = 1.;

    if (!m_h_Y_source_Wplus && !m_h_Y_target_Wplus)
        return 1.;

    if (!m_rwt2D) {

        unsigned int bin_source = m_h_Y_source_Wplus->FindBin(fabs(yWGen));
        weight = m_h_Y_target_Wplus->GetBinContent(bin_source);

    } else {

        unsigned int bin_source =
            m_h_MY_source_Wplus->FindBin(mGen / 1000, fabs(yWGen));
        weight = m_h_MY_target_Wplus->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}

double BosonPtReweightingTool::GetRapidityWeightWminus(double mGen,
                                                       double yWGen) {

    double weight = 1.;
    if (!m_h_Y_source_Wminus && !m_h_Y_target_Wminus)
        return weight;

    if (!m_rwt2D) {

        unsigned int bin_source = m_h_Y_source_Wminus->FindBin(fabs(yWGen));
        weight = m_h_Y_target_Wminus->GetBinContent(bin_source);

    } else {

        unsigned int bin_source =
            m_h_MY_source_Wminus->FindBin(mGen / 1000, fabs(yWGen));
        weight = m_h_MY_target_Wminus->GetBinContent(bin_source);
    }

    if (weight <= 0 || weight > 100. || TMath::IsNaN(weight))
        return 1.;

    return weight;
}
