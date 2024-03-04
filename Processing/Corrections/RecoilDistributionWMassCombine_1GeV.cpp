// Developed by Chen Wang
// If you have any problem
// please let me know!
// Email: chen.w@cern.ch
// 2020.08.04

#include <iostream>

#include "TFile.h"
#include "TH1.h"
#include "TH2.h"
#include "TMath.h"
#include "TRandom3.h"

using namespace std;

class D0RecoilGenerator {
   private:
    TFile *inputfile;
    TH2D *Phi_Map;
    TH2D *Recoil_Map[22];

    TH1D *temp_dPhi;
    TH1D *temp_Recoil;
    TH2D *temp_2D;

    const int dphibinnum = 22;
    const double dphibindiv[23] = {
        0 * TMath::Pi() / 64,  16 * TMath::Pi() / 64, 23 * TMath::Pi() / 64,
        30 * TMath::Pi() / 64, 35 * TMath::Pi() / 64, 40 * TMath::Pi() / 64,
        43 * TMath::Pi() / 64, 46 * TMath::Pi() / 64, 48 * TMath::Pi() / 64,
        50 * TMath::Pi() / 64, 52 * TMath::Pi() / 64, 53 * TMath::Pi() / 64,
        54 * TMath::Pi() / 64, 55 * TMath::Pi() / 64, 56 * TMath::Pi() / 64,
        57 * TMath::Pi() / 64, 58 * TMath::Pi() / 64, 59 * TMath::Pi() / 64,
        60 * TMath::Pi() / 64, 61 * TMath::Pi() / 64, 62 * TMath::Pi() / 64,
        63 * TMath::Pi() / 64, 64 * TMath::Pi() / 64};

    const int ptwbinnum = 19;
    const double ptwbindiv[20] = {0,  1,  2,  3,  4,     //
                                  5,  6,  7,  8,  9,     //
                                  10, 11, 12, 13, 14,    //
                                  15, 20, 30, 50, 100};  //

    TRandom3 *rnd;

   public:
    void GetRecoilVector(double ptw, double phi, double &recoil,
                         double &recoil_phi);
    TH1D *GetRecoilDistribution(TH1D *ptw_hist, const char *name);
    TH1D *GetDPhiDistribution(TH1D *ptw_hist, const char *name);
    TH2D *GetRecoilDPhi2DDistribution(TH1D *ptw_hist, const char *name);
    D0RecoilGenerator(const char *name);  // Config With input file name
    ~D0RecoilGenerator();

   private:
    bool CheckBinDiv(TH1D *ptw_hist);
    int GetDPhiBin(double ptw);
    int GetPtwBin(double ptw);
};

D0RecoilGenerator::D0RecoilGenerator(const char *name) {
    inputfile = new TFile(name);
    Phi_Map = nullptr;
    Phi_Map = (TH2D *)inputfile->Get("MapDeltaPhi");
    if (Phi_Map == nullptr) {
        cout << "Please use the correct input file! MapDeltaPhi not found!"
             << endl;
        return;
    }
    for (int i = 0; i < dphibinnum; i++) {
        char plotname[100];
        sprintf(plotname, "RecoilResponseMap_DeltaPhiBin%d", i);
        Recoil_Map[i] = nullptr;
        Recoil_Map[i] = (TH2D *)inputfile->Get(plotname);
        if (Recoil_Map[i] == nullptr) {
            cout << "Please use the correct input file! " << plotname
                 << " not found!" << endl;
            return;
        }
    }

    rnd = new TRandom3(0);
}

D0RecoilGenerator::~D0RecoilGenerator() {
    inputfile->Close();
    delete rnd;
}

int D0RecoilGenerator::GetPtwBin(double ptw) {
    if (ptw < 0) {
        cout << "Ptw cannot be negative!" << endl;
        return -1;
    }
    int ptw_bin_index = -1;
    for (int i = 0; i < ptwbinnum; i++) {
        if (ptw > ptwbindiv[i] && ptw < ptwbindiv[i + 1])
            ptw_bin_index = i;
        cout << i << " " << ptw << " " << ptw_bin_index << endl;
    }

    if (ptw_bin_index == -1)
        ptw_bin_index = ptwbinnum - 1;

    return ptw_bin_index;
}

int D0RecoilGenerator::GetDPhiBin(double ptw) {
    if (ptw < 0) {
        cout << "Ptw cannot be negative!" << endl;
        return -1;
    }

    double prob = rnd->Uniform(0, 1);
    int ptw_bin_index = GetPtwBin(ptw);
    double prob_phi[23];

    Phi_Map->Print("all");

    prob_phi[0] = 0;
    for (int i = 1; i < dphibinnum + 1; i++)
        prob_phi[i] =
            prob_phi[i - 1] + Phi_Map->GetBinContent(ptw_bin_index + 1, i);

    for (int i = 0; i < dphibinnum; i++) {
        cout << i << " " << ptw_bin_index << " "
             << Phi_Map->GetBinContent(ptw_bin_index + 1, i) << endl;
        if (prob > prob_phi[i] && prob < prob_phi[i + 1])
            return i;
    }

    cout << "GetDPhiBin: Something Wrong with the input file sum of the column "
            "is not 1!"
         << endl;
    return -1;
}

void D0RecoilGenerator::GetRecoilVector(double ptw, double phi, double &recoil,
                                        double &recoil_phi) {
    int dphi_bin_index = GetDPhiBin(ptw);
    int ptw_bin_index = GetPtwBin(ptw);

    if (dphi_bin_index == -1 || ptw_bin_index == -1)
        return;

    double prob = rnd->Uniform(0, 1);
    double prob_ptw[20];

    prob_ptw[0] = 0;
    for (int i = 1; i < ptwbinnum + 1; i++)
        prob_ptw[i] =
            prob_ptw[i - 1] +
            Recoil_Map[dphi_bin_index]->GetBinContent(ptw_bin_index + 1, i);

    int recoil_bin_index = -1;
    for (int i = 0; i < ptwbinnum; i++)
        if (prob > prob_ptw[i] && prob < prob_ptw[i + 1])
            recoil_bin_index = i;

    if (recoil_bin_index == -1) {
        cout << "GetRecoilVector: Something Wrong with the input file sum of "
                "the column is not 1!"
             << endl;
        return;
    }

    recoil = rnd->Uniform(ptwbindiv[recoil_bin_index],
                          ptwbindiv[recoil_bin_index + 1]);
    double dphi = rnd->Uniform(dphibindiv[dphi_bin_index],
                               dphibindiv[dphi_bin_index + 1]);

    if (rnd->Uniform(0, 1) > 0.5)
        recoil_phi = phi + dphi;
    else
        recoil_phi = phi - dphi;
}

bool D0RecoilGenerator::CheckBinDiv(TH1D *ptw_hist) {
    if (ptw_hist->GetXaxis()->GetNbins() != ptwbinnum) {
        cout << "Please Divide Input ptw hist into " << ptwbinnum << " bins"
             << endl;
        return false;
    }

    for (int i = 0; i < ptwbinnum; i++) {
        if (fabs(ptw_hist->GetBinLowEdge(i + 1) - ptwbindiv[i]) > 1e-5) {
            cout << "Please Set The low edge of No." << i + 1 << " Bin to "
                 << ptwbindiv[i] << endl;
            return false;
        }
    }

    return true;
}

TH1D *D0RecoilGenerator::GetRecoilDistribution(TH1D *ptw_hist,
                                               const char *name) {
    if (CheckBinDiv(ptw_hist) == false)
        return nullptr;

    temp_Recoil = new TH1D(name, name, ptwbinnum, ptwbindiv);
    temp_Recoil->Sumw2();

    temp_2D = GetRecoilDPhi2DDistribution(ptw_hist, "temp_2D");

    for (int i = 0; i < 6; i++) {
        double sum = 0;
        double sum_err = 0;
        for (int j = 0; j < 12; j++) {
            sum = sum + temp_2D->GetBinContent(i + 1, j + 1);
            sum_err = sum_err + temp_2D->GetBinError(i + 1, j + 1) *
                                    temp_2D->GetBinError(i + 1, j + 1);
        }

        temp_Recoil->SetBinContent(i + 1, sum);
        temp_Recoil->SetBinError(i + 1, sqrt(sum_err));
    }

    delete temp_2D;
    return temp_Recoil;
}

TH1D *D0RecoilGenerator::GetDPhiDistribution(TH1D *ptw_hist, const char *name) {
    if (CheckBinDiv(ptw_hist) == false)
        return nullptr;

    temp_dPhi = new TH1D(name, name, dphibinnum, dphibindiv);
    temp_dPhi->Sumw2();

    temp_2D = GetRecoilDPhi2DDistribution(ptw_hist, "temp_2D");

    for (int i = 0; i < 12; i++) {
        double sum = 0;
        double sum_err = 0;
        for (int j = 0; j < 6; j++) {
            sum = sum + temp_2D->GetBinContent(j + 1, i + 1);
            sum_err = sum_err + temp_2D->GetBinError(j + 1, i + 1) *
                                    temp_2D->GetBinError(j + 1, i + 1);
        }

        temp_dPhi->SetBinContent(i + 1, sum);
        temp_dPhi->SetBinError(i + 1, sqrt(sum_err));
    }

    delete temp_2D;
    return temp_dPhi;
}

TH2D *D0RecoilGenerator::GetRecoilDPhi2DDistribution(TH1D *ptw_hist,
                                                     const char *name) {
    if (CheckBinDiv(ptw_hist) == false)
        return nullptr;

    temp_2D =
        new TH2D(name, name, ptwbinnum, ptwbindiv, dphibinnum, dphibindiv);
    temp_2D->Sumw2();

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 12; j++) {
            double sum = 0;
            double sum_err = 0;
            for (int k = 0; k < 6; k++) {
                double dPhi_Prob = Phi_Map->GetBinContent(k + 1, j + 1);
                double Recoil_Prob = Recoil_Map[j]->GetBinContent(k + 1, i + 1);

                sum = sum +
                      ptw_hist->GetBinContent(k + 1) * dPhi_Prob * Recoil_Prob;
                sum_err = sum_err + ptw_hist->GetBinError(k + 1) * dPhi_Prob *
                                        Recoil_Prob *
                                        ptw_hist->GetBinError(k + 1) *
                                        dPhi_Prob * Recoil_Prob;
            }

            temp_2D->SetBinContent(i + 1, j + 1, sum);
            temp_2D->SetBinError(i + 1, j + 1, sqrt(sum_err));
        }
    }

    return temp_2D;
}

void RecoilDistributionWMassCombine() {
    D0RecoilGenerator *myGen =
        new D0RecoilGenerator("./result/WMassCombine_D0Map.root");
    /*const int ptwbinnum = 6;
    const double ptwbindiv[7] = {0, 2, 5, 8, 11, 15, 100};

    TH1D *ptw_hist = new TH1D("test_hist", "test_hist", ptwbinnum, ptwbindiv);
    ptw_hist->Sumw2();
    double nptw_pmcs[6] = {0.1019, 0.2797, 0.1876, 0.1230, 0.1055, 0.2022};

    for (int i = 0; i < 6; i++)
        ptw_hist->SetBinContent(i + 1, nptw_pmcs[i]);

    TH2D *hist_2D = myGen->GetRecoilDPhi2DDistribution(ptw_hist,
    "Test_2D_Hist"); TH1D *hist_dPhi = myGen->GetDPhiDistribution(ptw_hist,
    "Test_DPhi_Hist"); TH1D *hist_recoil =
    myGen->GetRecoilDistribution(ptw_hist, "Test_Recoil_Hist");*/
    TH1D *Recoil = new TH1D("Recoil", "Recoil", 1000, 0, 100);
    TRandom3 *my_rnd = new TRandom3(12345);

    for (int i = 0; i < 1000000; i++) {
        double ptw = my_rnd->Uniform(0, 100);
        double phi = my_rnd->Uniform(-TMath::Pi(), TMath::Pi());

        double recoil = -1;
        double recoil_phi = -1;

        myGen->GetRecoilVector(ptw, phi, recoil, recoil_phi);
        Recoil->Fill(recoil);
        // cout << ptw << "   " << phi << "  " << recoil << "   " << recoil_phi
        // << endl;
    }
    Recoil->Draw("E0");
    // delete myGen;
}
