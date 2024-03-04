
#ifndef RECOILCALIBHISTOS_CXX
#define RECOILCALIBHISTOS_CXX

#include "RecoilCalibHistos.h"

#include <map>
#include <string>
#include <vector>

RecoilCalibHistos::RecoilCalibHistos(MiniTreeMakerCommon* treeIn,
                                     TransientTree* treeOut, ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {

    m_AlgName = "RecoilCalibHistos";
    whichCalib = config->getIntParam("WHICHCALIB", 0);
    hrcalibfile = config->getStringParam("HRCALIBFILE", "");
    hrcalibfile_iter1 = config->getStringParam("HRCALIBFILE_ITER1", "");
    isMC = config->getBoolParam("ISMC", true);
    doCalUpar = config->getBoolParam("CALUPAR", false);
    doCalPtUpar = config->getBoolParam("CALPTUPAR", false);
    doMykolaSETUE = config->getBoolParam("DOMYKOLASETUE", false);
    CalibActivatedInMainCode = config->getIntParam("RECOILCALIB_USR", 0);
    SYSVAR = config->getStringParam("RECOILCALIB_SYSVAR", "");
    HR_calib_chan = config->getStringParam("RECOILCALIB_Channel", "");
    SherpaCalib = config->getIntParam("HRRECOILCALIB_SHERPA", 0);
    doZ2D = config->getBoolParam("DOZ2D", false);
    pt1D = config->getIntParam("PT1D", 0);
    Sumet1D = config->getIntParam("SUMET1D", 0);
    cout << "Recoil sysvar = " << SYSVAR << endl;
}

bool RecoilCalibHistos::ExecuteBeforeSelection() {
    m_eventCount++;
    float GeV = 1000.;
    float sumEt = (*m_treeIn->u_sumet)["el_loose_pfoEM"];
    float sumEtUE = (*m_treeIn->u_sumet)["el_loose_pfoEM"] -
                    (*m_treeIn->u_pt)["el_loose_pfoEM"];

    float weight = 1.;
    float wgen = 1.;
    if (isMC) {
        weight = m_treeOut->genWeight;
        wgen = m_treeOut->genWeight;
        TLorentzVector genBos;
        genBos.SetPtEtaPhiE(m_treeIn->tboson_pt, m_treeIn->tboson_eta,
                            m_treeIn->tboson_phi, m_treeIn->tboson_e);
        int binx = hweight->GetXaxis()->FindBin(genBos.Pt() / GeV);
        int biny = hweight->GetYaxis()->FindBin(sumEtUE / GeV);

        if (genBos.Pt() / GeV > hweight->GetXaxis()->GetXmax())
            binx = hweight->GetXaxis()->GetNbins();
        if (sumEtUE / GeV > hweight->GetYaxis()->GetXmax())
            biny = hweight->GetYaxis()->GetNbins();
        if ((apply_calib || apply_set)) {
            weight *= hweight->GetBinContent(binx, biny);
            if (fabs(weight) < 1e-5)
                weight = 1.;  // set lower limit to get reasonable weight
            else if (fabs(weight) > 30)
                weight = 1.;  // set higher limit to get reasonable weight

            if (pt1D != 0) {
                float weight_1d = 1.;
                binx = hweight1D->GetXaxis()->FindBin(genBos.Pt() / GeV);
                if (genBos.Pt() / GeV > hweight1D->GetXaxis()->GetXmax())
                    binx = hweight1D->GetXaxis()->GetNbins();
                weight_1d = hweight1D->GetBinContent(binx);
                if (weight_1d < 1e-5)
                    weight_1d = 1.;  // set lower limit to get reasonable weight
                else if (weight_1d > 30)
                    weight_1d = 1.;  // set higher limit to get reasonable
                                     // weight
                weight *= weight_1d;
            }

            // need to have calibrated uT for this

            if (Sumet1D != 0) {
                if (!CalibActivatedInMainCode) {
                    std::cout << "ERROR RECOILCALIBHISTOS : recoil calibration "
                                 "NOT activated in main code "
                              << endl;
                    std::cout << "ERROR RECOILCALIBHISTOS : recoil calibration "
                                 "NOT activated in main code "
                              << endl;
                    std::cout
                        << "ERROR RECOILCALIBHISTOS : Together with Sumet1D "
                        << endl;
                    std::cout
                        << "ERROR RECOILCALIBHISTOS : Together with Sumet1D "
                        << endl;
                    exit(43);
                }
                // need to have calibrated uT for this. But BE CAREFUL : NEED TO
                // BE USED WITH CALIBRATION ACTIVATED
                TLorentzVector upfo;
                upfo.SetPtEtaPhiM((m_treeOut->ut_tlv).Pt(), 0.,
                                  (m_treeOut->ut_tlv).Phi(), 0.);
                float weight_1d = 1.;
                binx = hweight1DSumet->GetXaxis()->FindBin(upfo.Pt() / GeV);
                if (upfo.Pt() / GeV > hweight1DSumet->GetXaxis()->GetXmax())
                    binx = hweight1DSumet->GetXaxis()->GetNbins();
                biny = hweight1DSumet->GetYaxis()->FindBin(sumEtUE / GeV);
                if (sumEtUE / GeV > hweight1DSumet->GetYaxis()->GetXmax())
                    biny = hweight1DSumet->GetYaxis()->GetNbins();
                weight_1d = hweight1DSumet->GetBinContent(binx, biny);
                // smoothing
                if (hweight_smoothing != NULL)
                    if (upfo.Pt() / GeV <
                        hweight_smoothing->GetXaxis()->GetXmax()) {
                        binx = hweight_smoothing->GetXaxis()->FindBin(
                            upfo.Pt() / GeV);
                        weight_1d *= hweight_smoothing->GetBinContent(binx);
                    }

                // pT_ll vs pT_truth differences
                binx = hhh->GetXaxis()->FindBin(upfo.Pt() / GeV);
                if (upfo.Pt() / GeV > hhh->GetXaxis()->GetXmax())
                    binx = hhh->GetXaxis()->GetNbins();
                binx = hhh->GetXaxis()->FindBin(upfo.Pt() / GeV);
                weight_1d *= hhh->GetBinContent(binx);

                if (weight_1d < 1e-5)
                    weight_1d = 1.;  // set lower limit to get reasonable weight
                else if (weight_1d > 30)
                    weight_1d = 1.;  // set higher limit to get reasonable
                                     // weight
                weight *= weight_1d;
            }
        }
        h_ptvtrue_orig->Fill(genBos.Pt() / GeV, wgen);
        h_ptvtrue_w->Fill(genBos.Pt() / GeV, weight);
        h_ptvtrue_setue_orig->Fill(genBos.Pt() / GeV, sumEtUE / GeV, wgen);
        // cout << m_treeOut->genLeptons_tlv[0].Pt() << endl;
        if (fabs(m_treeOut->genBoson_type) == 24 &&
            m_treeOut->genLeptons_tlv[0].Pt() > 25000 &&
            fabs(m_treeOut->genLeptons_tlv[0].Eta()) < 2.5 &&
            m_treeOut->genNeutrinos_tlv[0].Pt() > 25000 &&
            m_treeOut->genBoson_mT > 50000) {  // W+/W-
            h_ptvtrue_setue_orig_fid->Fill(genBos.Pt() / GeV, sumEtUE / GeV,
                                           wgen);
        }
        if (fabs(m_treeOut->genBoson_type) == 23 &&
            m_treeOut->genLeptons_tlv[0].Pt() > 25000 &&
            m_treeOut->genLeptons_tlv[1].Pt() > 25000 &&
            fabs(m_treeOut->genLeptons_tlv[0].Eta()) < 2.5 &&
            fabs(m_treeOut->genLeptons_tlv[1].Eta()) < 2.5 &&
            66e3 < m_treeOut->genBoson_tlv.M() &&
            m_treeOut->genBoson_tlv.M() < 116e3) {  // W+/W-
            h_ptvtrue_setue_orig_fid->Fill(genBos.Pt() / GeV, sumEtUE / GeV,
                                           wgen);
        }

        h_ptvtrue_setue_w->Fill(genBos.Pt() / GeV, sumEtUE / GeV, weight);
        /*
        if(m_eventCount < 30 ){
          cout << "event number " <<m_eventCount << endl;
          cout << "weight =  " <<weight << endl;
          cout << "gen pT = " <<genBos.Pt()/GeV<< endl;
          cout << "setue = " << sumEtUE/GeV<< endl;
          cout << "n charged = " << ( m_treeIn->u_nPFO_charged)<< endl;
          cout << "n neutral = " << (m_treeIn->u_nPFO_neutral)<< endl;
          cout << "set = " << sumEt/GeV<< endl;
          cout << "uT = " << (*m_treeIn->u_pt)["el_loose_pfoEM"]/GeV<< endl;
          cout << endl;
        }
        */
    }
    return true;
}

bool RecoilCalibHistos::ExecuteAfterSelectionFail() {

    return false;
}
bool RecoilCalibHistos::ExecuteAfterSelection() {
    m_eventCount_f++;
    // if ( (*m_treeIn->tphoton_pt).size() != 0)
    //  return false;

    TLorentzVector tboson = (m_treeOut->genBoson_tlv);
    // tboson.SetPtEtaPhiE(*m_treeIn->tboson_pt,
    // *m_treeIn->tboson_eta,*m_treeIn->tboson_phi,*m_treeIn->tboson_e);
    // //std::vector<int> truthCharge,
    std::vector<TLorentzVector> recoLeptons;
    if (m_treeOut->mucut_tlv.size() > 0)
        recoLeptons = (m_treeOut->mucut_tlv);
    else if (m_treeOut->elcut_tlv.size() > 0)
        recoLeptons = (m_treeOut->elcut_tlv);
    bool Wselection = false, Zselection = false;
    // std::cout << "size of muon vector = " << (m_treeOut->mucut_tlv).size() <<
    // std::endl;
    if (recoLeptons.size() == 1)
        Wselection = true;
    else if (recoLeptons.size() == 2)
        Zselection = true;
    else {
        std::cout << "Error : you should feed the RecoilCalibHisto with lepton "
                     "vectors of the right size"
                  << std::endl;
        exit(10);
    }
    // std::vector<int> recoCharge,

    TLorentzVector upfo;
    // NEED TO DO THAT TO KEEP CONTROL OVER WHAT CALIBRATION STEP IS APPLIED
    upfo.SetPtEtaPhiM((*m_treeIn->u_pt)[m_recoilAlg], 0.,
                      (*m_treeIn->u_phi)[m_recoilAlg], 0.);
    float sumet = (*m_treeIn->u_sumet)[m_recoilAlg];
    // do SETUE a bit below
    float mu = m_treeIn->actual_mu;
    // mu cut for 2015 comparison studies
    // if(mu > 1.3)
    // return false;
    // sumet reduced !
    // double set = sumet;

    // TBD when weight is not 0 ?

    double recoWeight = m_treeOut->eventWeight;
    /*
      if(m_eventCount < 30 ){
        cout << "event number " <<m_eventCount << endl;
        cout << "weight treeOut =  " << recoWeight << endl;
        cout << endl;
      }*/
    // if(CalibActivatedInMainCode) //remove SET weight
    //   recoWeight /= m_treeOut->sumetWeight;
    /*
    if(m_eventCount < 30 ){
      cout << "event number " <<m_eventCount << endl;
      cout << "weight treeOut / sumetWeight =  " << recoWeight << endl;
      cout << endl;
    }
*/
    // double recoWeight = 1.;
    // std::cout <<  m_treeOut->sumetWeight <<std::endl;

    // For W selection it is expected to have 1 selected lepton
    // (*Letptons.size()==1) For Z selection it is expected to have 2 selected
    // lepton (*Letptons.size()==2) charge should be stored in the same order as
    // the Leptons
    float GeV = 1000.;

    // if(isMC && tboson_pt->size() > 0 )boson.SetPtEtaPhiE(tboson_pt->at(0),
    // tboson_eta->at(0),tboson_phi->at(0),tboson_e->at(0)); else boson=lepton;
    // for W we use uperp and upar w.r.t. the lepton axis
    // Although, would be nice to have also the true W PT in case of MC...to be
    // implemented Because like this, the bias/resolution vs pTV/SET are not
    // well calculated
    TLorentzVector boson;
    if (Wselection) {
        boson = recoLeptons.at(0);
        if (SherpaCalib != 0)
            boson = tboson;
    } else if (Zselection) {
        boson = recoLeptons.at(0) + recoLeptons.at(1);
        // tboson = boson;
    }
    // SETUE
    double k = 1.;
    if (doMykolaSETUE && Zselection) {
        if (boson.Pt() > -10000 && boson.Pt() < threshold)
            k = f_mykola->Eval(boson.Pt());
        else
            k = 1.55;
    } else if (doMykolaSETUE && isMC) {  // W MC case
        if (tboson.Pt() > -10000 && tboson.Pt() < threshold)
            k = f_mykola->Eval(tboson.Pt());
        else
            k = 1.55;
    } else if (doMykolaSETUE) {  // W data : should never happen!
        std::cout
            << "Error : you should not use modified SET with a data W selection"
            << std::endl;
        exit(18);
    }
    sumet -= k * upfo.Pt();

    // std::cout << "lep_eta = " << (recoLeptons.at(0)).Eta() << "  pT(Z)_reco
    // = " << boson.Pt() / 1000 <<"  SET/GeV=   "<< sumet/1000 << "  uT_uncorr =
    // " << upfo.Pt()/1000;

    // R&D : Wminus only!!
    /*
        if(m_McGen_rch == "PowhegPythia" && HR_calib_chan == "wm"){
        if(hrcalibfile.find("5TeV") != std::string::npos)
        sumet = sumet * 1.015;
        else if(hrcalibfile.find("13TeV") != std::string::npos)
        sumet = sumet * 1.02;
        else {
        cout << "wrong sqrts detected by RecoilCalibHistos , exiting "<< endl;
        exit(44);
        }
        }
     */
    //	apply recoil calibration !
    ////	ux, uy corr
    double corr = uxcorr->Eval(sumet / GeV);
    if (isMC && (apply_calib || apply_phi))
        upfo.SetPx(upfo.Px() + (corr * GeV));
    corr = uycorr->Eval(sumet / GeV);
    if (isMC && (apply_calib || apply_phi))
        upfo.SetPy(upfo.Py() + (corr * GeV));
    if (isMC) {
        // response correction : get the bias (data - mc)
        int binx = resp_corr->GetXaxis()->FindBin(tboson.Pt() / GeV);
        if (resp_corr->GetXaxis()->GetXmax() < tboson.Pt() / GeV)
            binx = resp_corr->GetNbinsX();
        // limit to 50 GeV
        // if(50. < boson.Pt()/GeV)
        //  binx=resp_corr->GetXaxis()->FindBin(50);
        int biny = resp_corr->GetYaxis()->FindBin(sumet / GeV);
        if (resp_corr->GetYaxis()->GetXmax() < sumet / GeV)
            biny = resp_corr->GetNbinsY();
        // if(400. < sumet/GeV)
        // biny=resp_corr->GetYaxis()->FindBin(400);
        double bias = resp_corr->GetBinContent(binx, biny) * GeV;
        if (SherpaCalib > 10)
            bias += resp_corr_iter1->GetBinContent(binx, biny) * GeV;

        // get upar_data
        binx = upar_set_pt_data->GetXaxis()->FindBin(sumet / GeV);
        if (upar_set_pt_data->GetXaxis()->GetXmax() < sumet / GeV)
            binx = upar_set_pt_data->GetNbinsX();
        // if(400.< sumet/GeV)
        // binx=upar_set_pt_data->GetXaxis()->FindBin(400.);
        biny = upar_set_pt_data->GetYaxis()->FindBin(tboson.Pt() / GeV);
        if (upar_set_pt_data->GetYaxis()->GetXmax() < tboson.Pt() / GeV)
            biny = upar_set_pt_data->GetNbinsY();
        // if(50.< boson.Pt()/GeV)
        // biny=upar_set_pt_data->GetYaxis()->FindBin(50.);
        double upar_data = upar_set_pt_data->GetBinContent(binx, biny) * GeV;
        if (SherpaCalib > 10)
            upar_data +=
                upar_set_pt_data_iter1->GetBinContent(binx, biny) * GeV;
        if (SYSVAR == "RESPONSE_SYS_UP") {
            double unc = upar_set_pt_data_sys->GetBinContent(binx, biny) * GeV;

            unc -= upar_data;
            upar_data += unc;
            // assume delta(bias_data - bias_MC) = delta( upar_data )

            // bias += unc;
        }

        // get resol
        double resol = 1.;
        double resol_bias = 1.;
        if (isMC && apply_resol) {
            if (!altresol) {
                binx = resol_corr->GetXaxis()->FindBin(tboson.Pt() / GeV);
                if (resol_corr->GetXaxis()->GetXmax() < tboson.Pt() / GeV)
                    binx = resol_corr->GetNbinsX();
                biny = resol_corr->GetYaxis()->FindBin(sumet / GeV);
                if (resol_corr->GetYaxis()->GetXmax() < sumet / GeV)
                    biny = resol_corr->GetNbinsY();
                resol = resol_corr->GetBinContent(binx, biny);
                if (SherpaCalib > 10)
                    resol *= resol_corr_iter1->GetBinContent(binx, biny);
                // bias resolution
                if (resol_corr_bias != NULL) {
                    binx =
                        resol_corr_bias->GetXaxis()->FindBin(tboson.Pt() / GeV);
                    if (resol_corr_bias->GetXaxis()->GetXmax() <
                        tboson.Pt() / GeV)
                        binx = resol_corr_bias->GetNbinsX();
                    biny = resol_corr_bias->GetYaxis()->FindBin(sumet / GeV);
                    if (resol_corr_bias->GetYaxis()->GetXmax() < sumet / GeV)
                        biny = resol_corr_bias->GetNbinsY();
                    resol_bias = resol_corr_bias->GetBinContent(binx, biny);
                    if (SherpaCalib > 10)
                        resol_bias *=
                            resol_corr_bias_iter1->GetBinContent(binx, biny);
                }
            } else {
                int histnumber = ((int)(sumet / GeV)) / step;
                if ((unsigned)histnumber >= resol_corr_1d.size())
                    histnumber = resol_corr_1d.size() - 1;
                if (histnumber < 0)
                    histnumber = 0;
                binx = resol_corr_1d[histnumber]->GetXaxis()->FindBin(
                    tboson.Pt() / GeV);
                if (resol_corr_1d[histnumber]->GetXaxis()->GetXmax() <
                    tboson.Pt() / GeV)
                    binx = resol_corr_1d[histnumber]->GetNbinsX();
                resol = resol_corr_1d[histnumber]->GetBinContent(binx);
            }
            if (resol < 1.e-4)
                resol = 1.;
            if (resol_bias < 1.e-4)
                resol_bias = 1.;
        }

        TVector2 c_upfoT = TVector2(upfo.Px(), upfo.Py());
        TVector2 c_bosonT = TVector2(tboson.Px(), tboson.Py());
        TVector2 c_proj = c_upfoT.Proj(c_bosonT);

        // upfoT = upfoT.Rotate(-bosonT.Phi() );
        // eq. 12 of
        // https://cds.cern.ch/record/2013274/files/ATL-COM-PHYS-2015-344.pdf
        double factor = c_proj.Mod() - upar_data;
        if (c_proj * c_bosonT < 0.)
            factor = -1. * (c_proj.Mod() + upar_data);

        // double factor = proj.Mod() ;
        // if( proj*bosonT < 0.)factor = -1.* proj.Mod() ;

        // factor = -1.* (proj.Mod() + upar_data);
        // if( proj*bosonT < 0. )factor = -factor;
        // double newUpar = upar_data + bias + factor * resol;

        // Raimund's correction
        double newUpar = upar_data + bias * resol + factor * resol;
        // if(m_sqrts ==13)
        newUpar = upar_data + bias * resol_bias + factor * resol_bias;

        // double newUpar = (factor * resol) + bias ;
        double newPhi = c_proj.Phi();
        if (newUpar * (c_proj * c_bosonT) < 0) {
            /*
               std::cout<< "new upar negatove !!, bosonT*proj is = " <<
               proj*bosonT <<std::endl; std::cout<< "new upar negatove resol =
               = " << resol <<std::endl; std::cout<< "new upar negatove factor =
               = " << factor <<std::endl; std::cout<< "new upar   = " << newUpar
               <<std::endl;
               */
            newPhi = c_proj.Phi() - TMath::Pi();
        }
        if (isMC && (apply_calib || apply_resp))
            c_proj.SetMagPhi(fabs(newUpar), newPhi);

        TVector2 bosonperp = TVector2(tboson.Px(), tboson.Py());
        bosonperp = bosonperp.Rotate(TMath::Pi() / 2.);
        bosonperp /= bosonperp.Mod();
        TVector2 projPerp = c_upfoT.Proj(bosonperp);
        // std::cout << "  uperp module = " << projPerp.Mod() << "  uperp phi =
        // " << projPerp.Phi() ; eq.6 of the W mass paper arXiV:1701.07240
        if (isMC && (apply_calib || apply_resol))
            projPerp.SetMagPhi(projPerp.Mod() * resol, projPerp.Phi());
        upfo.SetPx((c_proj + projPerp).Px());
        upfo.SetPy((c_proj + projPerp).Py());

        // std::cout << "  uperp module = " << projPerp.Mod() << "  uperp phi =
        // " << projPerp.Phi() ; std::cout << "   uT_calibrated = " <<
        // upfo.Pt()/GeV << std::endl;

        //
        //
        //
        // apply SET weight
        // x : ptV, y : SET
        float weight_sys = 1.;
        binx = hweight->GetXaxis()->FindBin(tboson.Pt() / GeV);
        biny = hweight->GetYaxis()->FindBin(sumet / GeV);
        if (tboson.Pt() / GeV > hweight->GetXaxis()->GetXmax())
            binx = hweight->GetXaxis()->GetNbins();
        if (sumet / GeV > hweight->GetYaxis()->GetXmax())
            biny = hweight->GetYaxis()->GetNbins();
        if (isMC && (apply_calib || apply_set)) {
            float weight = hweight->GetBinContent(binx, biny);
            /*
          if(m_eventCount < 30 ){
            cout << "event number " <<m_eventCount << endl;
            cout << "weight taken by the tool =  " << weight << endl;
            cout << "gen pT = " << tboson.Pt()/GeV<< endl;
            cout << "setue = " << sumet/GeV<< endl;
            cout << "ut in = " << (*m_treeIn->u_pt)[m_recoilAlg]/GeV<< endl;
            cout << endl;
          }*/
            // systematic weight
            if (SYSVAR == "SET_SYS") {
                binx = hweightSys->GetXaxis()->FindBin(tboson.Pt() / GeV);
                biny = hweightSys->GetYaxis()->FindBin(sumet / GeV);
                if (tboson.Pt() / GeV > hweightSys->GetXaxis()->GetXmax())
                    binx = hweightSys->GetXaxis()->GetNbins();
                if (sumet / GeV > hweightSys->GetYaxis()->GetXmax())
                    biny = hweightSys->GetYaxis()->GetNbins();
                weight_sys = hweightSys->GetBinContent(binx, biny);
            }
            weight *= weight_sys;
            if (weight < 1e-5)
                weight = 1.;  // set lower limit to get reasonable weight
            else if (weight > 30)
                weight = 1.;  // set higher limit to get reasonable weight
            if (pt1D != 0) {
                float weight_1d = 1.;
                binx = hweight1D->GetXaxis()->FindBin(tboson.Pt() / GeV);
                if (tboson.Pt() / GeV > hweight1D->GetXaxis()->GetXmax())
                    binx = hweight1D->GetXaxis()->GetNbins();
                weight_1d = hweight1D->GetBinContent(binx);
                if (weight_1d < 1e-5)
                    weight_1d = 1.;  // set lower limit to get reasonable weight
                else if (weight_1d > 30)
                    weight_1d = 1.;  // set higher limit to get reasonable
                                     // weight
                weight *= weight_1d;
            }
            if (Sumet1D != 0) {
                TLorentzVector upfo_out;
                upfo_out.SetPtEtaPhiM((m_treeOut->ut_tlv).Pt(), 0.,
                                      (m_treeOut->ut_tlv).Phi(), 0.);
                float weight_1d = 1.;
                binx = hweight1DSumet->GetXaxis()->FindBin(upfo_out.Pt() / GeV);
                if (upfo_out.Pt() / GeV > hweight1DSumet->GetXaxis()->GetXmax())
                    binx = hweight1DSumet->GetXaxis()->GetNbins();
                biny = hweight1DSumet->GetYaxis()->FindBin(sumet / GeV);
                if (sumet / GeV > hweight1DSumet->GetYaxis()->GetXmax())
                    biny = hweight1DSumet->GetYaxis()->GetNbins();
                weight_1d = hweight1DSumet->GetBinContent(binx, biny);
                // smoothing
                if (hweight_smoothing != NULL)
                    if (upfo_out.Pt() / GeV <
                        hweight_smoothing->GetXaxis()->GetXmax()) {
                        binx = hweight_smoothing->GetXaxis()->FindBin(
                            upfo_out.Pt() / GeV);
                        weight_1d *= hweight_smoothing->GetBinContent(binx);
                    }

                // pT_ll vs pT_truth differences
                binx = hhh->GetXaxis()->FindBin(upfo.Pt() / GeV);
                if (upfo.Pt() / GeV > hhh->GetXaxis()->GetXmax())
                    binx = hhh->GetXaxis()->GetNbins();
                binx = hhh->GetXaxis()->FindBin(upfo.Pt() / GeV);
                weight_1d *= hhh->GetBinContent(binx);

                if (weight_1d < 1e-5)
                    weight_1d = 1.;  // set lower limit to get reasonable weight
                else if (weight_1d > 30)
                    weight_1d = 1.;  // set higher limit to get reasonable
                                     // weight
                weight *= weight_1d;
            }
            recoWeight *= weight;
            /*
          if(m_eventCount < 30 ){
            cout << "event number " <<m_eventCount << endl;
            cout << "total final weight =  " << recoWeight << endl;
            cout << endl;
          }*/

        }  // end if apply_set
    }      // end if MC
    upfo.SetPtEtaPhiM((m_treeOut->ut_tlv).Pt(), 0., (m_treeOut->ut_tlv).Phi(),
                      0.);

    TVector2 upfoT = TVector2(upfo.Px(), upfo.Py());
    TVector2 bosonT = TVector2(boson.Px(), boson.Py());
    TVector2 tbosonT = TVector2(tboson.Px(), tboson.Py());

    TVector2 bosonperp = TVector2(boson.Px(), boson.Py());
    bosonperp = bosonperp.Rotate(TMath::Pi() / 2.);
    bosonperp /= bosonperp.Mod();

    TVector2 tbosonperp = TVector2(tboson.Px(), tboson.Py());
    tbosonperp = tbosonperp.Rotate(TMath::Pi() / 2.);
    tbosonperp /= tbosonperp.Mod();

    double upfo_par_t = (upfoT * tbosonT) / tbosonT.Mod();
    double upfo_perp_t = (upfoT * tbosonperp);
    double upfo_par = (upfoT * bosonT) / bosonT.Mod();
    double upfo_perp = (upfoT * bosonperp);

    double bias_pfo_t = -1. * (upfo_par_t + tbosonT.Mod());
    double bias_pfo = -1. * (upfo_par + bosonT.Mod());
    // double upar_corr = upfo_par * fabs ( cal_upar->Eval(sumet/GeV) *
    // cal_upar_iter->Eval(sumet/GeV));
    double upar_corr = upfo_par;
    double pTcorr = bosonT.Mod();
    double bias_pfo_scaled = bias_pfo;
    if (doCalUpar) {
        if (sumet / GeV > 0.01) {
            if (!isMC) {
                pTcorr *= (1. / cal_upar->Eval(sumet / GeV));
                upar_corr *= (cal_upar->Eval(sumet / GeV));
            } else {
                pTcorr *= (1. / cal_upar_MC->Eval(sumet / GeV));
                upar_corr *= (cal_upar_MC->Eval(sumet / GeV));
            }
            bias_pfo_scaled = -1. * (upfo_par + pTcorr);
            bias_pfo = bias_pfo_scaled;
        }
    } else if (doCalPtUpar) {
        if (bosonT.Mod() > 0.01) {
            if (!isMC) {
                pTcorr *= (1. / calpt_upar->Eval(bosonT.Mod() / GeV));
                upar_corr *= (calpt_upar->Eval(bosonT.Mod() / GeV));
            } else {
                pTcorr *= (1. / calpt_upar_MC->Eval(bosonT.Mod() / GeV));
                upar_corr *= (calpt_upar_MC->Eval(bosonT.Mod() / GeV));
            }
        }
        // double bias_pfo_scaled = -1. *( upar_corr + bosonT.Mod());
        bias_pfo_scaled = -1. * (upfo_par + pTcorr);
        bias_pfo = bias_pfo_scaled;
    }
    float alphaUpar = 1.;
    TLorentzVector met = upfo;
    if (Wselection)
        met += recoLeptons.at(0);
    if (Zselection)
        met += recoLeptons.at(0) + recoLeptons.at(1);
    met = -1 * met;

    // if(Zselection)
    // cout << "lep1_eta = "<< recoLeptons.at(0).Eta() <<"  lep2_eta = "
    // <<recoLeptons.at(1).Eta() <<"  ut = " <<upfo.Pt() << "  uperp = " <<
    // upfo_perp << endl;

    float dPhiUtPt = TVector2::Phi_mpi_pi(tboson.DeltaPhi(upfo) + TMath::Pi());

    h_mu->Fill(mu, recoWeight);
    // std::cout << "sumet = " <<sumet/GeV << std::endl;
    // std::cout << "weight = " <<recoWeight << std::endl;
    h_Sumet->Fill(sumet / GeV, recoWeight);
    h_ptvtrue->Fill(tboson.Pt() / GeV, recoWeight);
    h_ptv->Fill(boson.Pt() / GeV, recoWeight);
    h_upar->Fill(upfo_par_t / GeV, recoWeight);
    h_uperp->Fill(upfo_perp_t / GeV, recoWeight);
    h_upar_rec->Fill(upfo_par / GeV, recoWeight);
    h_uperp_rec->Fill(upfo_perp / GeV, recoWeight);
    h_ut->Fill(upfo.Pt() / GeV, recoWeight);
    h_utphi->Fill(upfo.Phi(), recoWeight);
    h_met->Fill(met.Pt() / GeV, recoWeight);
    h_metphi->Fill(met.Phi(), recoWeight);

    h_uperp_pfo_vs_set->Fill(upfo_perp / GeV, sumet / GeV, recoWeight);
    h_upar_pfo_vs_set->Fill(upfo_par / GeV, sumet / GeV, recoWeight);
    h_set_vs_ptvtrue->Fill(sumet / GeV, tboson.Pt() / GeV, recoWeight);
    h_set_vs_ptv->Fill(sumet / GeV, boson.Pt() / GeV, recoWeight);
    h_bias_vs_ptvtrue->Fill(bias_pfo_t / GeV, tboson.Pt() / GeV, recoWeight);
    h_bias_vs_ptv->Fill(bias_pfo / GeV, boson.Pt() / GeV, recoWeight);

    h_bias_vs_set->Fill(bias_pfo / GeV, sumet / GeV, recoWeight);
    h_bias_scaled_vs_set->Fill(bias_pfo_scaled / GeV, sumet / GeV, recoWeight);

    h_set_vs_ut->Fill(sumet / GeV, upfo.Pt() / GeV, recoWeight);

    p_ux_phi->Fill(recoLeptons.at(0).Phi(), upfoT.Px() / GeV, recoWeight);
    p_uy_phi->Fill(recoLeptons.at(0).Phi(), upfoT.Py() / GeV, recoWeight);

    p_ux_set->Fill(sumet / GeV, upfoT.Px() / GeV, recoWeight);
    p_uy_set->Fill(sumet / GeV, upfoT.Py() / GeV, recoWeight);

    p_uperp_vs_set_vs_ptvtrue->Fill(sumet / GeV, tboson.Pt() / GeV,
                                    upfo_perp_t / GeV, recoWeight);
    p_upar_vs_set_vs_ptvtrue->Fill(sumet / GeV, tboson.Pt() / GeV,
                                   upfo_par_t / GeV, recoWeight);
    p_uperp_vs_set_vs_ptv->Fill(sumet / GeV, boson.Pt() / GeV, upfo_perp / GeV,
                                recoWeight);
    p_upar_vs_set_vs_ptv->Fill(sumet / GeV, boson.Pt() / GeV, upfo_par / GeV,
                               recoWeight);
    p_upar_vs_set_vs_ptv_highpt->Fill(sumet / GeV, boson.Pt() / GeV,
                                      upfo_par / GeV, recoWeight);
    p_upar_vs_y_vs_ptv_highpt->Fill(fabs(boson.Rapidity()), boson.Pt() / GeV,
                                    upfo_par / GeV, recoWeight);

    respcorr_vs_set_vs_ptv->Fill(-1. * bias_pfo / GeV, sumet / GeV,
                                 boson.Pt() / GeV, recoWeight);
    resolcorr_vs_set_vs_ptv->Fill(upfo_perp / GeV, sumet / GeV,
                                  boson.Pt() / GeV, recoWeight);

    respcorr_vs_y_vs_ptv->Fill(-1. * bias_pfo / GeV, fabs(boson.Rapidity()),
                               boson.Pt() / GeV, recoWeight);
    resolcorr_vs_y_vs_ptv->Fill(upfo_perp / GeV, fabs(boson.Rapidity()),
                                boson.Pt() / GeV, recoWeight);

    respcorr_vs_set_vs_ptvtrue->Fill(-1. * bias_pfo_t / GeV, sumet / GeV,
                                     tboson.Pt() / GeV, recoWeight);
    resolcorr_vs_set_vs_ptvtrue->Fill(upfo_perp_t / GeV, sumet / GeV,
                                      tboson.Pt() / GeV, recoWeight);
    ut_vs_set_vs_ptvtrue->Fill(upfo.Pt() / GeV, sumet / GeV, tboson.Pt() / GeV,
                               recoWeight);
    p_ptOverUpar_set->Fill(sumet / GeV, boson.Pt() / upfo_par, recoWeight);
    p_ptOverUparCorr_set->Fill(sumet / GeV, boson.Pt() / upar_corr, recoWeight);
    h_ptOverUparCorr_set->Fill(boson.Pt() / upar_corr, sumet / GeV, recoWeight);
    h_biasOverPt_pttruth->Fill(-1. * bias_pfo_t / tboson.Pt(),
                               tboson.Pt() / GeV, recoWeight);
    p_biasOverPt_pttruth->Fill(tboson.Pt() / GeV,
                               -1. * bias_pfo_t / tboson.Pt(), recoWeight);
    h_DphiUtPt_pttruth->Fill(dPhiUtPt, tboson.Pt() / GeV, recoWeight);
    p_DphiUtPt_pttruth->Fill(tboson.Pt() / GeV, dPhiUtPt, recoWeight);
    h_CosDphiUtPt_pttruth->Fill(TMath::Cos(dPhiUtPt), tboson.Pt() / GeV,
                                recoWeight);
    p_CosDphiUtPt_pttruth->Fill(tboson.Pt() / GeV, TMath::Cos(dPhiUtPt),
                                recoWeight);
    p_UparOverPtCosDphi_pttruth->Fill(
        tboson.Pt() / GeV, upfo_par_t / (TMath::Cos(dPhiUtPt) * tboson.Pt()),
        recoWeight);
    h_utOverPt_pttruth->Fill(upfo.Pt() / tboson.Pt(), tboson.Pt() / GeV,
                             recoWeight);
    h_utMinusPt_pttruth->Fill((upfo.Pt() - tboson.Pt()) / GeV,
                              tboson.Pt() / GeV, recoWeight);
    p_utOverPt_pttruth->Fill(tboson.Pt() / GeV, upfo.Pt() / tboson.Pt(),
                             recoWeight);

    h_alphaUpar_set->Fill(alphaUpar, sumet / GeV, recoWeight);

    int AbsYSlice = (int)floor(fabs(boson.Rapidity()) * 10) / 2;
    int AbsEtaLSlice = (int)floor(fabs(recoLeptons.at(0).Eta()) * 10) / 2;

    h_SumetUE_vs_pT_Yslice[AbsYSlice]->Fill(sumet / GeV, boson.Pt() / GeV,
                                            recoWeight);
    h_SumetUE_vs_pT_etaLslice[AbsEtaLSlice]->Fill(sumet / GeV, boson.Pt() / GeV,
                                                  recoWeight);

    return true;
}

bool RecoilCalibHistos::Initialize() {
    std::cout << "*************INIITLIZING RECOILCALIBHISTOS *************"
              << std::endl;
    // if(sqrts == 5)
    // fSET = new
    // TFile("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/2018_v00/HRcalib_Z_5TeV.root");
    string filepath = getenv("WZDIR");
    filepath += "/Utils/list_data.txt";
    m_mcpar_rch = new ParamsMC(filepath);
    m_McGen_rch =
        m_mcpar_rch->getGeneratorTypeByMCID(m_treeIn->mcChannelNumber);
    m_recoilAlg = m_config->getStringParam("RECOILALG", "el_loose_pfoEM");

    TString suff = "";
    if (SherpaCalib == 1 || SherpaCalib == 11)
        suff = "HadSysWp";
    else if (SherpaCalib == 2 || SherpaCalib == 22)
        suff = "HadSysWm";

    fSET = new TFile(hrcalibfile.c_str());

    if (SherpaCalib > 10) {
        fHad_iter1 = new TFile(hrcalibfile_iter1.c_str());
        resol_corr_iter1 = (TH2F*)fHad_iter1->Get("resol_corr" + suff);
        resol_corr_bias_iter1 =
            (TH2F*)fHad_iter1->Get("resol_corr_bias" + suff);
        upar_set_pt_data_iter1 =
            (TProfile2D*)fHad_iter1->Get("upar_set_pt_data" + suff);
        resp_corr_iter1 = (TH2F*)fHad_iter1->Get("resp_corr" + suff);
    }
    // fSET = new
    // TFile("/afs/cern.ch/user/f/fballi/workspace/plotting/HistMaker/Processing/UserAnalysis/insituZ_full_13.root");
    // fSET = new
    // TFile("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/2018_v00/HRcalib_Z_13TeV.root");
    if (fSET == NULL) {
        std::cout
            << "wrong recoil calibration to recoilCalibHistos tool, exiting "
            << std::endl;
        exit(24);
    }
    std::cout << "Opened file " << fSET->GetName() << " for calibration"
              << std::endl;
    hweight = (TH2F*)fSET->Get("hweightZ");
    if (doZ2D || pt1D != 0 || Sumet1D != 0)
        hweight = (TH2F*)fSET->Get("hweightZNo1D");
    if (pt1D == 1) {
        hweight1D = (TH1F*)fSET->Get("hweightWpmunu1D");
        hweightSys = (TH1F*)fSET->Get("hweightClosureSysWp");
    }
    if (pt1D == 2) {
        hweight1D = (TH1F*)fSET->Get("hweightWmmunu1D");
        hweightSys = (TH1F*)fSET->Get("hweightClosureSysWm");
    }
    if (pt1D == 3) {
        hweight1D = (TH1F*)fSET->Get("hweightZmumu1D");
        hweightSys = (TH1F*)fSET->Get("hweightClosureSysZ");
    }
    if (pt1D == 4)
        hweight1D = (TH1F*)fSET->Get("hweightWpenu1D");
    if (pt1D == 5)
        hweight1D = (TH1F*)fSET->Get("hweightWmenu1D");
    if (pt1D == 6)
        hweight1D = (TH1F*)fSET->Get("hweightZee1D");

    if (Sumet1D == 1)
        hweight_smoothing = (TH1D*)fSET->Get("smoothUt_wp");
    if (Sumet1D == 2)
        hweight_smoothing = (TH1D*)fSET->Get("smoothUt_wm");

    if (Sumet1D == 1)
        hweight1DSumet = (TH2F*)fSET->Get("h_SETWEIGHTUT_wp");
    if (Sumet1D == 2)
        hweight1DSumet = (TH2F*)fSET->Get("h_SETWEIGHTUT_wm");

    hhh = (TH1D*)fSET->Get("Corr_pTll_pTTruth");

    if (SherpaCalib != 0)
        hweight = (TH2F*)fSET->Get("hweight" + suff);
    uxcorr = (TF1*)fSET->Get("uxcorr" + suff);
    uycorr = (TF1*)fSET->Get("uycorr" + suff);
    resp_corr = (TH2F*)fSET->Get("resp_corr" + suff);
    if (SYSVAR == "RESPONSE_SYS_UP")
        upar_set_pt_data_sys = (TProfile2D*)fSET->Get("upar_set_pt_data_sys");
    upar_set_pt_data = (TProfile2D*)fSET->Get("upar_set_pt_data" + suff);
    altresol = false;
    resol_corr = (TH2F*)fSET->Get("resol_corr" + suff);
    resol_corr_bias = (TH2F*)fSET->Get("resol_corr_bias" + suff);
    if (resol_corr == NULL) {
        altresol = true;
        step = 20;
        TH1F* h0test = (TH1F*)fSET->Get("corrResol_SET_0_20_GeV");
        if (h0test == NULL)
            step = 10;
        for (unsigned int i = 0; i < 33; i++) {
            TString hn(
                Form("corrResol_SET_%d_%d_GeV", i * step, (i + 1) * step));
            TH1F* htest = (TH1F*)fSET->Get(hn.Data());
            if (htest != NULL)
                resol_corr_1d.push_back((TH1F*)fSET->Get(hn.Data()));
        }
    }
    std::cout << "size of resolution histos " << resol_corr_1d.size()
              << std::endl;
    TH1::SetDefaultSumw2(kTRUE);

    unsigned int ical = 0;
    while (whichCalib) {
        if (ical == 3)
            apply_set = (bool)(whichCalib % 10);
        if (ical == 2)
            apply_resol = (bool)(whichCalib % 10);
        if (ical == 1)
            apply_resp = (bool)(whichCalib % 10);
        if (ical == 0)
            apply_phi = (bool)(whichCalib % 10);
        whichCalib /= 10;
        ical++;
    }
    std::cout << "***** Recoil calib histos : Applying : *******" << std::endl;
    std::cout << "SET reweighting = " << apply_set << std::endl;
    std::cout << "Phi in-situ = " << apply_phi << std::endl;
    std::cout << "Resolution in-situ = " << apply_resol << std::endl;
    std::cout << "Response in-situ = " << apply_resp << std::endl;

    /*cal_upar = new TF1("cal_upar","[0] + [1]*x",-2000.,2000.) ;
      cal_upar_iter = new TF1("cal_upar_iter","[0] + [1]*x +
      [2]*x*x",-2000.,2000.) ; std::size_t found=hrcalibfile.find("5"); if
      (found!=std::string::npos){ cal_upar->SetParameters(-1.27471, 0.00123358);
      cal_upar_iter->SetParameters(-2.92001, 0.000537484, -2.68458e-05);
      }*/
    cal_upar =
        new TF1("cal_upar", "[0]*TMath::Log(x) + [1] + [2]/TMath::Log(x+1)",
                0.01, 2000.);
    cal_upar_MC =
        new TF1("cal_upar_MC", "[0]*TMath::Log(x) + [1] + [2]/TMath::Log(x+1)",
                0.01, 2000.);
    calpt_upar =
        new TF1("calpt_upar", "[0]*TMath::Log(x) + [1] + [2]/TMath::Log(x+1)",
                0.01, 2000.);
    calpt_upar_MC =
        new TF1("calpt_upar_MC",
                "[0]*TMath::Log(x) + [1] + [2]/TMath::Log(x+1)", 0.01, 2000.);
    cal_upar_iter =
        new TF1("cal_upar_iter", "[0] + [1]*x + [2]*x*x", -2000., 2000.);
    std::size_t found = hrcalibfile.find("5TeV");
    if (found != std::string::npos) {
        m_sqrts = 5;
        cal_upar->SetParameters(-2.45720e-02, 1.24388e+00, 1.11033e+00);
        calpt_upar->SetParameters(-3.05674e-02, 7.64212e-01, 2.30719e+00);
        cal_upar_MC->SetParameters(-5.24840e-02, 1.44400e+00, 5.14854e-01);
        calpt_upar_MC->SetParameters(-1.12701e-01, 1.27779e+00, 1.31951e+00);
        cal_upar_iter->SetParameters(-2.92001, 0.000537484, -2.68458e-05);
    }
    /*
       found=hrcalibfile.find("13");
       if (found!=std::string::npos){
       cal_upar->SetParameters(-1.18539, 0.000503969);
       cal_upar_iter->SetParameters(-2.03708, 0.00159564, -8.23412e-05);
       }
       */
    found = hrcalibfile.find("13TeV");
    if (found != std::string::npos) {
        m_sqrts = 13;
        cal_upar->SetParameters(-7.38210e-02, 1.55684e+00, 6.89422e-01);
        calpt_upar->SetParameters(-1.30798e-01, 1.47100e+00, 1.08369e+00);
        cal_upar_MC->SetParameters(-5.50393e-02, 1.46921e+00, 4.75524e-01);
        calpt_upar_MC->SetParameters(-5.28941e-02, 1.00936e+00, 1.58374e+00);
        cal_upar_iter->SetParameters(-2.03708, 0.00159564, -8.23412e-05);
    }
    std::cout << "param 0 = " << cal_upar->GetParameter(0)
              << ", param 1 = " << cal_upar->GetParameter(1) << std::endl;
    std::cout << "param 0 = " << cal_upar_iter->GetParameter(0)
              << ", param 1 = " << cal_upar_iter->GetParameter(1)
              << ", param 2 = " << cal_upar_iter->GetParameter(2) << std::endl;

    f_mykola = new TF1("f_mykola", "pol4", -10000, 35000);
    // for(unsigned int i =0; i < 5; i++)
    for (unsigned int i = 0; i < 4; i++)
        f_mykola->SetParameter(i, fitParamsmSET_Data[i]);

    h_ptvtrue_orig = new TH1F("h_ptvtrue_orig",
                              ";p_{T}^{V, true} [GeV];Entries", 200, 0., 200.);
    h_ptvtrue_w = new TH1F("h_ptvtrue_w", ";p_{T}^{V, true} [GeV];Entries", 200,
                           0., 200.);
    h_ptvtrue_setue_orig =
        new TH2F("h_ptvtrue_setue_orig",
                 ";p_{T}^{V, true} [GeV];#sum E_{T}^{PFO} [GeV];Entries", 200,
                 0., 200., 2000, -2000., 2000.);
    h_ptvtrue_setue_orig_fid =
        new TH2F("h_ptvtrue_setue_orig_fid",
                 ";p_{T}^{V, true} [GeV];#sum E_{T}^{PFO} [GeV];Entries", 200,
                 0., 200., 2000, -2000., 2000.);
    h_ptvtrue_setue_w =
        new TH2F("h_ptvtrue_setue_w",
                 ";p_{T}^{V, true} [GeV];#sum E_{T}^{PFO} [GeV];Entries", 200,
                 0., 200., 2000, -2000., 2000.);

    h_mu = new TH1F("h_mu", ";#LT#mu#GT;Events", 50, 0, 50);
    h_Sumet = new TH1F("h_Sumet", ";#sum E_{T}^{PFO} [GeV];Entries", 2000,
                       -2000., 2000.);
    h_ptvtrue =
        new TH1F("h_ptvtrue", ";p_{T}^{V, true} [GeV];Entries", 200, 0., 200.);
    h_ptv = new TH1F("h_ptv", ";p_{T}^{V, reco} [GeV];Entries", 200, 0., 200.);
    h_upar = new TH1F("h_upar", ";u_{par}^{V, true} [GeV];Entries", 400, -200.,
                      200.);
    h_uperp = new TH1F("h_uperp", ";u_{perp}^{V, true} [GeV];Entries", 400,
                       -200., 200.);
    h_upar_rec = new TH1F("h_upar_rec", ";u_{par}^{V, rec} [GeV];Entries", 400,
                          -200., 200.);
    h_uperp_rec = new TH1F("h_uperp_rec", ";u_{perp}^{V, rec}  [GeV];Entries",
                           400, -200., 200.);
    h_ut = new TH1F("h_ut", ";u_{T} [GeV];Entries", 200, 0., 200.);
    h_met = new TH1F("h_met", ";E_{T}^{miss} [GeV];Entries", 200, 0., 200.);
    h_utphi = new TH1F("h_utphi", ";#phi(u_{T});Entries", 100, -5., 5.);
    h_metphi =
        new TH1F("h_metphi", ";#phi(E_{T}^{miss});Entries", 100, -5., 5.);

    h_uperp_pfo_vs_set =
        new TH2F("h_uperp_pfo_vs_set",
                 ";u_{perp}^{V, reco} [GeV];#sum E_{T}^{PFO} [GeV]", 400, -200.,
                 200., 2000, -2000., 2000.);
    h_upar_pfo_vs_set = new TH2F(
        "h_upar_pfo_vs_set", ";u_{par}^{V, reco} [GeV];#sum E_{T}^{PFO} [GeV]",
        400, -200., 200., 2000, -2000., 2000.);
    h_set_vs_ptv = new TH2F("h_set_vs_ptv",
                            ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} [GeV]",
                            2000, -2000., 2000., 200, 0., 200.);
    h_set_vs_ptvtrue = new TH2F("h_set_vs_ptvtrue",
                                ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, true} [GeV]",
                                2000, -2000., 2000., 200, 0., 200.);
    h_bias_vs_ptv =
        new TH2F("h_bias_vs_ptv", ";bias [GeV];p_{T}^{V, reco} [GeV]", 200,
                 -100., 100., 200, 0., 200.);
    h_bias_vs_ptvtrue =
        new TH2F("h_bias_vs_ptvtrue", ";bias [GeV];p_{T}^{V, true} [GeV]", 200,
                 -100., 100., 200, 0., 200.);

    h_bias_vs_set =
        new TH2F("h_bias_vs_set", ";bias [GeV];#sum E_{T}^{PFO} [GeV]", 200,
                 -100., 100., 2000, -2000., 2000.);
    h_bias_scaled_vs_set = new TH2F("h_bias_scaled_vs_set",
                                    ";bias scaled [GeV];#sum E_{T}^{PFO} [GeV]",
                                    200, -100., 100., 2000, -2000., 2000.);

    h_set_vs_ut = new TH2F("h_set_vs_ut", ";#sum E_{T}^{PFO} [GeV];u_{T} [GeV]",
                           2000, -2000., 2000., 200, 0., 200.);

    p_ux_phi =
        new TProfile("p_ux_phi", ";#phi^{lepton};u_{x} [GeV]", 100, -5., 5.);
    p_uy_phi =
        new TProfile("p_uy_phi", ";#phi^{lepton};u_{y} [GeV]", 100, -5., 5.);
    p_ux_set = new TProfile("p_ux_set", ";#sum E_{T}^{PFO} [GeV];u_{x} [GeV]",
                            2000, -2000., 2000.);
    p_uy_set = new TProfile("p_uy_set", ";#sum E_{T}^{PFO} [GeV];u_{y} [GeV]",
                            2000, -2000., 2000.);

    p_ptOverUpar_set =
        new TProfile("p_ptOverUpar_set",
                     ";#sum E_{T}^{PFO} [GeV];#frac{p_{T}^{ll}}{u_{#parallel}}",
                     2000, -2000., 2000.);
    p_ptOverUparCorr_set =
        new TProfile("p_ptOverUparCorr_set",
                     ";#sum E_{T}^{PFO} [GeV];#frac{p_{T}^{ll}}{u_{#parallel}}",
                     2000, -2000., 2000.);
    h_ptOverUparCorr_set = new TH2F("h_ptOverUparCorr_set",
                                    ";pT/u_{#parallel};#sum E_{T}^{PFO} [GeV]",
                                    400, -3, 1, 1000, -2000., 2000.);
    h_biasOverPt_pttruth = new TH2F("h_biasOverPt_pttruth",
                                    ";bias/p_{T}^{truth};p_{T}^{truth} [GeV]",
                                    200, -10, 10, 200, 0., 200.);
    p_biasOverPt_pttruth =
        new TProfile("p_biasOverPt_pttruth",
                     ";p_{T}^{truth} [GeV];bias/p_{T}^{truth}", 200, 0., 200.);
    h_DphiUtPt_pttruth =
        new TH2F("h_DphiUtPt_pttruth", ";dPhi(u_{T}-p_{T});p_{T}^{truth} [GeV]",
                 1000, -5, 5, 200, 0., 200.);
    p_DphiUtPt_pttruth =
        new TProfile("p_DphiUtPt_pttruth",
                     ";p_{T}^{truth} [GeV];dPhi(u_{T}-p_{T})", 200, 0., 200.);
    h_CosDphiUtPt_pttruth = new TH2F(
        "h_CosDphiUtPt_pttruth", ";Cos dPhi(u_{T}-p_{T});p_{T}^{truth} [GeV]",
        200, -1, 1, 200, 0., 200.);
    p_CosDphiUtPt_pttruth = new TProfile(
        "p_CosDphiUtPt_pttruth", ";p_{T}^{truth} [GeV];Cos dPhi(u_{T}-p_{T})",
        200, 0., 200.);
    p_UparOverPtCosDphi_pttruth =
        new TProfile("p_UparOverPtCosDphi_pttruth",
                     ";p_{T}^{truth} [GeV];upar/(Cos dPhi(u_{T}-p_{T}) * pT)",
                     200, 0., 200.);
    h_utOverPt_pttruth = new TH2F("h_utOverPt_pttruth",
                                  ";u_{T}/p_{T}^{truth};p_{T}^{truth} [GeV]",
                                  500, 0, 50, 200, 0., 200.);
    p_utOverPt_pttruth = new TProfile(
        "p_utOverPt_pttruth", ";p_{T}^{truth} [GeV]; <u_{T}/p_{T}^{truth}>",
        200, 0., 200.);
    h_utMinusPt_pttruth = new TH2F(
        "h_utMinusPt_pttruth", ";u_{T}-p_{T}^{truth} [GeV];p_{T}^{truth} [GeV]",
        1000, -50, 50, 200, 0., 200.);

    h_alphaUpar_set = new TH2F("h_alphaUpar_set",
                               ";#alpha(u_{#parallel});#sum E_{T}^{PFO} [GeV]",
                               400, -3, 1, 1000, -2000., 2000.);

    p_uperp_vs_set_vs_ptvtrue =
        new TProfile2D("p_uperp_vs_set_vs_ptvtrue",
                       ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, true} "
                       "[GeV];u_{perp}^{V, true} [GeV]",
                       2000, -2000., 2000., 200, 0., 200.);
    p_upar_vs_set_vs_ptvtrue = new TProfile2D(
        "p_upar_vs_set_vs_ptvtrue",
        ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, true} [GeV];u_{par}^{V, true} [GeV]",
        2000, -2000., 2000., 200, 0., 200.);
    p_uperp_vs_set_vs_ptv =
        new TProfile2D("p_uperp_vs_set_vs_ptv",
                       ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} "
                       "[GeV];u_{perp}^{V, reco} [GeV]",
                       2000, -2000., 2000., 200, 0., 200.);
    p_upar_vs_set_vs_ptv = new TProfile2D(
        "p_upar_vs_set_vs_ptv",
        ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} [GeV];u_{par}^{V, reco} [GeV]",
        2000, -2000., 2000., 200, 0., 200.);

    Double_t xbins[97] = {
        0,   2,   4,   6,   8,   10,  12,  14,  16,  18,  20,  22,  24,  26,
        28,  30,  32,  34,  36,  38,  40,  42,  44,  46,  48,  50,  52,  54,
        56,  58,  60,  62,  64,  66,  68,  70,  72,  74,  76,  78,  80,  82,
        84,  86,  88,  90,  92,  94,  96,  98,  100, 105, 110, 115, 120, 125,
        130, 135, 140, 145, 150, 155, 160, 165, 170, 175, 180, 185, 190, 195,
        200, 210, 220, 230, 240, 250, 260, 270, 280, 290, 300, 320, 340, 360,
        380, 400, 420, 440, 460, 480, 500, 520, 540, 560, 580, 600, 1000};

    p_upar_vs_set_vs_ptv_highpt = new TProfile2D(
        "p_upar_vs_set_vs_ptv_highpt",
        ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} [GeV];u_{par}^{V, reco} [GeV]",
        25, 0, 2.5, 96, xbins);
    p_upar_vs_y_vs_ptv_highpt =
        new TProfile2D("p_upar_vs_y_vs_ptv_highpt",
                       ";|y|;p_{T}^{V, reco} [GeV];u_{par}^{V, reco} [GeV]", 25,
                       0, 2.5, 96, xbins);

    respcorr_vs_set_vs_ptv =
        new TH3F("respcorr_vs_set_vs_ptv",
                 ";bias [GeV];#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} [GeV]",
                 200, -100., 100., 2000, -2000., 2000., 200, 0., 200.);
    resolcorr_vs_set_vs_ptv =
        new TH3F("resolcorr_vs_set_vs_ptv",
                 ";uperp [GeV];#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} [GeV]",
                 200, -100., 100., 2000, -2000., 2000., 200, 0., 200.);

    respcorr_vs_y_vs_ptv = new TH3F(
        "respcorr_vs_y_vs_ptv", ";bias [GeV];|y|;p_{T}^{V, reco} [GeV]", 200,
        -100., 100., 25, 0, 2.5, 200, 0., 200.);
    resolcorr_vs_y_vs_ptv = new TH3F(
        "resolcorr_vs_y_vs_ptv", ";uperp [GeV];|y|;p_{T}^{V, reco} [GeV]", 200,
        -100., 100., 25, 0, 2.5, 200, 0., 200.);

    respcorr_vs_set_vs_ptvtrue =
        new TH3F("respcorr_vs_set_vs_ptvtrue",
                 ";bias [GeV];#sum E_{T}^{PFO} [GeV];p_{T}^{V, true} [GeV]",
                 200, -100., 100., 2000, -2000., 2000., 200, 0., 200.);
    ut_vs_set_vs_ptvtrue =
        new TH3F("ut_vs_set_vs_ptvtrue",
                 ";u_{T} [GeV];#sum E_{T}^{PFO} [GeV];p_{T}^{V, true} [GeV]",
                 200, 0., 200., 2000, -2000., 2000., 200, 0., 200.);
    resolcorr_vs_set_vs_ptvtrue =
        new TH3F("resolcorr_vs_set_vs_ptvtrue",
                 ";uperp [GeV];#sum E_{T}^{PFO} [GeV];p_{T}^{V, true} [GeV]",
                 200, -100., 100., 2000, -2000., 2000., 200, 0., 200.);

    // Initialize your own histos.

    for (unsigned int iy = 0; iy < 13; iy++) {
        TString ystring = TString(Form("%.1f_%.1f", iy * 0.2, (iy + 1) * 0.2));
        h_SumetUE_vs_pT_Yslice.push_back(
            new TH2F("h_SumetUE_vs_pT_Y_" + ystring,
                     ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} [GeV]", 2000,
                     -2000., 2000., 200, 0., 200.));
        h_SumetUE_vs_pT_etaLslice.push_back(
            new TH2F("h_SumetUE_vs_pT_etaL_" + ystring,
                     ";#sum E_{T}^{PFO} [GeV];p_{T}^{V, reco} [GeV]", 2000,
                     -2000., 2000., 200, 0., 200.));
    }

    return true;
}

bool RecoilCalibHistos::Finalize() {

    // Uncomment to create the folder that correspondto your algo and then wrtie
    // your own histos.
    TDirectory* dir = gFile->mkdir("RecoilCalibHistos");
    dir->cd();
    gDirectory->pwd();

    h_ptvtrue_orig->Scale(m_normFactor);
    h_ptvtrue_w->Scale(m_normFactor);
    h_ptvtrue_setue_orig->Scale(m_normFactor);
    h_ptvtrue_setue_orig_fid->Scale(m_normFactor);
    h_ptvtrue_setue_w->Scale(m_normFactor);

    h_mu->Scale(m_normFactor);
    h_Sumet->Scale(m_normFactor);
    h_ptvtrue->Scale(m_normFactor);
    h_ptv->Scale(m_normFactor);
    h_upar->Scale(m_normFactor);
    h_uperp->Scale(m_normFactor);
    h_upar_rec->Scale(m_normFactor);
    h_uperp_rec->Scale(m_normFactor);
    h_ut->Scale(m_normFactor);
    h_utphi->Scale(m_normFactor);
    h_met->Scale(m_normFactor);
    h_metphi->Scale(m_normFactor);
    h_uperp_pfo_vs_set->Scale(m_normFactor);
    h_upar_pfo_vs_set->Scale(m_normFactor);
    h_set_vs_ptvtrue->Scale(m_normFactor);
    h_set_vs_ptv->Scale(m_normFactor);
    h_bias_vs_ptvtrue->Scale(m_normFactor);
    h_bias_vs_ptv->Scale(m_normFactor);
    h_bias_vs_set->Scale(m_normFactor);
    h_bias_scaled_vs_set->Scale(m_normFactor);
    h_set_vs_ut->Scale(m_normFactor);
    /*
     * DO NOT SCALE TPROFILES!!!!!
     p_ux_phi->Scale(m_normFactor);
     p_uy_phi->Scale(m_normFactor);
     p_ux_set->Scale(m_normFactor);
     p_uy_set->Scale(m_normFactor);
     p_uperp_vs_set_vs_ptvtrue->Scale(m_normFactor);
     p_upar_vs_set_vs_ptvtrue->Scale(m_normFactor);
     p_uperp_vs_set_vs_ptv->Scale(m_normFactor);
     p_upar_vs_set_vs_ptv->Scale(m_normFactor);
     */
    respcorr_vs_set_vs_ptv->Scale(m_normFactor);
    resolcorr_vs_set_vs_ptv->Scale(m_normFactor);
    respcorr_vs_y_vs_ptv->Scale(m_normFactor);
    resolcorr_vs_y_vs_ptv->Scale(m_normFactor);
    respcorr_vs_set_vs_ptvtrue->Scale(m_normFactor);
    resolcorr_vs_set_vs_ptvtrue->Scale(m_normFactor);
    ut_vs_set_vs_ptvtrue->Scale(m_normFactor);
    // p_ptOverUpar_set->Scale(m_normFactor);
    // p_ptOverUparCorr_set->Scale(m_normFactor);
    h_ptOverUparCorr_set->Scale(m_normFactor);
    h_biasOverPt_pttruth->Scale(m_normFactor);
    h_DphiUtPt_pttruth->Scale(m_normFactor);
    h_CosDphiUtPt_pttruth->Scale(m_normFactor);
    h_alphaUpar_set->Scale(m_normFactor);
    h_utOverPt_pttruth->Scale(m_normFactor);
    h_utMinusPt_pttruth->Scale(m_normFactor);

    for (unsigned int iy = 0; iy < 13; iy++) {
        h_SumetUE_vs_pT_Yslice[iy]->Scale(m_normFactor);
        h_SumetUE_vs_pT_etaLslice[iy]->Scale(m_normFactor);
        h_SumetUE_vs_pT_Yslice[iy]->Write();
        h_SumetUE_vs_pT_etaLslice[iy]->Write();
        delete h_SumetUE_vs_pT_Yslice[iy];
        delete h_SumetUE_vs_pT_etaLslice[iy];
    }
    h_ptvtrue_orig->Write();
    h_ptvtrue_w->Write();
    h_ptvtrue_setue_orig->Write();
    h_ptvtrue_setue_orig_fid->Write();
    h_ptvtrue_setue_w->Write();

    h_mu->Write();
    h_Sumet->Write();
    h_ptvtrue->Write();
    h_ptv->Write();
    h_upar->Write();
    h_uperp->Write();
    h_upar_rec->Write();
    h_uperp_rec->Write();
    h_ut->Write();
    h_utphi->Write();
    h_met->Write();
    h_metphi->Write();
    h_uperp_pfo_vs_set->Write();
    h_upar_pfo_vs_set->Write();
    h_set_vs_ptvtrue->Write();
    h_set_vs_ptv->Write();
    h_bias_vs_ptvtrue->Write();
    h_bias_vs_ptv->Write();
    h_bias_vs_set->Write();
    h_bias_scaled_vs_set->Write();
    h_biasOverPt_pttruth->Write();
    p_biasOverPt_pttruth->Write();
    h_DphiUtPt_pttruth->Write();
    p_DphiUtPt_pttruth->Write();
    h_CosDphiUtPt_pttruth->Write();
    p_CosDphiUtPt_pttruth->Write();
    h_utOverPt_pttruth->Write();
    h_utMinusPt_pttruth->Write();
    p_utOverPt_pttruth->Write();
    h_set_vs_ut->Write();
    p_ux_phi->Write();
    p_uy_phi->Write();
    p_ux_set->Write();
    p_uy_set->Write();
    p_uperp_vs_set_vs_ptvtrue->Write();
    p_upar_vs_set_vs_ptvtrue->Write();
    p_uperp_vs_set_vs_ptv->Write();
    p_upar_vs_set_vs_ptv->Write();
    p_upar_vs_set_vs_ptv_highpt->Write();
    p_upar_vs_y_vs_ptv_highpt->Write();
    respcorr_vs_set_vs_ptv->Write();
    resolcorr_vs_set_vs_ptv->Write();
    respcorr_vs_y_vs_ptv->Write();
    resolcorr_vs_y_vs_ptv->Write();
    respcorr_vs_set_vs_ptvtrue->Write();
    resolcorr_vs_set_vs_ptvtrue->Write();
    ut_vs_set_vs_ptvtrue->Write();
    p_ptOverUpar_set->Write();
    p_ptOverUparCorr_set->Write();
    p_UparOverPtCosDphi_pttruth->Write();
    h_ptOverUparCorr_set->Write();
    h_alphaUpar_set->Write();

    delete h_ptvtrue_orig;
    delete h_ptvtrue_w;
    delete h_ptvtrue_setue_orig;
    delete h_ptvtrue_setue_orig_fid;
    delete h_ptvtrue_setue_w;

    delete h_mu;
    delete h_Sumet;
    delete h_ptvtrue;
    delete h_ptv;
    delete h_upar;
    delete h_uperp;
    delete h_upar_rec;
    delete h_uperp_rec;
    delete h_ut;
    delete h_utphi;
    delete h_met;
    delete h_metphi;
    delete h_uperp_pfo_vs_set;
    delete h_upar_pfo_vs_set;
    delete h_set_vs_ptvtrue;
    delete h_set_vs_ptv;
    delete h_bias_vs_ptvtrue;
    delete h_bias_vs_ptv;
    delete h_set_vs_ut;
    delete p_ux_phi;
    delete p_uy_phi;
    delete p_ux_set;
    delete p_uy_set;
    delete p_uperp_vs_set_vs_ptvtrue;
    delete p_upar_vs_set_vs_ptvtrue;
    delete p_uperp_vs_set_vs_ptv;
    delete p_upar_vs_set_vs_ptv;
    delete p_upar_vs_set_vs_ptv_highpt;
    delete p_upar_vs_y_vs_ptv_highpt;
    delete respcorr_vs_set_vs_ptv;
    delete resolcorr_vs_set_vs_ptv;
    delete respcorr_vs_y_vs_ptv;
    delete resolcorr_vs_y_vs_ptv;
    delete respcorr_vs_set_vs_ptvtrue;
    delete resolcorr_vs_set_vs_ptvtrue;
    delete ut_vs_set_vs_ptvtrue;
    delete p_ptOverUpar_set;
    delete p_ptOverUparCorr_set;
    delete h_ptOverUparCorr_set;
    delete h_biasOverPt_pttruth;
    delete p_biasOverPt_pttruth;
    delete h_DphiUtPt_pttruth;
    delete p_DphiUtPt_pttruth;
    delete h_CosDphiUtPt_pttruth;
    delete p_CosDphiUtPt_pttruth;
    delete h_alphaUpar_set;
    delete p_UparOverPtCosDphi_pttruth;
    delete h_utOverPt_pttruth;
    delete h_utMinusPt_pttruth;
    delete p_utOverPt_pttruth;

    fSET->Close();
    delete fSET;
    delete m_mcpar_rch;
    return true;
}

#endif
