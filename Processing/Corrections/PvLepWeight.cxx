// SmearingTool includes
#ifndef PVLEPWEIGHT_CXX
#define PVLEPWEIGHT_CXX

#include "PvLepWeight.h"

#include <iostream>

#include "Utils/DBGUtils.h"

PvLepWeight::PvLepWeight(TString correctionFile, TString source, TString target,
                         TString proc) {

    m_fcalib = TFile::Open(correctionFile);
    if (m_fcalib == NULL) {
        std::cout << "PvLepWeight tool : File " << correctionFile
                  << "not found!" << std::endl;
        std::cout << "PvLepWeight tool : Exiting" << std::endl;
        exit(12);
    }
    if (source != "powheg" && source != "herwig" && source != "sherpa" &&
        source != "data") {
        std::cout << "PvLepWeight tool : inconsistent source provided : "
                  << source << std::endl;
        std::cout
            << "PvLepWeight tool : Source should be powheg, sherpa or data"
            << std::endl;
        std::cout << "PvLepWeight tool : Exiting" << std::endl;
        exit(12);
    }
    if (target != "powheg" && target != "herwig" && target != "sherpa" &&
        target != "data") {
        std::cout << "PvLepWeight tool : inconsistent target provided : "
                  << target << std::endl;
        std::cout
            << "PvLepWeight tool : target should be powheg, sherpa or data"
            << std::endl;
        std::cout << "PvLepWeight tool : Exiting" << std::endl;
        exit(12);
    }
    if (proc != "Wminusmunu" && proc != "Wplusmunu" && proc != "Wminusenu" &&
        proc != "Wplusenu") {
        std::cout << "PvLepWeight tool : inconsistent process provided : "
                  << proc << std::endl;
        std::cout << "PvLepWeight tool : process should be Wminusmunu, "
                     "Wplusmunu, Wminusenu or Wplusenu"
                  << std::endl;
        std::cout << "PvLepWeight tool : Exiting" << std::endl;
        exit(12);
    }
    m_funcSource_0t_frac = (TF1*)m_fcalib->Get(source + "_0t_frac");
    m_funcSource_1t_frac = (TF1*)m_fcalib->Get(source + "_1t_frac");
    m_funcSource_g1t_frac = (TF1*)m_fcalib->Get(source + "_g1t_frac");

    m_funcTarget_0t_frac = (TF1*)m_fcalib->Get(target + "_0t_frac");
    m_funcTarget_1t_frac = (TF1*)m_fcalib->Get(target + "_1t_frac");
    m_funcTarget_g1t_frac = (TF1*)m_fcalib->Get(target + "_g1t_frac");

    // old code rplaced by raimund
    // //Efficiency depends on what we do
    // TString v = "powheg";
    // if(source == "powheg" && target == "data")
    //   v+= "_data";
    // else if(source == "powheg" && target == "sherpa")
    //   v+= "_sherpa";
    // v+="_"+proc;
    // m_eff_g1t = (TF1*)m_fcalib->Get(v+"_g1t_veff");

    m_eff_0t = (TF1*)m_fcalib->Get("powheg_" + proc + "_0t_veff");
    m_eff_1t = (TF1*)m_fcalib->Get("powheg_" + proc + "_1t_veff");

    // g1t also depence on sample
    //   if sample = powheg no rewigting is used therfor simple name
    //
    TString vs = "powheg";
    if (source != "powheg") {
        vs += "_";
        vs += source;
    }
    vs += "_" + proc;
    m_funcSource_eff_g1t = (TF1*)m_fcalib->Get(vs + "_g1t_veff");
    TString vt = "powheg";
    if (target != "powheg") {
        vt += "_";
        vt += target;
    }
    vt += "_" + proc;
    m_funcTarget_eff_g1t = (TF1*)m_fcalib->Get(vt + "_g1t_veff");

    if (m_funcSource_0t_frac == NULL || m_funcSource_1t_frac == NULL ||
        m_funcSource_g1t_frac == NULL || m_funcTarget_0t_frac == NULL ||
        m_funcTarget_1t_frac == NULL || m_funcTarget_g1t_frac == NULL ||
        m_eff_0t == NULL || m_eff_1t == NULL || m_funcSource_eff_g1t == NULL ||
        m_funcTarget_eff_g1t == NULL) {
        std::cout << "PvLepWeight tool : Some functions not found!"
                  << std::endl;
        std::cout << "PvLepWeight tool : Source = " << source << std::endl;
        std::cout << "PvLepWeight tool : Target = " << target << std::endl;
        std::cout << "PvLepWeight tool : Exiting" << std::endl;
        exit(12);
    }
}

PvLepWeight::~PvLepWeight() {

    delete m_funcSource_0t_frac;
    delete m_funcSource_1t_frac;
    delete m_funcSource_g1t_frac;

    delete m_funcTarget_0t_frac;
    delete m_funcTarget_1t_frac;
    delete m_funcTarget_g1t_frac;

    delete m_eff_0t;
    delete m_eff_1t;
    delete m_funcSource_eff_g1t;
    delete m_funcTarget_eff_g1t;
    delete m_fcalib;
}

double PvLepWeight::getPvLepWeight(double bosonPt) {
    double pvLepWeight = 1.;
    double xmin, xmax;
    m_funcSource_0t_frac->GetRange(xmin, xmax);
    if (bosonPt / GeV > xmax)
        bosonPt = xmax * GeV;
    double frac0tD = m_funcTarget_0t_frac->Eval(bosonPt / GeV);
    double frac1tD = m_funcTarget_1t_frac->Eval(bosonPt / GeV);
    double fracg1tD = m_funcTarget_g1t_frac->Eval(bosonPt / GeV);

    double frac0tMC = m_funcSource_0t_frac->Eval(bosonPt / GeV);
    double frac1tMC = m_funcSource_1t_frac->Eval(bosonPt / GeV);
    double fracg1tMC = m_funcSource_g1t_frac->Eval(bosonPt / GeV);
    double eff1t = 1. - m_eff_1t->Eval(bosonPt / GeV);
    double effg1tD = 1. - m_funcTarget_eff_g1t->Eval(bosonPt / GeV);
    double effg1tMC = 1. - m_funcSource_eff_g1t->Eval(bosonPt / GeV);

    m_eff_0t->GetRange(xmin,
                       xmax);  // need to redo this because 0track efficiency
                               // functions should be frozen above 35 GeV...
    if (bosonPt / GeV > xmax)
        bosonPt = xmax * GeV;
    double eff0t = 1. - m_eff_0t->Eval(bosonPt / GeV);
    pvLepWeight = (frac0tD * eff0t + frac1tD * eff1t + fracg1tD * effg1tD) /
                  (frac0tMC * eff0t + frac1tMC * eff1t + fracg1tMC * effg1tMC);
    return pvLepWeight;
}

#endif
