#include "AiReweightingTool.h"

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

AiReweightingTool::AiReweightingTool(std::string source, std::string target,
                                     std::string weightsFileName,
                                     bool debug /*, TString aiList*/) {

    TFile *weightsFile = TFile::Open(weightsFileName.c_str());
    if (!weightsFile) {
        std::cout << std::endl
                  << "ERROR: could not open file with weights: "
                  << weightsFileName << " -> Exiting!!" << std::endl;
        exit(10);
    } else {
        std::cout << std::endl << "AiReweightingTool" << std::endl;
        std::cout << "Successfully opened file: " << weightsFileName
                  << std::endl;
    }

    // if( btype!="W+" && btype!="W-" && btype!="Z" ) {
    //   std::cout << std::endl << "ERROR: incorrect boson type: " << btype <<
    //   std::endl; std::cout << std::endl << "       should be W+, W- or Z " <<
    //   std::endl; return;
    // }

    // m_aiList = aiList;

    std::cout << "AiReweightingTool will reweight: " << source << " => "
              << target << std::endl;
    std::cout << "  File:                          " << weightsFileName
              << std::endl;
    // std::cout << "  Boson type:                    " << btype << std::endl;

    // Polarization coefficients

    m_useAbsY = true;
    m_interpolate = false;
    m_impose_physical_pol_constraint = false;

    std::vector<std::string> varnames;
    varnames.push_back("_vs_pty");
    varnames.push_back("_vs_pt");
    varnames.push_back("_vs_y");
    std::vector<std::string> polnames;
    polnames.push_back("wminus");
    polnames.push_back("wplus");
    polnames.push_back("ztight");

    m_ipolvar = -99;
    m_ainb = 8;
    m_runoverai = m_ainb;

    TH1 *buffersource, *buffertarget;
    bool NoNLOTerms = false;
    // bool NoNLOTerms = true;
    std::stringstream ss;
    for (unsigned int ivariable = 0; ivariable < varnames.size(); ivariable++) {

        bool isok = true;
        m_h_aimom_source.clear();
        m_h_aimom_target.clear();

        for (unsigned int ibosons = 0; ibosons < polnames.size(); ibosons++) {

            if (!isok)
                break;
            for (unsigned int imom = 0; imom < m_ainb; imom++) {

                ss.str("");
                ss << imom;
                buffersource = (TH1 *)weightsFile->Get(
                    (source + "/a" + ss.str() + varnames.at(ivariable) +
                     polnames[ibosons])
                        .c_str());
                buffertarget = (TH1 *)weightsFile->Get(
                    (target + "/a" + ss.str() + varnames.at(ivariable) +
                     polnames[ibosons])
                        .c_str());

                //	cout <<
                // source+"/a"+ss.str()+varnames.at(ivariable)+polnames[ibosons]
                //<< " " << buffersource << endl; 	cout <<
                // target+"/a"+ss.str()+varnames.at(ivariable)+polnames[ibosons]
                //<< " " << buffertarget << endl;

                // Test the histo presence
                if ((buffersource == 0 || buffertarget == 0)) {
                    if (imom <= 4) {
                        isok = false;
                        break;
                    } else
                        NoNLOTerms = true;
                }

                if (buffersource && buffertarget) {

                    m_h_aimom_source.push_back(buffersource);
                    m_h_aimom_source.back()->SetDirectory(gROOT);
                    m_h_aimom_target.push_back(buffertarget);
                    m_h_aimom_target.back()->SetDirectory(gROOT);

                    // cout << m_h_aimom_source.size() << " " <<
                    // buffersource->GetName() << " " << m_h_aimom_target.size()
                    // << " " << buffertarget->GetName() << endl;
                }
            }
        }

        //	cout << isok << " " << ivariable << " " << m_ipolvar << endl;

        if (isok && m_ipolvar == -99) {
            m_ipolvar = ivariable;
            if (NoNLOTerms)
                m_runoverai = 5;
            break;
        }
    }

    cout << "  Available polarization maps: "
         << ((m_ipolvar == 0)
                 ? "_vs_pty"
                 : ((m_ipolvar == 1) ? "_vs_pt"
                                     : ((m_ipolvar == 2) ? "_vs_y" : "no")))
         << "    with " << m_runoverai << " coefficients" << endl;
    cout << "  Use Abs(y):        " << m_useAbsY << endl;
    cout << "  Use Interpolation: " << m_interpolate << endl;
    if (m_ipolvar == -99) {
        cout << "No polarization maps found (or not found for all bosons). "
                "Exiting!!";
        exit(10);
    }

    // debug
    m_debug = debug;
}

AiReweightingTool::~AiReweightingTool() {

    for (unsigned int i = 0; i < m_h_aimom_source.size(); i++)
        if (m_h_aimom_source[i] != 0)
            delete m_h_aimom_source[i];
    m_h_aimom_source.clear();
    for (unsigned int i = 0; i < m_h_aimom_target.size(); i++)
        if (m_h_aimom_target[i] != 0)
            delete m_h_aimom_target[i];
    m_h_aimom_target.clear();
}

double AiReweightingTool::GetPolarisationWeight(
    double ptGen, double yGen, double mGen, const std::vector<double> &aimom,
    int qgen) const {

    if (m_h_aimom_source.size() == 0 || m_ipolvar == -99)
        return 1.;

    int boson = 0;
    if (qgen == -1)
        boson = 0;  // W-
    else if (qgen == +1)
        boson = 1;  // W+
    else if (qgen == 0)
        boson = 2;
    else {
        // mistake: noisy exit
        std::cout << "Error in AiReweightingTool::GetPolarisationWeight: Boson "
                     "charge must be -1, 0 or +1.\n";
        return 1.;
    }

    //    cout << "boson " << boson << " ipolvar " << m_ipolvar << endl;

    int bin_source = 0, bin_target = 0, binx = 0, biny = 0;

    double ayGen = yGen;
    if (m_useAbsY)
        ayGen = fabs(yGen);

    switch (m_ipolvar) {

        case 0:  // abs(y) vs Pt

            binx =
                TMath::Range(1, m_h_aimom_source[0]->GetXaxis()->GetNbins(),
                             m_h_aimom_source[0]->GetXaxis()->FindBin(ayGen));
            biny = TMath::Range(
                1, m_h_aimom_source[0]->GetYaxis()->GetNbins(),
                m_h_aimom_source[0]->GetYaxis()->FindBin(ptGen / 1000.));

            bin_source = m_h_aimom_source[0]->GetBin(binx, biny);

            binx =
                TMath::Range(1, m_h_aimom_target[0]->GetXaxis()->GetNbins(),
                             m_h_aimom_target[0]->GetXaxis()->FindBin(ayGen));
            biny = TMath::Range(
                1, m_h_aimom_target[0]->GetYaxis()->GetNbins(),
                m_h_aimom_target[0]->GetYaxis()->FindBin(ptGen / 1000.));

            bin_target = m_h_aimom_target[0]->GetBin(binx, biny);

            break;

        case 1:  // Pt

            bin_source =
                TMath::Range(1, m_h_aimom_source[0]->GetNbinsX(),
                             m_h_aimom_source[0]->FindBin(ptGen / 1000.));
            bin_target =
                TMath::Range(1, m_h_aimom_target[0]->GetNbinsX(),
                             m_h_aimom_target[0]->FindBin(ptGen / 1000.));
            break;

        case 2:  // abs(y)

            bin_source = TMath::Range(1, m_h_aimom_source[0]->GetNbinsX(),
                                      m_h_aimom_source[0]->FindBin(ayGen));
            bin_target = TMath::Range(1, m_h_aimom_target[0]->GetNbinsX(),
                                      m_h_aimom_target[0]->FindBin(ayGen));
            break;
    }

    // cout << m_ipolvar << " " << biny << " " << binx << endl;
    // cout << "pt / y  " << ptGen/1000 << " / " << yGen << " == bin (" <<
    //   bin_source << "," << bin_target << ") " << endl; cout << endl;

    static std::vector<double> ai_source(m_ainb, 0.);
    static std::vector<double> ai_target(m_ainb, 0.);
    std::stringstream sstr;
    for (unsigned int imom = 0; imom < m_ainb; imom++) {

        sstr.str("");
        sstr << imom;
        if (m_runoverai == 5 && imom == 5) {
            //        if (imom == 5) {
            ai_source[5] = 0;
            ai_source[6] = 0;
            ai_source[7] = 0;
            ai_target[5] = 0;
            ai_target[6] = 0;
            ai_target[7] = 0;
            break;
        }

        if (!m_aiList.Contains(sstr.str())) {

            ai_source[imom] =
                m_h_aimom_source[boson * m_runoverai + imom]->GetBinContent(
                    bin_source);
            ai_target[imom] =
                m_h_aimom_source[boson * m_runoverai + imom]->GetBinContent(
                    bin_source);

        } else {

            //	  cout << boson << " " << m_runoverai << " " << imom << " " <<
            // boson * m_runoverai + imom << endl;

            if (!m_interpolate) {
                ai_source[imom] =
                    m_h_aimom_source[boson * m_runoverai + imom]->GetBinContent(
                        bin_source);
                ai_target[imom] =
                    m_h_aimom_target[boson * m_runoverai + imom]->GetBinContent(
                        bin_target);
            } else {
                ai_source[imom] =
                    m_h_aimom_source[boson * m_runoverai + imom]->Interpolate(
                        ayGen, ptGen / 1000.);
                ai_target[imom] =
                    m_h_aimom_target[boson * m_runoverai + imom]->Interpolate(
                        ayGen, ptGen / 1000.);
            }
        }
    }

    double source = TLVUtils::AiPolSum(ai_source, aimom);
    double target = TLVUtils::AiPolSum(ai_target, aimom);

    // cout << endl << "AiRew debug" << endl;
    // cout << " - pT,y : " << ptGen/1000. << " " << ayGen << endl;
    // cout << " - Ai : " << endl;
    // for(unsigned int imom = 0; imom < m_ainb; imom++)
    //   cout << "   " << imom << " " << ai_source[imom] << " / " <<
    // 	ai_target[imom] << endl;
    // cout << " - polynoms : " << endl;
    // for(unsigned int imom = 0; imom < m_ainb; imom++)
    //   cout << "   " << imom << " " << aimom[imom] << endl;
    // cout << " - weight : " << target/source << " = " << target << " / " <<
    //   source << endl;

    // calculated cross section should in principle be positive!
    if (source < 0.)
        return 1.;
    if (target < 0.) {
        if (source > 0.01)
            return 0.;
        else
            return 1.;
    }

    double weight = target / source;

    // cap weights at 0.1 or 10
    //  sometimes negative weights appear, which we leave intact, though
    //  this seems unreasonable and may need further debugging/understanding?!
    if (TMath::Abs(weight) < 0.1) {
        if (m_debug)
            std::cout << std::endl
                      << "Small pol weight " << weight << std::endl;
        weight = 0.1 * (weight > 0 ? +1.0 : -1.0);
    } else if (TMath::Abs(weight) > 10.) {
        if (m_debug)
            std::cout << std::endl
                      << "Large pol weight " << weight << std::endl;
        weight = 10. * (weight > 0 ? +1.0 : -1.0);
    }

    //  debug=true;
    if (m_debug) {
        std::cout << "boson pt, y, ay, m : " << ptGen << " " << yGen << " "
                  << ayGen << " " << mGen << std::endl;
        std::cout << "Ai source ";
        for (unsigned int imom = 0; imom < m_runoverai; imom++)
            std::cout << ai_source[imom] << " ";
        std::cout << std::endl << "Ai target ";
        for (unsigned int imom = 0; imom < m_runoverai; imom++)
            std::cout << ai_target[imom] << " ";
        std::cout << std::endl << "coeff ";
        for (unsigned int imom = 0; imom < m_runoverai; imom++)
            std::cout << aimom[imom] << " ";
        std::cout << std::endl;
        std::cout << "target / source xsec " << target << " / " << source
                  << "  " << weight << std::endl;
    }

    return weight;
}
