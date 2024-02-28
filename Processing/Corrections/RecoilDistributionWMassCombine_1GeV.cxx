// Developed by Chen Wang
// If you have any problem
// please let me know!
// Email: chen.w@cern.ch
// 2020.08.04

#include "RecoilDistributionWMassCombine_1GeV.h"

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

    //    Phi_Map->Print("all");

    prob_phi[0] = 0;
    for (int i = 1; i < dphibinnum + 1; i++)
        prob_phi[i] =
            prob_phi[i - 1] + Phi_Map->GetBinContent(ptw_bin_index + 1, i);

    for (int i = 0; i < dphibinnum; i++) {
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
