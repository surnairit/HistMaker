#include "MultiJetModules.h"

int main() {
    MJmodules *test = new MJmodules();
    TFile *data_fr, *mc1_fr, *mc2_fr, *data_sr, *mc1_sr, *mc2_sr;
    TFile *data_cr1_1, *data_cr1_2, *data_cr1_3;
    TFile *mc1_cr1_1, *mc1_cr1_2, *mc1_cr1_3;
    TFile *mc2_cr1_1, *mc2_cr1_2, *mc2_cr1_3;
    TFile *data_cr2_1, *data_cr2_2, *data_cr2_3;
    TFile *mc1_cr2_1, *mc1_cr2_2, *mc1_cr2_3;
    TFile *mc2_cr2_1, *mc2_cr2_2, *mc2_cr2_3;

    data_sr = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/sig/ETA_0/iso0/Wep/data.root");
    data_fr = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/loose/ETA_0/iso0/Wep/data.root");
    mc1_sr = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/sig/ETA_0/iso0/Wep/W.root");
    mc2_sr = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/sig/ETA_0/iso0/Wep/Z.root");
    mc1_fr = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/loose/ETA_0/iso0/Wep/W.root");
    mc2_fr = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/loose/ETA_0/iso0/Wep/Z.root");

    data_cr1_1 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso0/Wep/data.root");
    data_cr1_2 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso1/Wep/data.root");
    data_cr1_3 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso2/Wep/data.root");
    mc1_cr1_1 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso0/Wep/W.root");
    mc2_cr1_1 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso0/Wep/Z.root");
    mc1_cr1_2 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso1/Wep/W.root");
    mc2_cr1_2 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso1/Wep/Z.root");
    mc1_cr1_3 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso2/Wep/W.root");
    mc2_cr1_3 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_1/ETA_0/iso2/Wep/Z.root");

    data_cr2_1 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso0/Wep/data.root");
    data_cr2_2 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso1/Wep/data.root");
    data_cr2_3 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso2/Wep/data.root");
    mc1_cr2_1 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso0/Wep/W.root");
    mc2_cr2_1 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso0/Wep/Z.root");
    mc1_cr2_2 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso1/Wep/W.root");
    mc2_cr2_2 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso1/Wep/Z.root");
    mc1_cr2_3 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso2/Wep/W.root");
    mc2_cr2_3 = TFile::Open(
        "/sps/atlas/t/txu/work/lowmu/WZanal/13TeV_lep25ptW3000/FullChain/scan/"
        "../Merge/CR_2/ETA_0/iso2/Wep/Z.root");

    TH1F *hdata_fr, *hmc1_fr, *hmc2_fr, *hdata_sr, *hmc1_sr, *hmc2_sr;
    TH1F *hdata_cr1_1, *hdata_cr1_2, *hdata_cr1_3, *hmc1_cr1_1, *hmc1_cr1_2,
        *hmc1_cr1_3, *hmc2_cr1_1, *hmc2_cr1_2, *hmc2_cr1_3;
    TH1F *hdata_cr2_1, *hdata_cr2_2, *hdata_cr2_3, *hmc1_cr2_1, *hmc1_cr2_2,
        *hmc1_cr2_3, *hmc2_cr2_1, *hmc2_cr2_2, *hmc2_cr2_3;

    hdata_fr = (TH1F *)data_fr->Get("hist/pfo_met");
    hmc1_fr = (TH1F *)mc1_fr->Get("hist/pfo_met");
    hmc2_fr = (TH1F *)mc2_fr->Get("hist/pfo_met");
    hdata_sr = (TH1F *)data_sr->Get("hist/pfo_met");
    hmc1_sr = (TH1F *)mc1_sr->Get("hist/pfo_met");
    hmc2_sr = (TH1F *)mc2_sr->Get("hist/pfo_met");

    hdata_cr1_1 = (TH1F *)data_cr1_1->Get("hist/pfo_met");
    hdata_cr1_2 = (TH1F *)data_cr1_2->Get("hist/pfo_met");
    hdata_cr1_3 = (TH1F *)data_cr1_3->Get("hist/pfo_met");
    hdata_cr2_1 = (TH1F *)data_cr2_1->Get("hist/pfo_met");
    hdata_cr2_2 = (TH1F *)data_cr2_2->Get("hist/pfo_met");
    hdata_cr2_3 = (TH1F *)data_cr2_3->Get("hist/pfo_met");

    hmc1_cr1_1 = (TH1F *)mc1_cr1_1->Get("hist/pfo_met");
    hmc1_cr1_2 = (TH1F *)mc1_cr1_2->Get("hist/pfo_met");
    hmc1_cr1_3 = (TH1F *)mc1_cr1_3->Get("hist/pfo_met");
    hmc2_cr1_1 = (TH1F *)mc2_cr1_1->Get("hist/pfo_met");
    hmc2_cr1_2 = (TH1F *)mc2_cr1_2->Get("hist/pfo_met");
    hmc2_cr1_3 = (TH1F *)mc2_cr1_3->Get("hist/pfo_met");
    hmc1_cr2_1 = (TH1F *)mc1_cr2_1->Get("hist/pfo_met");
    hmc1_cr2_2 = (TH1F *)mc1_cr2_2->Get("hist/pfo_met");
    hmc1_cr2_3 = (TH1F *)mc1_cr2_3->Get("hist/pfo_met");
    hmc2_cr2_1 = (TH1F *)mc2_cr2_1->Get("hist/pfo_met");
    hmc2_cr2_2 = (TH1F *)mc2_cr2_2->Get("hist/pfo_met");
    hmc2_cr2_3 = (TH1F *)mc2_cr2_3->Get("hist/pfo_met");

    std::vector<TH1F *> mc_fr, mc_sr, mc_cr1_1, mc_cr1_2, mc_cr1_3, mc_cr2_1,
        mc_cr2_2, mc_cr2_3;

    std::vector<std::string> name;
    name.push_back("Wenv");
    name.push_back("Z");
    mc_fr.push_back(hmc1_fr);
    mc_fr.push_back(hmc2_fr);
    mc_sr.push_back(hmc1_sr);
    mc_sr.push_back(hmc2_sr);

    mc_cr1_1.push_back(hmc1_cr1_1);
    mc_cr1_1.push_back(hmc2_cr1_1);
    mc_cr1_2.push_back(hmc1_cr1_2);
    mc_cr1_2.push_back(hmc2_cr1_2);
    mc_cr1_3.push_back(hmc1_cr1_3);
    mc_cr1_3.push_back(hmc2_cr1_3);
    mc_cr2_1.push_back(hmc1_cr2_1);
    mc_cr2_1.push_back(hmc2_cr2_1);
    mc_cr2_2.push_back(hmc1_cr2_2);
    mc_cr2_2.push_back(hmc2_cr2_2);
    mc_cr2_3.push_back(hmc1_cr2_3);
    mc_cr2_3.push_back(hmc2_cr2_3);

    test->InputData_FR(hdata_fr);
    test->InputMC_FR(mc_fr, name);
    test->InputData_SR(hdata_sr);
    test->InputMC_SR(mc_sr, name);
    test->MultiInputData_CR_loose(hdata_cr1_1);
    test->MultiInputData_CR_loose(hdata_cr1_2);
    test->MultiInputData_CR_loose(hdata_cr1_3);
    test->MultiInputMC_CR_loose(mc_cr1_1, name);
    test->MultiInputMC_CR_loose(mc_cr1_2, name);
    test->MultiInputMC_CR_loose(mc_cr1_3, name);
    test->MultiInputData_CR_tight(hdata_cr2_1);
    test->MultiInputData_CR_tight(hdata_cr2_2);
    test->MultiInputData_CR_tight(hdata_cr2_3);
    test->MultiInputMC_CR_tight(mc_cr2_1, name);
    test->MultiInputMC_CR_tight(mc_cr2_2, name);
    test->MultiInputMC_CR_tight(mc_cr2_3, name);

    std::cout << hdata_fr->Integral() << " " << mc_fr.at(0)->Integral() << " "
              << hdata_cr1_1->Integral() << " " << hdata_cr2_1->Integral()
              << " " << std::endl;

    std::vector<float> iso = {0.1, 0.2, 0.3, 0.4};
    test->InputIsolationVec_CR(iso);
    test->InputIsolation_FR(0, 0.1);
    test->InputFitValueRange(15., 50.);

    test->Process();
    return 0;
}
