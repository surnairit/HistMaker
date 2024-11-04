#include "ROOT/RDataFrame.hxx"
#include "ROOT/RDFHelpers.hxx"
#include "ROOT/RVec.hxx"
#include "TCanvas.h"
#include "TH1D.h"
#include "TLatex.h"
#include "TStyle.h"

namespace {
    ROOT::RDF::RResultPtr<ULong64_t> AddProgressBar(ROOT::RDF::RNode df, ULong64_t every = 1000) {
        auto count = df.Count();
        count.OnPartialResult(every, [](ULong64_t partialCount) {
            std::cout << "Processed " << partialCount << " entries." << std::endl;
        });
        return count;
    }
}




std::string Var ="eta";
TString bkg="Exponential";
TString bkg_fit_type="Analytical-->CB+G";



//*******************************************


void fit_signal_and_background(vector<TH1D*>& m_SignalHists, vector<TH1D*>& m_BackgroundHists, vector<TH1D*>& m_DataHists){
 for (int index = 0; index < m_SignalHists.size(); index++) 
  {
    cout<<"--------------------------------------------------------->>>>>>>>>>>>"<<m_BackgroundHists[index]->GetXaxis()->GetXmin() << m_BackgroundHists[index]->GetXaxis()->GetXmax() << endl;
    RooRealVar x("x", "m_{#mu#mu}", m_BackgroundHists[index]->GetXaxis()->GetXmin(), m_BackgroundHists[index]->GetXaxis()->GetXmax(), "GeV");
    //RooRealVar x("x", "Mass", 2.8, 3.4); 
    RooAbsPdf *signal_model = nullptr;

    //::: Let's fit MC first
    RooDataHist tempDataSet_MC("tempDataSet_MC", "", RooArgList(x), m_SignalHists[index]);

    //::: Writing fit as in the validation case
    // *** Jpsi Mass ***
    //if(m_DataHists[index]->GetMean() <10){

    RooRealVar mean("mean", "#mu", 3.1, 3.05, 3.15);
    RooRealVar sigma("sigma", "#sigma", 0.05, 0.0001, 0.5);
    RooRealVar alpha("a", "#alpha", 2, 0.5, 4);
    RooRealVar eta("e", "#eta", 10, 0, 100);
    RooCBShape tempCB_MC("tempCB_MC", "Crystal-Ball", x, mean, sigma, alpha, eta);

    RooRealVar sigma_gauss("sigma_gauss", "#sigma_{gauss}", 1, 0.05, 1);
    RooGaussian tempGauss_MC("tempGauss_MC", "Gauss", x, mean, sigma_gauss);

    RooRealVar sigma_add("sigma_add", "#sigma_{add}", 0.05, 0.0001, 0.5);
    RooRealVar alpha_add("a", "#alpha_{add}", 2, 0.5, 4);
    RooRealVar eta_add("e", "#eta_{add}", 10, 0, 100);
    RooCBShape tempCB_MC_add("tempCB_MC_add", "Crystal-Ball", x, mean, sigma_add, alpha_add, eta_add);

    RooRealVar frac_1("frac_1", "frac_1", 0.7, 0.6, 1.);
    //}


     //   *** ZMASS ***
     //::: Defining variables and parameters for Z boson fit
   if(m_DataHists[index]->GetMean() >10){
   RooRealVar x("x", "Mass", 80, 100);  // Setting range around Z mass (91 GeV)

   RooRealVar mean("mean", "#mu", 91.2, 90.0, 92.0);  // Z boson mass centered around 91.2 GeV
   RooRealVar width("width", "#Gamma", 2.5, 2.0, 3.0);  // Typical Z width around 2.5 GeV

   // Defining Breit-Wigner function for Z boson line shape
   RooBreitWigner breitWigner("breitWigner", "Breit-Wigner for Z", x, mean, width);

   // Resolution function parameters for Crystal Ball and Gaussian components
   RooRealVar sigma("sigma", "#sigma", 2.0, 0.1, 5.0);  // Resolution width
   RooRealVar alpha("alpha", "#alpha", 1.5, 0.5, 5.0);  // Crystal Ball shape parameter
   RooRealVar eta("eta", "#eta", 5.0, 1.0, 20.0);  // Crystal Ball tail

   // Crystal-Ball function for resolution
   RooCBShape crystalBall("crystalBall", "Crystal-Ball for Z", x, mean, sigma, alpha, eta);

   // Gaussian function for resolution
   RooRealVar sigma_gauss("sigma_gauss", "#sigma_{gauss}", 2.0, 0.1, 5.0);
   RooGaussian gauss("gauss", "Gaussian for Z", x, mean, sigma_gauss);

   // Composite model combining Breit-Wigner and resolution functions
   RooRealVar frac_1("frac_1", "Fraction of CB", 0.7, 0.5, 1.0);  // Fraction of CB contribution
   RooAddPdf model("model", "Breit-Wigner with resolution", RooArgList(crystalBall, gauss), frac_1);
   }


  // if (bkg_fit_type == "Analytical-->CB+G" or bkg_fit_type == "Ignore") {
      signal_model = new RooAddPdf("tempModel_MC", "Crystal Ball + Gaussian", tempCB_MC, tempGauss_MC, frac_1);
      RooFitResult* fitResult = signal_model->fitTo(tempDataSet_MC, RooFit::Save());
      frac_1.setConstant(kTRUE);
      sigma_gauss.setConstant(kTRUE);
      alpha.setConstant(kTRUE);
      eta.setConstant(kTRUE);


      /*
      RooPlot *frame = x.frame();
      tempDataSet_MC.plotOn(frame);
      signal_model -> plotOn(frame);

  
      int numBins =  m_SignalHists[index]->GetNbinsX();
      int numParameters = fitResult->floatParsFinal().getSize();
      double chiSquared = frame->chiSquare("signal_model", "tempModel_MC", 3);//numParameters); // Calculate chi-squared

      int degreesOfFreedom = numBins - numParameters;

      // Calculate chi-squared per degree of freedom (chi^2/ndf)
      double chiSquaredOverNDF = chiSquared / degreesOfFreedom;

      // Create a TPaveText to display the chi-squared information on the plot
      TPaveText* chi2Info = new TPaveText(0.15, 0.65, 0.35, 0.85, "NDC");
      chi2Info->SetBorderSize(0);
      chi2Info->SetFillColor(0);
      chi2Info->SetTextAlign(12);
      chi2Info->AddText(Form("#chi^{2} = %.2f", chiSquared));
      chi2Info->AddText(Form("ndf = %d", degreesOfFreedom));
      chi2Info->AddText(Form("#chi^{2}/ndf = %.2f", chiSquaredOverNDF));
      chi2Info->Draw();

      TCanvas c3;
      frame->Draw();
      char saveas[100];
      sprintf(saveas,"InvMass_Fit_%d.root", index);
      c3.SaveAs(saveas);
      x.setRange(2.8, 3.4);*/
   // }
   else if (bkg_fit_type == "Analytical-->2CB") {
      signal_model = new RooAddPdf("tempModel_MC", "2 Crystal Balls", tempCB_MC, tempCB_MC_add, frac_1);
      signal_model->fitTo(tempDataSet_MC);
      frac_1.setConstant(kTRUE);
      sigma_add.setConstant(kTRUE);
      alpha.setConstant(kTRUE);
      eta.setConstant(kTRUE);
      alpha_add.setConstant(kTRUE);
      eta_add.setConstant(kTRUE);
    }


    //::: Move on to data!
    double Estimated_Bkg_Yield = 0.5 * (m_DataHists[index]->GetBinContent(1) + m_DataHists[index]->GetBinContent(m_DataHists[index]->GetNbinsX())) *
                                m_DataHists[index]->GetNbinsX();
    double Estimated_Sig_Yield = m_DataHists[index]->Integral() - Estimated_Bkg_Yield;
    RooDataHist tempDataSet_Data("tempDataSet_Data", "", RooArgList(x), m_DataHists.at(index));
    RooRealVar tempBkgYield("tempBkgYield", "Exponential Coefficient", Estimated_Bkg_Yield, 0, 10000000);
    RooRealVar tempSigYield("tempSigYield", "Signal Coefficient", Estimated_Sig_Yield, 0, 10000000);
    RooAbsPdf *background_pdf = nullptr;
    //::: In case we fit the background with an exponential p.d.f.
    RooRealVar t("t", "#tau", -1, -10, 0, "");
    //::: In case we fit the background with a linear p.d.f.
    RooRealVar x1("x1", "x_{1}", 0, -10, 10, "");
    RooRealVar x2("x2", "x_{2}", 0, -10, 10, "");
    if (bkg == "Exponential") {
      background_pdf = new RooExponential("background_pdf", "Exponential", x, t);
    } else {
      background_pdf = new RooChebychev("background_pdf", "Chebychev polynomial", x, RooArgList(x1, x2));
    }
    //:::
    RooAddPdf tempModel("tempModel", "Complete Model", RooArgList(*background_pdf, *signal_model), RooArgList(tempBkgYield, tempSigYield));


    tempModel.fitTo(tempDataSet_Data);
    if (bkg_fit_type == "Ignore") {
      background_pdf->fillHistogram(m_BackgroundHists[index], RooArgList(x), 0.);
    }
    else {
      background_pdf->fillHistogram(m_BackgroundHists[index], RooArgList(x), tempBkgYield.getVal());
    }
  }
}




//**********************************


void Plots_Results(vector<TH1D*>& m_SignalHists, vector<TH1D*>& m_BackgroundHists, vector<TH1D*>& m_DataHists)
{
    TH1D* h_mean_over_var_data = new TH1D("mean_data","Mean_over_var", pt_bins.size()-1,pt_bins_array);
    TH1D* h_mean_over_var_mc = new TH1D("mean_mc","Mean_over_var", pt_bins.size()-1,pt_bins_array);
    // Define histograms to store the Gaussian sigma values
    TH1D* h_sigma_gauss_data = new TH1D("h_sigma_gauss_data", "Gaussian Sigma for Data", m_SignalHists.size(), pt_bins_array);
    TH1D* h_sigma_gauss_mc = new TH1D("h_sigma_gauss_mc", "Gaussian Sigma for MC", m_SignalHists.size(), pt_bins_array);

     // Loop through histograms
    for (size_t i = 0; i < m_SignalHists.size(); i++) {
        // Create a canvas for plotting
        TCanvas canvas("CombinedCanvas", "MC and Data Comparison", 800, 600);
        TLegend legend(0.7, 0.7, 0.9, 0.9);  // Legend to differentiate MC and Data

        // Retrieve the signal and background histograms
        TH1D* signalHist = m_SignalHists[i];
        TH1D* backgroundHist = m_BackgroundHists[i];
        TH1D* dataHist = m_DataHists[i];

        signalHist->Scale((dataHist->Integral()- backgroundHist->Integral())/signalHist->Integral());

        // Create a combined MC histogram (signal + background)
        TH1D* combinedMC = (TH1D*)signalHist->Clone();
        combinedMC->Add(backgroundHist);  // Add background to signal


        // Define a RooRealVar for mass range around J/psi mass (e.g., 3.05 to 3.15 GeV)
        RooRealVar x("x", "Mass", 3.0, 3.2);

        // Define parameters for the Gaussian + Crystal Ball fit
        RooRealVar mean("mean", "#mu", 3.1, 3.05, 3.15);
        RooRealVar sigma("sigma", "#sigma", 0.05, 0.0001, 0.5);
        RooRealVar alpha("alpha", "#alpha", 2, 0.5, 4);
        RooRealVar eta("eta", "#eta", 10, 0, 100);
        RooCBShape crystalBall("crystalBall", "Crystal-Ball", x, mean, sigma, alpha, eta);

        RooRealVar sigma_gauss("sigma_gauss", "#sigma_{gauss}", 1, 0.05, 1);
        RooGaussian gauss("gauss", "Gaussian", x, mean, sigma_gauss);

        // Fraction parameter to combine Gaussian and Crystal Ball
        RooRealVar frac_1("frac_1", "Fraction of CB", 0.7, 0.1, 1.0);
        RooAddPdf model("model", "Crystal Ball + Gaussian", RooArgList(crystalBall, gauss), frac_1);

        // Fit data histogram with the model and retrieve mean value
        RooDataHist dataHistRoo("dataHist", "Data Histogram", RooArgList(x), dataHist);
        model.fitTo(dataHistRoo);
        h_mean_over_var_data->SetBinContent(i + 1, mean.getVal());
        h_sigma_gauss_data->SetBinContent(i + 1, sigma_gauss.getVal());

        // Fit MC histogram with the model and retrieve mean value
        RooDataHist mcHistRoo("mcHist", "MC Histogram", RooArgList(x), combinedMC);
        model.fitTo(mcHistRoo);
        h_mean_over_var_mc->SetBinContent(i + 1, mean.getVal());
        h_sigma_gauss_mc->SetBinContent(i + 1, sigma.getVal());



        // Style settings for clarity
        combinedMC->SetLineColor(kRed);        // Set line color for combined MC
        combinedMC->SetTitle("Combined MC (Signal + Background)");  // Title for clarity
        dataHist->SetMarkerStyle(20);          // Data marker style
        dataHist->SetLineColor(kBlue);         // Data line color

        // Draw histograms on the same canvas
        combinedMC->Draw(i == 0 ? "" : "SAME"); // Draw MC histogram first, add others on top
        dataHist->Draw("SAME E");               // Draw data histogram with errors
        backgroundHist->SetFillColor(kRed);
        backgroundHist->Draw("SAME E");
        TRatioPlot *ratioPlot = new TRatioPlot(dataHist, combinedMC);

        // Customize the appearance
        ratioPlot->Draw("ep");  // "ep" draws both error bars and points for data


        // Add entries to the legend
        if (i == 0) {
            legend.AddEntry(combinedMC, "MC (Signal + Background)", "l");
            legend.AddEntry(dataHist, "Data", "lep");
        }



        // Draw the legend and save the canvas
        legend.Draw();
        // Save the canvas with a unique filename based on `i`
        char filename[50];
        sprintf(filename, "Combined_MC_Data_Histogram_%zu.png", i);
        canvas.SaveAs(filename);



     }

    


    // Create a canvas with two pads
    TCanvas c2("c2", "Data/MC Ratio Plot", 800, 800);

    // Create two pads: one for the main plot, one for the ratio
    TPad *pad1 = new TPad("pad1", "Pad for histograms", 0, 0.3, 1, 1);
    TPad *pad2 = new TPad("pad2", "Pad for ratio", 0, 0.05, 1, 0.3);

    pad1->SetBottomMargin(0); // No bottom margin for top pad
    pad2->SetTopMargin(0);    // No top margin for bottom pad
    pad2->SetBottomMargin(0.3); // Add space for x-axis labels in the ratio pad

    // Draw the pads on the canvas
    pad1->Draw();
    pad2->Draw();

    // ----- Top Pad: Draw data and MC histograms -----
    pad1->cd();
    h_mean_over_var_data->GetYaxis()->SetRangeUser(3.09,3.14);
    h_mean_over_var_data->SetMarkerStyle(21);       // Set marker style for data
    h_mean_over_var_data->Draw("P");                // Draw data points
    h_mean_over_var_mc->SetLineColor(kBlue);        // Set MC histogram color
    h_mean_over_var_mc->Draw("HIST SAME");          // Draw MC histogram on same pad

    // ----- Bottom Pad: Draw ratio plot -----
    pad2->cd();
    pad2->SetGridy();
    // Create a ratio histogram (Data / MC)
    TH1F *ratioHist = (TH1F*)h_mean_over_var_data->Clone("ratioHist");
    ratioHist->Add(h_mean_over_var_mc,-1);          // Divide data histogram by MC histogram
    ratioHist->SetMarkerStyle(21);                  // Set marker style for ratio plot
    ratioHist->SetMarkerColor(kBlack);              // Set marker color
    ratioHist->SetTitle("");                        // Remove title for the ratio plot

    // Customize y-axis range and labels for the ratio plot
    ratioHist->GetYaxis()->SetRangeUser(-0.005, 0.005); // Set y-axis range for ratio
    ratioHist->GetYaxis()->SetNdivisions(505);       // Nice divisions on y-axis
    ratioHist->GetYaxis()->SetTitle("Data / MC");    // Set y-axis title for ratio
    ratioHist->GetYaxis()->SetTitleSize(0.1);
    ratioHist->GetYaxis()->SetTitleOffset(0.5);
    ratioHist->GetYaxis()->SetLabelSize(0.08);

    // Customize x-axis labels for ratio plot
    ratioHist->GetXaxis()->SetLabelSize(0.1);
    ratioHist->GetXaxis()->SetTitleSize(0.1);
    ratioHist->GetXaxis()->SetTitleOffset(1.2);

    // Draw the ratio histogram
    ratioHist->Draw("P");   // Draw points only for ratio

    // ----- Save the canvas -----
    c2.SaveAs("Combined_Mean_over_var.png");

    // Create a canvas with two pads
    TCanvas c3("c3", "Data/MC Ratio Plot for Sigma", 800, 800);

    // Create two pads: one for the main plot, one for the ratio
    TPad *pad3 = new TPad("pad3", "Pad for histograms", 0, 0.3, 1, 1);
    TPad *pad4 = new TPad("pad4", "Pad for ratio", 0, 0.05, 1, 0.3);

    pad3->SetBottomMargin(0); // No bottom margin for top pad
    pad4->SetTopMargin(0);    // No top margin for bottom pad
    pad4->SetBottomMargin(0.3); // Add space for x-axis labels in the ratio pad

    // Draw the pads on the canvas
    pad3->Draw();
    pad4->Draw();

    // ----- Top Pad: Draw sigma data and MC histograms -----
    pad3->cd();
    h_sigma_gauss_data->GetYaxis()->SetRangeUser(0.01, 0.1);  // Adjust y-axis range if necessary
    h_sigma_gauss_data->SetMarkerStyle(21);                    // Set marker style for data
    h_sigma_gauss_data->Draw("P");                             // Draw data points

    h_sigma_gauss_mc->SetLineColor(kBlue);                     // Set MC histogram color
    h_sigma_gauss_mc->Draw("HIST SAME");                       // Draw MC histogram on same pad

    // ----- Bottom Pad: Draw residual plot -----
    pad4->cd();
    pad4->SetGridy();
    // Create a residual histogram (Data - MC)
    TH1F *residualHist = (TH1F*)h_sigma_gauss_data->Clone("residualHist");
    residualHist->Add(h_sigma_gauss_mc, -1);                   // Subtract MC histogram from data
    residualHist->SetMarkerStyle(21);                          // Set marker style for residual plot
    residualHist->SetMarkerColor(kBlack);                      // Set marker color
    residualHist->SetTitle("");                                // Remove title for the residual plot

    // Customize y-axis range and labels for the residual plot
    residualHist->GetYaxis()->SetRangeUser(-0.005, 0.005);       // Set y-axis range for residual
    residualHist->GetYaxis()->SetNdivisions(505);              // Nice divisions on y-axis
    residualHist->GetYaxis()->SetTitle("Data - MC");           // Set y-axis title for residual
    residualHist->GetYaxis()->SetTitleSize(0.1);
    residualHist->GetYaxis()->SetTitleOffset(0.5);
    residualHist->GetYaxis()->SetLabelSize(0.08);

    // Customize x-axis labels for residual plot
    residualHist->GetXaxis()->SetLabelSize(0.1);
    residualHist->GetXaxis()->SetTitleSize(0.1);
    residualHist->GetXaxis()->SetTitleOffset(1.2);

    // Draw the residual histogram
    residualHist->Draw("P");   // Draw points only for residual

    // ----- Save the canvas -----
    c3.SaveAs("Combined_Sigma_over_var.png");



}










//**********************************************

TRandom3  m_random;
// Standalone function to calculate corrected pt
float MuonCor(TFile* m_file, float pt, float eta, float phi, string var, int binsyst) {
    if (!m_file) {
        std::cerr << "Calibration file not found!" << std::endl;
        return pt; // Return original pt if file is null
    }

    // Load histograms
    TH2F* m_alpha = (TH2F*)m_file->Get("alpha");
    TH2F* m_s1Trk = (TH2F*)m_file->Get("s1Trk");
    TH2F* m_s2Trk = (TH2F*)m_file->Get("s2Trk");

    

    if (!m_alpha || !m_s1Trk || !m_s2Trk) {
        std::cerr << "Calibration histograms not found!" << std::endl;
        return pt; // Return original pt if histograms are missing
    }

    int bin_alpha = m_alpha->FindBin(eta, phi);
    int bin_s1Trk = m_s1Trk->FindBin(eta, phi);
    int bin_s2Trk = m_s2Trk->FindBin(eta, phi);
    
    // Check for systematic shifts
    if (binsyst == bin_alpha && var == "alpha_Up") {
        m_alpha = (TH2F*)m_file->Get("alpha_up");
    } else if (binsyst == bin_alpha && var == "alpha_Down") {
        m_alpha = (TH2F*)m_file->Get("alpha_down");
    }

    // Check for systematic shifts
    if (binsyst == bin_alpha && var == "s1Trk_Up") {
        m_s1Trk = (TH2F*)m_file->Get("s1Trk_up");
    } else if (binsyst == bin_alpha && var == "s1Trk_Down") {
        m_s1Trk = (TH2F*)m_file->Get("s1Trk_down");
    }

    // Check for systematic shifts
    if (binsyst == bin_alpha && var == "s2Trk_Up") {
        m_s2Trk = (TH2F*)m_file->Get("s2Trk_up");
    } else if (binsyst == bin_alpha && var == "s2Trk_Down") {
        m_s2Trk = (TH2F*)m_file->Get("s2Trk_down");
    }

    

    //double pt_cor = (pt + pt * m_alpha->GetBinContent(bin_alpha) /1000)/(1 + m_random.Gaus(0., 1.) * std::hypot(m_s1Trk->GetBinContent(bin_s1Trk)/1000, m_s2Trk->GetBinContent(bin_s2Trk) * (pt / 10000)));
    double pt_cor = (pt + pt * m_alpha->GetBinContent(bin_alpha))/(1 + m_random.Gaus(0., 1.) * std::hypot(m_s1Trk->GetBinContent(bin_s1Trk), m_s2Trk->GetBinContent(bin_s2Trk) * (pt)));

    return pt_cor;
    //return pt;
}



//***********************************************






// Define the C++ functions used for column definitions
float reconstructJPsiMass(float muon_eta1, float muon_phi1, float muon_pt1,
                          float muon_eta2, float muon_phi2, float muon_pt2) {
    TLorentzVector muon1, muon2;
    muon1.SetPtEtaPhiM(muon_pt1, muon_eta1, muon_phi1, 0.1057);
    muon2.SetPtEtaPhiM(muon_pt2, muon_eta2, muon_phi2, 0.1057);
    TLorentzVector jpsi = muon1 + muon2;
    return jpsi.M();
}

float reconstructJPsiMass_double(float muon_eta1, float muon_phi1, double muon_pt1,
                          float muon_eta2, float muon_phi2, double muon_pt2) {
    TLorentzVector muon1, muon2;
    muon1.SetPtEtaPhiM(muon_pt1, muon_eta1, muon_phi1, 0.1057);
    muon2.SetPtEtaPhiM(muon_pt2, muon_eta2, muon_phi2, 0.1057);
    TLorentzVector jpsi = muon1 + muon2;
    return jpsi.M();
}


float reconstructJPsipT(float muon_eta1, float muon_phi1, float muon_pt1,
                        float muon_eta2, float muon_phi2, float muon_pt2) {
    TLorentzVector muon1, muon2;
    muon1.SetPtEtaPhiM(muon_pt1, muon_eta1, muon_phi1, 0.1057);
    muon2.SetPtEtaPhiM(muon_pt2, muon_eta2, muon_phi2, 0.1057);
    TLorentzVector jpsi = muon1 + muon2;
    return jpsi.Pt();
}




float leadingMuonpT(float muon_pt1, float muon_pt2) {
    return std::max(muon_pt1, muon_pt2);
}



float leadingMuonPhi(float muon_pt1, float muon_pt2, float muon_phi1, float muon_phi2) {
           float leading_phi=0;
           if(muon_pt1 > muon_pt2) {leading_phi =  muon_phi1;}
           if(muon_pt1 < muon_pt2) {leading_phi =  muon_phi2;}

           return leading_phi;
}



float leadingMuonEta(float muon_pt1, float muon_pt2, float muon_eta1, float muon_eta2) {
           float leading_eta=0;
           if(muon_pt1 > muon_pt2) {leading_eta =  muon_eta1;}
           if(muon_pt1 < muon_pt2){ leading_eta =  muon_eta2;}

           return leading_eta;
}


float subleadingMuonpT(float muon_pt1, float muon_pt2) {
    return std::min(muon_pt1, muon_pt2);
}


int Validation_better() {
    // Define the ROOT file and TTree name
     auto start = std::chrono::high_resolution_clock::now();

    // This activates implicit multi-threading
    ROOT::EnableImplicitMT();

    TFile* m_file = TFile::Open("/sps/atlas/d/dfakoudi/HistMaker_FORNANINV/HistMaker/CalibCorr/muons/test_2.root");
    if (!m_file || m_file->IsZombie()) {
        std::cerr << "Calibration file not found!" << std::endl;
        return 1;
    }


    // Define the correction parameters
    std::string var = "dummy";         // Set the variable index as needed
    int binsyst = 0;     // Set the systematic uncertainty option as needed

    // Create an RDataFrame from the TTree in the ROOT file
    ROOT::RDataFrame rdf("MuonMomentumCalibrationTree", "Correct_Files_For_Calib/MERGED_DATA_2017.root");

    // Define new columns using the C++ functions
    auto rdf_defined = rdf
           .Filter("abs(Neg_ID_Eta)<1.05 && abs(Pos_ID_Eta)<1.05")
           .Define("JpsiMass", reconstructJPsiMass,
            {"Pos_ID_Eta", "Pos_ID_Phi", "Pos_ID_Pt",
            "Neg_ID_Eta", "Neg_ID_Phi", "Neg_ID_Pt"})
           .Define("DiMuon_pT", "reconstructJPsipT(Pos_ID_Eta, Pos_ID_Phi, Pos_ID_Pt, Neg_ID_Eta, Neg_ID_Phi, Neg_ID_Pt)")
           .Define("Leading_ID_Pt",leadingMuonpT,{"Pos_ID_Pt","Neg_ID_Pt"} )
           .Define("Leading_ID_Eta",leadingMuonEta,{"Pos_ID_Pt","Neg_ID_Pt","Pos_ID_Eta","Neg_ID_Eta"})
           .Define("Leading_ID_Phi",leadingMuonPhi,{"Pos_ID_Pt","Neg_ID_Pt","Pos_ID_Phi","Neg_ID_Phi"});

    // Create an RDataFrame from the TTree in the ROOT file
    ROOT::RDataFrame rdf_MC("MuonMomentumCalibrationTree", "Correct_Files_For_Calib/MERGED_MC_2017.root");

    // Define new columns using the C++ functions
    auto rdf_MC_defined = rdf_MC
            .Filter("abs(Neg_ID_Eta)<1.05 && abs(Pos_ID_Eta)<1.05")
            .Define("Pos_ID_Pt_Cor", [m_file, var, binsyst](float pt, float eta, float phi) {
            return MuonCor(m_file, pt, eta, phi, var, binsyst);
             }, {"Pos_ID_Pt", "Pos_ID_Eta", "Pos_ID_Phi"})
            .Define("Neg_ID_Pt_Cor", [m_file, var, binsyst](float pt, float eta, float phi) {
            return MuonCor(m_file, pt, eta, phi, var, binsyst);
             }, {"Neg_ID_Pt", "Neg_ID_Eta", "Neg_ID_Phi"})
            .Define("Leading_ID_Pt",leadingMuonpT,{"Pos_ID_Pt_Cor","Neg_ID_Pt_Cor"} )
            .Define("Leading_ID_Eta",leadingMuonEta,{"Pos_ID_Pt_Cor","Neg_ID_Pt_Cor","Pos_ID_Eta","Neg_ID_Eta"} )
            .Define("Leading_ID_Phi",leadingMuonPhi,{"Pos_ID_Pt_Cor","Neg_ID_Pt_Cor","Pos_ID_Phi","Neg_ID_Phi"} )
            .Define("JpsiMass", reconstructJPsiMass,
            {"Pos_ID_Eta", "Pos_ID_Phi", "Pos_ID_Pt_Cor",
            "Neg_ID_Eta", "Neg_ID_Phi", "Neg_ID_Pt_Cor"})
            .Define("DiMuon_pT", "reconstructJPsipT(Pos_ID_Eta, Pos_ID_Phi, Pos_ID_Pt_Cor, Neg_ID_Eta, Neg_ID_Phi, Neg_ID_Pt_Cor)");



 //**************************************************************************

    std::string string_eta="eta";
    std::string string_phi="phi";
    std::string string_pT="pT";
    std::string string_jpsipT="jpsipT";
    // Define pT bins
    std::vector<double> pt_bins;
    if(Var==string_pT)  pt_bins = {6.3, 7, 9, 13,16,20,30,100}; // Example bin edges
    if(Var==string_jpsipT) pt_bins = {10, 15, 20, 30 ,40 , 100};
    if(Var==string_phi) pt_bins = {-3.14,-2.6,-2.2,-1.8, -1.4,-1.0,-0.6,-0.2,0.2,0.6,1.0,1.4,1.8,2.2,2.6,3.14};
    if(Var==string_eta) pt_bins = {-1.05, -0.8, -0.4,  0,0.4,0.8,1.05};    //{-2.5, -2.2, -1.9, -1.6, -1.3, -1.05, -0.8, -0.4,  0,0.4,0.8,1.05,1.3,1.6,1.9,2.2,2.5};
    std::sort(pt_bins.begin(), pt_bins.end());
    //double pt_bins_array[] = {-2.5, -2.2, -1.9, -1.6, -1.3, -1.05, -0.8, -0.4,  0,0.4,0.8,1.05,1.3,1.6,1.9,2.2,2.5};
    double *pt_bins_array = pt_bins.data();
    std::vector<ROOT::RDF::RResultPtr<TH1D>> hist_handles;
    std::vector<ROOT::RDF::RResultPtr<TH1D>> hist_handles_data;
    std::vector<string> hist_names;








    //******************************************************************************


    // Create histograms for each combination of pT bins
    for (size_t i = 0; i < pt_bins.size() - 1; ++i) {
            std::string bin_name = "bin_" + std::to_string(i);
            string cut_leading;
            // Define the cuts for the current bin combination
            if(Var==string_pT) {cut_leading = "Leading_ID_Pt> " + std::to_string(pt_bins[i]) + " && Leading_ID_Pt <= " + std::to_string(pt_bins[i + 1]);}
            else if(Var==string_eta) {cut_leading = "Leading_ID_Eta > " + std::to_string(pt_bins[i]) + " && Leading_ID_Eta <= " + std::to_string(pt_bins[i + 1]);}
            else if(Var==string_phi) {cut_leading = "Leading_ID_Phi > " + std::to_string(pt_bins[i]) + " && Leading_ID_Phi <= " + std::to_string(pt_bins[i + 1]);}
            else if(Var==string_jpsipT) { cut_leading = "DiMuon_pT > " + std::to_string(pt_bins[i]) + " && DiMuon_pT <= " + std::to_string(pt_bins[i + 1]); }
            else { cout<<"Wrong Variable Insirted"<<endl; exit(10);}
            std::string full_cut = "(" + cut_leading + ")";


            // Filter the dataframe
            auto rdf_filtered = rdf_defined.Filter(full_cut);
            auto rdf_MC_filtered = rdf_MC_defined.Filter(full_cut);
            // Create and fill the histogram for the filtered dataframe
            auto hist1D = rdf_filtered.Histo1D({"DASD", "Histogram " , 100, 2.8,3.4},"JpsiMass","weight");
            auto hist1D_MC = rdf_MC_filtered.Histo1D({"DASD_MC", "Histogram " , 100, 2.8,3.4},"JpsiMass","weight");
            //auto hist1D_MC_corrected = rdf_MC_filtered.Histo1D({"DASD_MC_corrected", "Histogram " , 100, 2.7,3.5},"JpsiMass_corrected","weight");
            hist_handles_data.push_back(hist1D);
            hist_handles.push_back(hist1D_MC);
            hist_names.push_back(bin_name);

        }







 //********************************************************

    auto total_count = rdf_MC.Count();
    cout << "TOTAL EVENNTS ->" << *total_count<<endl;
    auto count = AddProgressBar(rdf_MC);




    std::vector<TH1D*> m_SignalHists;
    std::vector<TH1D*> m_BackgroundHists;


    for(int a = 0; a <hist_handles.size(); a ++)
    {
    auto hist = hist_handles.at(a);
    hist->Draw("SAME");
    m_SignalHists.push_back(hist.GetPtr());
    TH1D* bkg = new TH1D(hist_names.at(a).c_str(), "Histogram ", 100, 2.8, 3.4);
    m_BackgroundHists.push_back(bkg);
    hist->SetTitle(hist_names.at(a).c_str());
    hist->SetName(hist_names.at(a).c_str());
    }


    std::vector<TH1D*> m_DataHists;
    for(int a = 0; a <hist_handles_data.size(); a ++)
    {
    auto hist = hist_handles_data.at(a);
    hist->Draw("SAME");
    m_DataHists.push_back(hist.GetPtr());
    hist->SetTitle(hist_names.at(a).c_str());
    hist->SetName(hist_names.at(a).c_str());
    }




    //*******************************
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    std::cout << "Execution time: " << duration.count() << " seconds" << std::endl;

    return 0;
}
