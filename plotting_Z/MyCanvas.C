#pragma once

#include <TLegend.h>
#include <TF1.h>
#include <TStyle.h>
#include <TPaletteAxis.h>
#include <TGraphAsymmErrors.h>
#include <TString.h>
#include <TPad.h>
#include <TColor.h>
#include <TH1D.h>
#include <TH2D.h>
#include <TCanvas.h>
#include <TROOT.h>
#include <TMath.h>

#include <vector>

// #include "tdrstyle.C"
// #include "CMS_lumi.C"

using namespace std;

class MyCanvas
{
public:
	TCanvas *c;
	TLegend *legend;
	TPad *TopPad;
	TPad *BottomPad;

	TString TitleX;
	TString TitleY;
	Bool_t isLogX;
	Bool_t isLogY;
	Bool_t isLogZ;
	Bool_t isSetNoExpo_MoreLogLabels_X;
	Bool_t isSetNoExpo_MoreLogLabels_Y;
	
	Double_t LowerEdge_X;
	Double_t UpperEdge_X;
	Double_t LowerEdge_Y;
	Double_t UpperEdge_Y;
	Double_t LowerEdge_Z; // -- for 2D histogram -- //
	Double_t UpperEdge_Z;

	Double_t Legend_x1;
	Double_t Legend_y1;
	Double_t Legend_x2;
	Double_t Legend_y2;

	Double_t LegendTextSize; // added by Hyunchul
	Font_t LegendFontStyle; // added by Hyunchul

   Double_t SizeMod;

	// -- for multiple histograms & graphs -- //
	vector< Int_t > Colors;
	vector< Int_t > Markers;


	// -- For Ratio plot -- //
	TH1D *h_ratio;
	TH1D *h_ratio1; TH1D *h_ratio2; // -- for the canvas with multiple ratio plot -- //
   vector<TH1D*> v_hratios;
	TGraphAsymmErrors *g_ratio;
	TGraphAsymmErrors *g_ratio1, *g_ratio2;
   TGraphAsymmErrors *g_ratio_refAtOne; // -- for putting the ref uncertainties around 1 if requested -- //
	Double_t LowerEdge_Ratio;
	Double_t UpperEdge_Ratio;
   Bool_t isRatioPadAttached;//added
	Double_t RatioStandard;
	Bool_t DoTranspose; // -- for 2D histogram -- //

	MyCanvas(TString CanvasName, TString XTitle, TString YTitle, Int_t length_x = 800, Int_t length_y = 800)
	{
      // setTDRStyle();
      // gROOT->SetStyle( "tdrStyle" );
      gStyle->SetNumberContours(100);
		// tdrStyle->SetErrorX(0.5);
		c = new TCanvas(CanvasName, "", length_x, length_y);

		TitleX = XTitle;
		TitleY = YTitle;
		isLogX = kFALSE;
		isLogY = kFALSE;
		isLogZ = kFALSE;
		LowerEdge_X = 0;
		UpperEdge_X = 0;
		LowerEdge_Y = 0;
		UpperEdge_Y	= 0;
		LowerEdge_Z = 0;
		UpperEdge_Z	= 0;
		Legend_x1 = 0.63;//0.65 (Hyunchul)
		Legend_y1 = 0.80;//0.85 (Hyunchul)
		Legend_x2 = 0.95;//0.95 (Hyunchul)
		Legend_y2 = 0.90;//0.95 (Hyunchul)
		LegendTextSize = 0.0;// (Hyunchul)
		LegendFontStyle = 42;// (Hyunchul)
      SizeMod = 0.;


		LowerEdge_Ratio = 0.45;
		UpperEdge_Ratio = 1.55;
		isSetNoExpo_MoreLogLabels_X = kTRUE;
		isSetNoExpo_MoreLogLabels_Y = kFALSE;
		
		isRatioPadAttached = kTRUE;//added
		RatioStandard=1.0;

		Colors.push_back( kBlack );
		Colors.push_back( kRed+1 );
		Colors.push_back( kGreen+1 );
		Colors.push_back( kBlue+1 );
		Colors.push_back( kYellow+1 );
		Colors.push_back( kMagenta+1 );
		Colors.push_back( kCyan+1 );
		Colors.push_back( kOrange+1 );
		Colors.push_back( kViolet+1 );
		Colors.push_back( kTeal+1 );
		Colors.push_back( kPink+1 );
		Colors.push_back( kAzure+1 );
		Colors.push_back( kSpring+1 );
		Colors.push_back( kGray );
		Colors.push_back( kGray+1 );
		Colors.push_back( kGray+2 );
		Colors.push_back( kGray+3 );
      for (int ic=0; ic<7; ic++) {
         int icc = -4-ic;
         Colors.push_back( kRed+icc );
         Colors.push_back( kGreen+icc );
         Colors.push_back( kBlue+icc );
         Colors.push_back( kYellow+icc );
         Colors.push_back( kMagenta+icc );
         Colors.push_back( kCyan+icc );
         Colors.push_back( kOrange+icc );
         Colors.push_back( kViolet+icc );
         Colors.push_back( kTeal+icc );
         Colors.push_back( kPink+icc );
         Colors.push_back( kAzure+icc );
         Colors.push_back( kSpring+icc );
      }

      for (int i=0; i<Colors.size(); i++) {
         Markers.push_back(20 + i%30);
      }




		DoTranspose = kFALSE;
	}

	void SetLegendPosition(Double_t _x1, Double_t _y1, Double_t _x2, Double_t _y2)
	{
		Legend_x1 = _x1;
		Legend_y1 = _y1;
		Legend_x2 = _x2;
		Legend_y2 = _y2;
	}

	void SetTranspose( Bool_t _DoTranspose )
	{
		DoTranspose = _DoTranspose;
		cout << "DoTranspose: " << DoTranspose << endl;
	}

	void PrintVariables()
	{
		cout << "TitleX: " << TitleX << endl;
		cout << "TitleY: " << TitleY << endl;
		cout << "isLogX: " << isLogX << endl;
		cout << "isLogY: " << isLogY << endl;
		cout << "LowerEdge_X: " << LowerEdge_X << endl;
		cout << "UpperEdge_X: " << UpperEdge_X << endl;
		cout << "LowerEdge_Y: " << LowerEdge_Y << endl;
		cout << "UpperEdge_Y: " << UpperEdge_Y << endl;
		cout << "LowerEdge_Ratio: " << LowerEdge_Ratio << endl;
		cout << "UpperEdge_Ratio: " << UpperEdge_Ratio << endl;
	}

	void SetLogx(Bool_t isNoExpo_MoeLogLabels = kTRUE)
	{
		isLogX = kTRUE;
		if( isNoExpo_MoeLogLabels == kTRUE ) isSetNoExpo_MoreLogLabels_X = kTRUE;
	}

	void SetLogy(Bool_t isNoExpo_MoeLogLabels = kTRUE)
	{
		isLogY = kTRUE;
		if( isNoExpo_MoeLogLabels == kTRUE ) isSetNoExpo_MoreLogLabels_Y = kTRUE;
	}

	void SetLogz()
	{
		isLogZ = kTRUE;
	}

	void SetXRange(Double_t min, Double_t max)
	{
		LowerEdge_X = min;
		UpperEdge_X = max;
	}

	void SetYRange(Double_t min, Double_t max)
	{
		LowerEdge_Y = min;
		UpperEdge_Y = max;
	}

	void SetZRange(Double_t min, Double_t max)
	{
		LowerEdge_Z = min;
		UpperEdge_Z = max;
	}

	void SetRatioRange(Double_t min, Double_t max)
	{
		LowerEdge_Ratio = min;
		UpperEdge_Ratio = max;
	}

	void CanvasWithHistogramsRatioPlot(TH1D *h1, TH1D *h2,
										TString Name1, TString Name2, TString Name_Ratio,
										Int_t color1 = kBlack, Int_t color2 = kRed,
										Bool_t isFill1 = kFALSE, Bool_t isFill2 = kFALSE,
										TString DrawOp1 = "EP", TString DrawOp2 = "EPSAME")
	{
		c->cd();
		// -- Top Pad -- //
		//###TopPad = new TPad("TopPad", "TopPad", 0.01, 0.01, 0.99, 0.99);
		TopPad = new TPad("TopPad", "TopPad", 0.01, 0.3, 0.99, 0.99);
		TopPad->Draw();
		TopPad->cd();

		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		// -- ensure additional space at the bottom side for ratio plot -- //
		//TopPad->SetBottomMargin(0.00);//0.32, 0.00
		TopPad->SetRightMargin(0.05);

		if( isRatioPadAttached == kTRUE) TopPad->SetBottomMargin(0.00);
      // else TopPad->SetBottomMargin(0.05);

		TopPad->SetTopMargin(0.08); // added by Hyunchul

		h1->Draw(DrawOp1);
		h2->Draw(DrawOp2);
		//h1->Draw("AXISSAME");
		h1->Draw(DrawOp1+"SAME");

		// -- General Setting for both plots -- //
		h1->SetXTitle( TitleX );
		h1->SetYTitle( TitleY );
		h1->SetStats(kFALSE);
		h2->SetStats(kFALSE);

		// -- Setting for h1 -- //
		h1->SetLineColor(color1);
		h1->SetLineWidth(1);
		h1->SetMarkerColor(color1);
		h1->SetMarkerSize(1.5);
		h1->SetMarkerStyle(Markers[0]);//20
		if( isFill1 == kTRUE ) h1->SetFillColor(color1);
		else h1->SetFillColorAlpha(kWhite, 0);

		// -- Setting for h2 -- //
		h2->SetLineColor(color2);
		h2->SetLineWidth(1);
		h2->SetMarkerColor(color2);
		h2->SetMarkerSize(1.5);
		h2->SetMarkerStyle(Markers[1]);//20
		if( isFill2 == kTRUE ) h2->SetFillColor(color2);
		else h2->SetFillColorAlpha(kWhite, 0);

		// -- X-axis Setting -- //
		h1->GetXaxis()->SetLabelSize(0);
		h1->GetXaxis()->SetTitleSize(0);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h1->GetXaxis()->SetNoExponent(); h1->GetXaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_X == 0 && UpperEdge_X == 0) ) h1->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		h1->GetYaxis()->SetTitleSize(0.07);
		h1->GetYaxis()->SetTitleOffset(1.10);
		h1->GetYaxis()->SetLabelSize(0.05);
	
		if (isLogY) h1->GetYaxis()->SetRangeUser( 0.1*TMath::Min(h1->GetMinimum(), h2->GetMinimum()), 3.0*TMath::Max(h1->GetMaximum(), h2->GetMaximum()) );
      else h1->GetYaxis()->SetRangeUser(0, 1.1*TMath::Max(h1->GetMaximum(), h2->GetMaximum())) ;
		if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { h1->GetYaxis()->SetNoExponent(); h1->GetYaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_Y == 0 && UpperEdge_Y == 0) ) h1->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );

		// -- Add Legend -- //
		legend = new TLegend(Legend_x1, Legend_y1, Legend_x2, Legend_y2);
		legend->SetFillStyle(0);
		legend->SetBorderSize(0);
		if (LegendTextSize>0.0) gStyle->SetLegendTextSize(LegendTextSize);
		gStyle->SetLegendFont(LegendFontStyle);


		legend->AddEntry(h1, Name1);
		legend->AddEntry(h2, Name2);
		legend->Draw();


		// -- Bottom Pad -- //
		c->cd();
		BottomPad = new TPad("BottomPad","BottomPad",0.01,0.01,0.99,0.3);
		BottomPad->Draw();
		BottomPad->cd();

		BottomPad->SetBottomMargin(0.4);
		BottomPad->SetRightMargin(0.05);
		//BottomPad->SetLeftMargin(0.15);	
		if( isRatioPadAttached == kTRUE) BottomPad->SetTopMargin(0.00);

		if( isLogX == kTRUE ) gPad->SetLogx();


		// -- Make Ratio plot & Draw it -- //
		h_ratio = (TH1D*)h1->Clone();
		h_ratio->SetName("h_ratio");
		h1->Sumw2(); h2->Sumw2();
		h_ratio->Divide(h1, h2);
		h_ratio->Draw("EP");


		// -- General Setting -- //
		h_ratio->SetLineColor(kBlack);
		h_ratio->SetMarkerStyle(20);
		h_ratio->SetMarkerSize(1.5);//1
		h_ratio->SetMarkerColor(kBlack);
		h_ratio->SetStats(kFALSE);

		// -- X-axis Setting -- //		
		h_ratio->GetXaxis()->SetTitle( TitleX );
		h_ratio->GetXaxis()->SetTitleOffset( 0.9 );
		h_ratio->GetXaxis()->SetTitleSize( 0.2 );
		h_ratio->GetXaxis()->SetLabelColor(1);
		h_ratio->GetXaxis()->SetLabelFont(42);
		h_ratio->GetXaxis()->SetLabelOffset(0.007);
		h_ratio->GetXaxis()->SetLabelSize(0.15);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h_ratio->GetXaxis()->SetMoreLogLabels(); h_ratio->GetXaxis()->SetNoExponent(); }

		// -- Y-axis Setting -- //
		h_ratio->GetYaxis()->SetTitle( Name_Ratio );
		h_ratio->GetYaxis()->SetTitleOffset( 0.55 );//0.4
		h_ratio->GetYaxis()->SetTitleSize( 0.12 );
		h_ratio->GetYaxis()->SetLabelSize( 0.09 );
		h_ratio->GetYaxis()->SetRangeUser( RatioStandard-1+LowerEdge_Ratio, RatioStandard-1+UpperEdge_Ratio );

		// -- flat line = 1.00 -- //
		TF1 *f_line = new TF1("f_line", Form("%f",RatioStandard), -10000, 10000);//"1"
		f_line->SetLineColor(kRed);
		f_line->SetLineWidth(1);
		f_line->Draw("SAME");

		h_ratio->Draw("EPSAME");

      // CMS_lumi( TopPad, 111, 0 );
	}
	
   void CanvasWithMultipleHistogramsRatioPlot(vector<TH1D*> histos, vector<TString> Names, TString Name_Ratio="ratio",
										Int_t color1 = kBlack, Int_t color2 = kRed,
										Bool_t isFill1 = kFALSE, Bool_t isFill2 = kFALSE,
										TString DrawOp1 = "E", TString DrawOp2 = "HISTSAME",
                              bool dodiff = false)
	{
      if (histos.size()<2 || Names.size()!=histos.size()) return;
		c->cd();
		// -- Top Pad -- //
		//###TopPad = new TPad("TopPad", "TopPad", 0.01, 0.01, 0.99, 0.99);
		TopPad = new TPad("TopPad", "TopPad", 0.01, 0.3, 0.99, 0.99);
		TopPad->Draw();
		TopPad->cd();

		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		// -- ensure additional space at the bottom side for ratio plot -- //
		//TopPad->SetBottomMargin(0.00);//0.32, 0.00
		TopPad->SetRightMargin(0.05);

		if( isRatioPadAttached == kTRUE) TopPad->SetBottomMargin(0.00);
      // else TopPad->SetBottomMargin(0.05);

		TopPad->SetTopMargin(0.08); // added by Hyunchul

      double themin=1e99, themax=0;
      int i=0;
      for (auto h : histos) {
         if (i==0) {
            h->Draw(DrawOp1);
            h->SetXTitle( TitleX );
            h->SetYTitle( TitleY );
            h->SetStats(kFALSE);

            // -- Setting for h1 -- //
            h->SetLineColor(color1);
            h->SetLineWidth(1);
            h->SetMarkerColor(color1);
            h->SetMarkerSize(1.5);
            h->SetMarkerStyle(Markers[0]);//20
            if( isFill1 == kTRUE ) h->SetFillColor(color1);
            else h->SetFillColorAlpha(kWhite, 0);

            // -- X-axis Setting -- //
            h->GetXaxis()->SetLabelSize(0);
            h->GetXaxis()->SetTitleSize(0);
            if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h->GetXaxis()->SetNoExponent(); h->GetXaxis()->SetMoreLogLabels(); }
            if( !(LowerEdge_X == 0 && UpperEdge_X == 0) ) h->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );

            // -- Y-axis Setting -- //
            h->GetYaxis()->SetTitleSize(0.07);
            h->GetYaxis()->SetTitleOffset(1.10);
            h->GetYaxis()->SetLabelSize(0.05);

            if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { h->GetYaxis()->SetNoExponent(); h->GetYaxis()->SetMoreLogLabels(); }
            if( !(LowerEdge_Y == 0 && UpperEdge_Y == 0) ) h->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );

            h->Draw(DrawOp1);
         } else {
            // -- Setting for h2 -- //
            h->SetLineColor(Colors[i]);
            h->SetLineWidth(1);
            h->SetMarkerColor(Colors[i]);
            h->SetMarkerSize(1.5);
            h->SetMarkerStyle(Markers[1]);//20
            if( isFill2 == kTRUE ) h->SetFillColor(Colors[i]);
            else h->SetFillColorAlpha(kWhite, 0);
            h->SetStats(kFALSE);

            h->Draw(DrawOp2);
         }
         themin = TMath::Min(themin, h->GetMinimum());
         themax = TMath::Max(themax, h->GetMaximum());
         i++;
      }
      if (LowerEdge_Y == 0 && UpperEdge_Y == 0) {
         if (isLogY) histos[0]->GetYaxis()->SetRangeUser( 0.1*themin, 3.0*themax );
         else histos[0]->GetYaxis()->SetRangeUser(0, 1.1*themax) ;
      }
      histos[0]->Draw(DrawOp1+"SAME");

		// -- Add Legend -- //
		legend = new TLegend(Legend_x1, Legend_y1, Legend_x2, Legend_y2);
		legend->SetFillStyle(0);
		legend->SetBorderSize(0);
		if (LegendTextSize>0.0) gStyle->SetLegendTextSize(LegendTextSize);
		gStyle->SetLegendFont(LegendFontStyle);

      for (int i=0; i<histos.size(); i++) legend->AddEntry(histos[i], Names[i], "L");

		legend->Draw();

      TopPad->Update();

		// -- Bottom Pad -- //
		c->cd();
		BottomPad = new TPad("BottomPad","BottomPad",0.01,0.01,0.99,0.3);
		BottomPad->Draw();
		BottomPad->cd();

		BottomPad->SetBottomMargin(0.4);
		BottomPad->SetRightMargin(0.05);
      // BottomPad->SetLeftMargin(0.15);	
		if( isRatioPadAttached == kTRUE) BottomPad->SetTopMargin(0.00);

		if( isLogX == kTRUE ) gPad->SetLogx();


		// -- Make Ratio plot & Draw it -- //
      for (int i=1; i<histos.size(); i++) {
         h_ratio = (TH1D*)histos[0]->Clone();
         h_ratio->SetName(Form("h_ratio%d",i));
         // if (i==1) histos[0]->Sumw2(); 
         // histos[i]->Sumw2();
         if (!dodiff) h_ratio->Divide(histos[0], histos[i]);
         else {
            h_ratio->Add(histos[i],-1);
            h_ratio->Scale(-1);
         }
         if (i==1) h_ratio->Draw("HIST");
         else h_ratio->Draw("HISTSAME");


         // -- General Setting -- //
         h_ratio->SetLineColor(Colors[i]);
         h_ratio->SetMarkerStyle(20);
         h_ratio->SetMarkerSize(1.5);//1
         h_ratio->SetMarkerColor(Colors[i]);
         h_ratio->SetStats(kFALSE);

         // -- X-axis Setting -- //		
         h_ratio->GetXaxis()->SetTitle( TitleX );
         h_ratio->GetXaxis()->SetTitleOffset( 0.9 );
         h_ratio->GetXaxis()->SetTitleSize( 0.2 );
         h_ratio->GetXaxis()->SetLabelColor(1);
         h_ratio->GetXaxis()->SetLabelFont(42);
         h_ratio->GetXaxis()->SetLabelOffset(0.007);
         h_ratio->GetXaxis()->SetLabelSize(0.15);
         if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h_ratio->GetXaxis()->SetMoreLogLabels(); h_ratio->GetXaxis()->SetNoExponent(); }

         // -- Y-axis Setting -- //
         h_ratio->GetYaxis()->SetTitle( Name_Ratio );
         h_ratio->GetYaxis()->SetTitleOffset( 0.55 );//0.4
         h_ratio->GetYaxis()->SetTitleSize( 0.12 );
         h_ratio->GetYaxis()->SetLabelSize( 0.09 );
         h_ratio->GetYaxis()->SetRangeUser( RatioStandard-1+LowerEdge_Ratio, RatioStandard-1+UpperEdge_Ratio );

         if (i==1) {
            // -- flat line = 1.00 -- //
            TF1 *f_line = new TF1("f_line", Form("%f",RatioStandard), -10000, 10000);//"1"
            f_line->SetLineColor(kRed);
            f_line->SetLineWidth(1);
            f_line->Draw("SAME");
         }

         h_ratio->Draw("HISTSAME");
      }

      // CMS_lumi( TopPad, 111, 0 );
	}

	void CanvasWithHistogramsStackRatioPlot(TH1D *hdata, THStack *hstack, TH1D *hmctot,
										TString Name_Ratio,
										TString DrawOp1 = "EP", TString DrawOp2 = "SAME")
	{
		c->cd();
		// -- Top Pad -- //
		//###TopPad = new TPad("TopPad", "TopPad", 0.01, 0.01, 0.99, 0.99);
		TopPad = new TPad("TopPad", "TopPad", 0.01, 0.3, 0.99, 0.99);
		TopPad->Draw();
		TopPad->cd();

		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		// -- ensure additional space at the bottom side for ratio plot -- //
		//TopPad->SetBottomMargin(0.00);//0.32, 0.00
		TopPad->SetRightMargin(0.05);

		if( isRatioPadAttached == kTRUE) TopPad->SetBottomMargin(0.00);
      // else TopPad->SetBottomMargin(0.05);

		TopPad->SetTopMargin(0.08); // added by Hyunchul

		hdata->Draw(DrawOp1);
		hstack->Draw(DrawOp2);
      // hdata->Draw("AXISSAME");
      hdata->Draw(DrawOp1+"SAME");

		// -- General Setting for both plots -- //
		hdata->SetXTitle( TitleX );
		hdata->SetYTitle( TitleY );
		hdata->SetStats(kFALSE);
      // hstack->SetStats(kFALSE);

      // // -- Setting for hdata -- //
      // hdata->SetLineColor(color1);
      hdata->SetLineWidth(1);
      // hdata->SetMarkerColor(color1);
      hdata->SetMarkerSize(1.5);
      hdata->SetMarkerStyle(Markers[0]);//20
      // if( isFill1 == kTRUE ) hdata->SetFillColor(color1);
      // else hdata->SetFillColorAlpha(kWhite, 0);

      // // -- Setting for h2 -- //
      // h2->SetLineColor(color2);
      // h2->SetLineWidth(1);
      // h2->SetMarkerColor(color2);
      // h2->SetMarkerSize(1.5);
      // h2->SetMarkerStyle(Markers[1]);//20
      // if( isFill2 == kTRUE ) h2->SetFillColor(color2);
      // else h2->SetFillColorAlpha(kWhite, 0);

		// -- X-axis Setting -- //
		hdata->GetXaxis()->SetLabelSize(0);
		hdata->GetXaxis()->SetTitleSize(0);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { hdata->GetXaxis()->SetNoExponent(); hdata->GetXaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_X == 0 && UpperEdge_X == 0) ) hdata->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		hdata->GetYaxis()->SetTitleSize(0.07);
		hdata->GetYaxis()->SetTitleOffset(1.10);
		hdata->GetYaxis()->SetLabelSize(0.05);
	
		if (isLogY) hdata->GetYaxis()->SetRangeUser( 0.1*TMath::Min(hdata->GetMinimum(), hmctot->GetMinimum()), 3.0*TMath::Max(hdata->GetMaximum(), hmctot->GetMaximum()) );
      else hdata->GetYaxis()->SetRangeUser(0, 1.1*TMath::Max(hdata->GetMaximum(), hmctot->GetMaximum())) ;
		if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { hdata->GetYaxis()->SetNoExponent(); hdata->GetYaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_Y == 0 && UpperEdge_Y == 0) ) hdata->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );

		// -- Add Legend -- //
      legend = gPad->BuildLegend();
      // legend->SetFillStyle(0);
      legend->SetBorderSize(0);
      if (LegendTextSize>0.0) gStyle->SetLegendTextSize(LegendTextSize);
      gStyle->SetLegendFont(LegendFontStyle);
      legend->GetListOfPrimitives()->RemoveLast(); // remove last entry, which is a duplicate
      legend->Draw();
      gPad->Update();


		// -- Bottom Pad -- //
		c->cd();
		BottomPad = new TPad("BottomPad","BottomPad",0.01,0.01,0.99,0.3);
		BottomPad->Draw();
		BottomPad->cd();

		BottomPad->SetBottomMargin(0.4);
		BottomPad->SetRightMargin(0.05);
		//BottomPad->SetLeftMargin(0.15);	
		if( isRatioPadAttached == kTRUE) BottomPad->SetTopMargin(0.00);

		if( isLogX == kTRUE ) gPad->SetLogx();


		// -- Make Ratio plot & Draw it -- //
		h_ratio = (TH1D*)hdata->Clone();
		h_ratio->SetName("h_ratio");
		hdata->Sumw2(); hmctot->Sumw2();
		h_ratio->Divide(hdata, hmctot);
		h_ratio->Draw("EP");


		// -- General Setting -- //
		h_ratio->SetLineColor(kBlack);
		h_ratio->SetMarkerStyle(20);
		h_ratio->SetMarkerSize(1.5);//1
		h_ratio->SetMarkerColor(kBlack);
		h_ratio->SetStats(kFALSE);

		// -- X-axis Setting -- //		
		h_ratio->GetXaxis()->SetTitle( TitleX );
		h_ratio->GetXaxis()->SetTitleOffset( 0.9 );
		h_ratio->GetXaxis()->SetTitleSize( 0.2 );
		h_ratio->GetXaxis()->SetLabelColor(1);
		h_ratio->GetXaxis()->SetLabelFont(42);
		h_ratio->GetXaxis()->SetLabelOffset(0.007);
		h_ratio->GetXaxis()->SetLabelSize(0.15);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h_ratio->GetXaxis()->SetMoreLogLabels(); h_ratio->GetXaxis()->SetNoExponent(); }

		// -- Y-axis Setting -- //
		h_ratio->GetYaxis()->SetTitle( Name_Ratio );
		h_ratio->GetYaxis()->SetTitleOffset( 0.4 );//0.4
		h_ratio->GetYaxis()->SetTitleSize( 0.12 );
		h_ratio->GetYaxis()->SetLabelSize( 0.09 );
		h_ratio->GetYaxis()->SetRangeUser( RatioStandard-1+LowerEdge_Ratio, RatioStandard-1+UpperEdge_Ratio );

		// -- flat line = 1.00 -- //
		TF1 *f_line = new TF1("f_line", Form("%f",RatioStandard), -10000, 10000);//"1"
		f_line->SetLineColor(kRed);
		f_line->SetLineWidth(1);
		f_line->Draw("SAME");

		h_ratio->Draw("EPSAME");

      // CMS_lumi( TopPad, 111, 0 );
	}

	void CanvasWithThreeHistogramsRatioPlot(TH1D *h1, TH1D *h2, TH1D* h_ref, 
											TString Name1, TString Name2, TString Name_ref, TString Name_Ratio,
											Int_t color1 = kBlue, Int_t color2 = kGreen+1, Int_t color_ref = kRed,
											Bool_t isFill1 = kFALSE, Bool_t isFill2 = kFALSE, Bool_t isFill_ref = kFALSE,
											TString DrawOp1 = "EP", TString DrawOp2 = "EPSAME", TString DrawOp_ref = "EPSAME")
	{
		c->cd();
		// -- Top Pad -- //
		TopPad = new TPad("TopPad", "TopPad", 0.01, 0.01, 0.99, 0.99);
		TopPad->Draw();
		TopPad->cd();

		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		gPad->SetGridx(0);
		gPad->SetGridy(0);

		// -- ensure additional space at the bottom side for ratio plot -- //
		TopPad->SetBottomMargin(0.32);
		TopPad->SetRightMargin(0.05);

		h1->Draw(DrawOp1);
		h2->Draw(DrawOp2);
		h_ref->Draw(DrawOp_ref);

		// -- General Setting for both plots -- //
		h1->SetXTitle( TitleX );
		h1->SetYTitle( TitleY );
		h1->SetStats(kFALSE);
		h2->SetStats(kFALSE);
		h_ref->SetStats(kFALSE);

		// -- Setting for h1 -- //
		h1->SetLineColor(color1);
		h1->SetLineWidth(1);
		h1->SetMarkerColor(color1);
		h1->SetMarkerSize(1);
		h1->SetMarkerStyle(20);
		if( isFill1 == kTRUE ) h1->SetFillColor(color1);
		else h1->SetFillColorAlpha(kWhite, 0);

		// -- Setting for h2 -- //
		h2->SetLineColor(color2);
		h2->SetLineWidth(1);
		h2->SetMarkerColor(color2);
		h2->SetMarkerSize(1);
		h2->SetMarkerStyle(20);
		if( isFill2 == kTRUE ) h2->SetFillColor(color2);
		else h2->SetFillColorAlpha(kWhite, 0);

		// -- Setting for h_ref -- //
		h_ref->SetLineColor(color_ref);
		h_ref->SetLineWidth(1);
		h_ref->SetMarkerColor(color_ref);
		h_ref->SetMarkerSize(1);
		h_ref->SetMarkerStyle(20);
		if( isFill_ref == kTRUE ) h_ref->SetFillColor(color_ref);
		else h_ref->SetFillColorAlpha(kWhite, 0);

		// -- X-axis Setting -- //
		h1->GetXaxis()->SetLabelSize(0);
		h1->GetXaxis()->SetTitleSize(0);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h1->GetXaxis()->SetNoExponent(); h1->GetXaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_X == 0 && UpperEdge_X == 0) ) h1->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		h1->GetYaxis()->SetTitleSize(0.06);
		h1->GetYaxis()->SetTitleOffset(1.25);
		if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { h1->GetYaxis()->SetNoExponent(); h1->GetYaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_Y == 0 && UpperEdge_Y == 0) ) h1->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );

		// -- Add Legend -- //
		legend = new TLegend(Legend_x1, Legend_y1, Legend_x2, Legend_y2);
		legend->SetFillStyle(0);
		legend->SetBorderSize(0);
		legend->AddEntry(h_ref, Name_ref);
		legend->AddEntry(h1, Name1);
		legend->AddEntry(h2, Name2);
		legend->Draw();

		// -- Bottom Pad -- //
		BottomPad = new TPad("BottomPad","BottomPad",0.01,0.01,0.99,0.3);
		BottomPad->Draw();
		BottomPad->cd();

		BottomPad->SetBottomMargin(0.4);
		BottomPad->SetRightMargin(0.04);
		BottomPad->SetLeftMargin(0.15);	

		if( isLogX == kTRUE ) gPad->SetLogx();

		// -- Make Ratio plot & Draw it -- //
		h1->Sumw2(); h2->Sumw2(); h_ref->Sumw2();
		h_ratio1 = (TH1D*)h1->Clone();
		h_ratio1->SetName("h_ratio1");
		h_ratio1->Divide(h1, h_ref);

		h_ratio2 = (TH1D*)h1->Clone();
		h_ratio2->SetName("h_ratio2");
		h_ratio2->Divide(h2, h_ref);

		h_ratio1->Draw("EP");
		h_ratio1->Draw("EPSAME");

		// -- General Setting for 1st ratio plot -- //
		h_ratio1->SetLineColor(color1);
		h_ratio1->SetMarkerStyle(20);
		h_ratio1->SetMarkerSize(1);
		h_ratio1->SetMarkerColor(color1);
		h_ratio1->SetStats(kFALSE);

		// -- General Setting for 2nd ratio plot -- //
		h_ratio2->SetLineColor(color2);
		h_ratio2->SetMarkerStyle(20);
		h_ratio2->SetMarkerSize(1);
		h_ratio2->SetMarkerColor(color2);
		h_ratio2->SetStats(kFALSE);

		// -- X-axis Setting -- //		
		h_ratio1->GetXaxis()->SetTitle( TitleX );
		h_ratio1->GetXaxis()->SetTitleOffset( 0.9 );
		h_ratio1->GetXaxis()->SetTitleSize( 0.2 );
		h_ratio1->GetXaxis()->SetLabelColor(1);
		h_ratio1->GetXaxis()->SetLabelFont(42);
		h_ratio1->GetXaxis()->SetLabelOffset(0.007);
		h_ratio1->GetXaxis()->SetLabelSize(0.15);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h_ratio1->GetXaxis()->SetMoreLogLabels(); h_ratio1->GetXaxis()->SetNoExponent(); }

		// -- Y-axis Setting -- //
		h_ratio1->GetYaxis()->SetTitle( Name_Ratio );
		h_ratio1->GetYaxis()->SetTitleOffset( 0.4 );
		h_ratio1->GetYaxis()->SetTitleSize( 0.1);
		h_ratio1->GetYaxis()->SetLabelSize( 0.07 );
		h_ratio1->GetYaxis()->SetRangeUser( LowerEdge_Ratio, UpperEdge_Ratio );

		// -- flat line = 1.00 -- //
		TF1 *f_line = new TF1("f_line", "1", -10000, 10000);
		f_line->SetLineColor(kRed);
		f_line->SetLineWidth(1);
		f_line->Draw("SAME");

		h_ratio1->Draw("EPSAME");
		h_ratio2->Draw("EPSAME");
	}

	void CanvasWithThreeGraphsRatioPlot(TGraphAsymmErrors *g1, TGraphAsymmErrors *g2, TGraphAsymmErrors* g_ref, 
											TString Name1, TString Name2, TString Name_ref, TString Name_Ratio,
											Int_t color1 = kBlue, Int_t color2 = kGreen+1, Int_t color_ref = kRed,
											TString DrawOp1 = "5", TString DrawOp2 = "5", TString DrawOp_ref = "EP",
                                 bool refErrorAtOne = false)
	{
      double sizemod = 1;
      if (SizeMod > 0.) sizemod = SizeMod;
		c->cd();
		// -- Top Pad -- //
		TopPad = new TPad("TopPad", "TopPad", 0.01, 0.01, 0.99, 0.99);
		TopPad->Draw();
		TopPad->cd();

		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		gPad->SetGridx(0);
		gPad->SetGridy(0);

		// -- ensure additional space at the bottom side for ratio plot -- //
		TopPad->SetBottomMargin(0.32);
		TopPad->SetRightMargin(0.05);
		TopPad->SetTopMargin(0.08); // added by Hyunchul

		g1->Draw("A" + DrawOp1);
		g2->Draw(DrawOp2);
		g_ref->Draw(DrawOp_ref);

		// -- General Setting for both plots -- //
      TH1F *haxes = g1->GetHistogram();
		haxes->SetXTitle( TitleX );
		haxes->SetYTitle( TitleY );

		// -- Setting for g1 -- //
		g1->SetLineColor(color1);
		g1->SetLineWidth(1);
		g1->SetMarkerColor(color1);
		g1->SetMarkerSize(1*sizemod);
		g1->SetMarkerStyle(20);
		g1->SetFillColorAlpha(kWhite, 0);

		// -- Setting for g2 -- //
		g2->SetLineColor(color2);
		g2->SetLineWidth(1);
		g2->SetMarkerColor(color2);
		g2->SetMarkerSize(1*sizemod);
		g2->SetMarkerStyle(20);
		g2->SetFillColorAlpha(kWhite, 0);

		// -- Setting for g_ref -- //
		g_ref->SetLineColor(color_ref);
		g_ref->SetLineWidth(1);
		g_ref->SetMarkerColor(color_ref);
		g_ref->SetMarkerSize(1*sizemod);
		g_ref->SetMarkerStyle(20);
		g_ref->SetFillColorAlpha(kWhite, 0);

		// -- X-axis Setting -- //
		haxes->GetXaxis()->SetLabelSize(0);
		haxes->GetXaxis()->SetTitleSize(0);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { haxes->GetXaxis()->SetNoExponent(); haxes->GetXaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_X == 0 && UpperEdge_X == 0) ) haxes->GetXaxis()->SetLimits( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		g1->GetYaxis()->SetTitleSize(0.06*sizemod);
		g1->GetYaxis()->SetTitleOffset(1.25/sizemod);
		if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { g1->GetYaxis()->SetNoExponent(); g1->GetYaxis()->SetMoreLogLabels(); }
		if( !(LowerEdge_Y == 0 && UpperEdge_Y == 0)) g1->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );

		// -- Add Legend -- //
		legend = new TLegend(Legend_x1, Legend_y1, Legend_x2, Legend_y2);
		legend->SetFillStyle(0);
		legend->SetBorderSize(0);
		legend->AddEntry(g_ref, Name_ref);
		legend->AddEntry(g1, Name1);
		legend->AddEntry(g2, Name2);
		legend->Draw();

// update the full thing
       TopPad->RedrawAxis();
       TopPad->Update();

		// -- Bottom Pad -- //
		BottomPad = new TPad("BottomPad","BottomPad",0.01,0.01,0.99,0.3);
		BottomPad->Draw();
		BottomPad->cd();

		BottomPad->SetBottomMargin(0.4);
		if (sizemod>1.) BottomPad->SetBottomMargin(0.45);
		BottomPad->SetRightMargin(0.04);
		BottomPad->SetLeftMargin(0.15);	

		if( isLogX == kTRUE ) gPad->SetLogx();

		// -- Make Ratio plot & Draw it -- //
		g_ratio1 = (TGraphAsymmErrors*)g1->Clone();
		MakeRatioGraph(g_ratio1, g1, g_ref, refErrorAtOne);
		g_ratio1->Draw("A" + DrawOp1);
		g_ratio1->SetName("g_ratio1");

		g_ratio2 = (TGraphAsymmErrors*)g2->Clone();
		MakeRatioGraph(g_ratio2, g2, g_ref, refErrorAtOne);
		g_ratio2->Draw(DrawOp2);
		g_ratio2->SetName("g_ratio2");

      if (refErrorAtOne) {
         g_ratio_refAtOne = (TGraphAsymmErrors*) g_ref->Clone();
         MakeRatioGraph(g_ratio_refAtOne, g_ref, g_ref, true);
         g_ratio_refAtOne->Draw(DrawOp_ref);
         g_ratio_refAtOne->SetName("g_ratio_refAtOne");
      }

      // g_ratio1->Draw("EP");

		// -- General Setting for 1st ratio plot -- //
		g_ratio1->SetLineColor(color1);
		g_ratio1->SetMarkerStyle(20);
		g_ratio1->SetMarkerSize(1*sizemod);
		g_ratio1->SetMarkerColor(color1);

		// -- General Setting for 2nd ratio plot -- //
		g_ratio2->SetLineColor(color2);
		g_ratio2->SetMarkerStyle(20);
		g_ratio2->SetMarkerSize(1*sizemod);
		g_ratio2->SetMarkerColor(color2);

		// -- X-axis Setting -- //		
      haxes =g_ratio1->GetHistogram();
		haxes->GetXaxis()->SetTitle( TitleX );
		haxes->GetXaxis()->SetTitleOffset( 0.88 );
		haxes->GetXaxis()->SetTitleSize( 0.2);//*sizemod );
		haxes->GetXaxis()->SetLabelColor(1);
		haxes->GetXaxis()->SetLabelFont(42);
		haxes->GetXaxis()->SetLabelOffset(0.007*sizemod);
		haxes->GetXaxis()->SetLabelSize(0.15*sizemod);
      // special case for phistar
      if (TString(g1->GetName()).Contains("phistar") || TString(g2->GetName()).Contains("phistar") || TString(g_ref->GetName()).Contains("phistar")) haxes->GetXaxis()->SetLabelSize(0.12*sizemod);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { haxes->GetXaxis()->SetMoreLogLabels(); haxes->GetXaxis()->SetNoExponent(); }
		if( !(LowerEdge_X == 0 && UpperEdge_X == 0) ) haxes->GetXaxis()->SetLimits( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		g_ratio1->GetYaxis()->SetTitle( Name_Ratio );
		g_ratio1->GetYaxis()->SetTitleOffset( 0.4 );
		if (sizemod > 1) g_ratio1->GetYaxis()->SetTitleOffset( 0.25 );
		g_ratio1->GetYaxis()->SetTitleSize( 0.1*sizemod);
		g_ratio1->GetYaxis()->SetLabelSize( 0.07*sizemod );
		g_ratio1->GetYaxis()->SetRangeUser( LowerEdge_Ratio, UpperEdge_Ratio );

		// -- flat line = 1.00 -- //
		TF1 *f_line = new TF1("f_line", "1", -10000, 10000);
		f_line->SetLineColor(kRed);
		f_line->SetLineWidth(1);
		f_line->Draw("SAME");

      if (refErrorAtOne) g_ratio_refAtOne->Draw(DrawOp_ref);
      g_ratio1->Draw(DrawOp1);
      g_ratio2->Draw(DrawOp2);

      if (refErrorAtOne) {
         // legend
         double xl1=0.23, yl1=0.82, xl2=0.93, yl2=0.92;
         double dxl = sizemod*(xl2-xl1), dyl = sizemod*(yl2-yl1), dxl0 = xl2-xl1;
         TLegend *tleg_ratio = new TLegend(xl1-(dxl-dxl0)/2.,yl2-dyl,xl2+(dxl-dxl0)/2.,yl2);
         tleg_ratio->SetFillColor(0);
         tleg_ratio->SetBorderSize(0);
         tleg_ratio->SetNColumns(3);
         tleg_ratio->AddEntry(g_ratio_refAtOne,"Data (stat. + syst.)","lp");
         tleg_ratio->AddEntry(g_ratio1,"CT14","f");
         tleg_ratio->AddEntry(g_ratio2,"CT14+EPPS16","f");
         tleg_ratio->Draw();
      }

// update the full thing
       BottomPad->RedrawAxis();
       BottomPad->Update();

      // CMS_lumi( TopPad, 111, 0 );
	}

	void CanvasWithMultipleHistograms(vector< TH1D* > Histos, vector< TString > Names, TString DrawOp = "EP")
	{
		Int_t nHist = (Int_t)Histos.size();
		Int_t nColors = (Int_t)Colors.size();
		if( nHist > nColors )
		{
			cout << "# histograms > # colors! ... add more colors: MyCanvas->Colors.push_back( 'Color' )" << endl;
			return;
		}

		c->cd();
		// -- Top Pad -- //
		TopPad = new TPad("TopPad", "TopPad", 0.01, 0.01, 0.99, 0.99);
		TopPad->Draw();
		TopPad->cd();


		TopPad->SetRightMargin(0.05);
		TopPad->SetTopMargin(0.08); // added by Hyunchul
		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		legend = new TLegend(Legend_x1, Legend_y1, Legend_x2, Legend_y2);
		legend->SetFillStyle(0);
		legend->SetBorderSize(0);

		//###
		double maxval=0.0;
		double minval=0.0;
		for(Int_t i_hist=0; i_hist<nHist; i_hist++){
			std::cout << "i_hist : " << i_hist << " , Max: " << Histos[i_hist]->GetMaximum() << " , Min: " << Histos[i_hist]->GetMinimum() << std::endl; 
			if (i_hist==0) {maxval=Histos[i_hist]->GetMaximum();minval=Histos[i_hist]->GetMinimum();}
			else if (maxval<Histos[i_hist]->GetMaximum()) maxval=Histos[i_hist]->GetMaximum();
			else if (minval>Histos[i_hist]->GetMaximum()) minval=Histos[i_hist]->GetMinimum();
		}
				Int_t realhistid=0;

		for(Int_t i_hist=0; i_hist<nHist; i_hist++)
		{
			TH1D *h = Histos[i_hist];
			TH1D *hpre;
			if (i_hist!=0) hpre=Histos[i_hist-1]; else hpre=Histos[i_hist];

			if (i_hist==0 || h!=hpre) {
			Int_t color = Colors[realhistid];
			Int_t marker = Markers[realhistid];


			realhistid++;
			h->Draw(DrawOp+"SAME");

			// -- Axis Setting: It is enough to do on the first histogram -- //
			if( i_hist == 0 )
			{
				h->SetXTitle( TitleX );
				h->SetYTitle( TitleY );

				// -- X-axis Setting -- //
				h->GetXaxis()->SetTitleSize(0.06);
				h->GetXaxis()->SetTitleOffset(0.9);
				h->GetXaxis()->SetLabelSize(0.04);
				if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h->GetXaxis()->SetNoExponent(); h->GetXaxis()->SetMoreLogLabels(); }
				if( !(LowerEdge_X == 0 && UpperEdge_X == 0) ) h->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );

				// -- Y-axis Setting -- //
				h->GetYaxis()->SetTitleSize(0.06);
				h->GetYaxis()->SetTitleOffset(1.20);
				h->GetYaxis()->SetLabelSize(0.04);
				if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { h->GetYaxis()->SetNoExponent(); h->GetYaxis()->SetMoreLogLabels(); }
				if( !(LowerEdge_Y == 0 && UpperEdge_Y == 0) ) h->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );
				else h->GetYaxis()->SetRangeUser( minval*0.5, maxval*1.2 );
			}

			h->SetStats(kFALSE);
			h->SetLineColor(color);
			h->SetLineWidth(1);
			h->SetMarkerColor(color);
			h->SetMarkerSize(1.5);//1
			h->SetMarkerStyle(marker);//20
			h->SetFillColorAlpha(kWhite, 0);
			}
		   if (i_hist==0 || h!=hpre) legend->AddEntry( h, Names[i_hist] );
			else legend->AddEntry( (TObject*)0, Names[i_hist], "");

			//if (i_hist == 0) h->Draw(DrawOp); else h->Draw(DrawOp+"SAME");
		}
		if (LegendTextSize>0.0) gStyle->SetLegendTextSize(LegendTextSize);
		gStyle->SetLegendFont(LegendFontStyle);


		legend->Draw();

      // CMS_lumi( TopPad, 111, 0 );//added by Hyunchul
	}

	void CanvasWithMultipleGraphs(vector< TGraphAsymmErrors* > Graphs, vector< TString > Names, TString DrawOp = "EP")
	{
		Int_t nGraphs = (Int_t)Graphs.size();
		Int_t nColors = (Int_t)Colors.size();
		if( nGraphs > nColors )
		{
			cout << "# Graphs > # colors! ... add more colors: MyCanvas->Colors.push_back( 'Color' )" << endl;
			return;
		}

		c->cd();

		gPad->SetRightMargin(0.05);
		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		legend = new TLegend(Legend_x1, Legend_y1, Legend_x2, Legend_y2);
		legend->SetFillStyle(0);
		legend->SetBorderSize(0);

		for(Int_t i_graph=0; i_graph<nGraphs; i_graph++)
		{
			TGraphAsymmErrors *g = Graphs[i_graph];
			Int_t color = Colors[i_graph];

			if( i_graph == 0 )
				g->Draw(DrawOp+"A");
			else
				g->Draw(DrawOp+"SAME");

			// -- Axis Setting: It is enough to do on the first graph -- //
			if( i_graph == 0 )
			{
				g->GetXaxis()->SetTitle( TitleX );
				g->GetYaxis()->SetTitle( TitleY );

				// -- X-axis Setting -- //
				if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { g->GetXaxis()->SetNoExponent(); g->GetXaxis()->SetMoreLogLabels(); }
				if( LowerEdge_X != 0 || UpperEdge_X != 0 ) g->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );

				// -- Y-axis Setting -- //
				g->GetYaxis()->SetTitleSize(0.06);
				g->GetYaxis()->SetTitleOffset(1.25);
				if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { g->GetYaxis()->SetNoExponent(); g->GetYaxis()->SetMoreLogLabels(); }
				if( LowerEdge_Y != 0 || UpperEdge_Y != 0 ) g->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );
			}

			g->SetLineColor(color);
			g->SetLineWidth(1);
			g->SetMarkerColor(color);
			g->SetMarkerSize(1);
			g->SetMarkerStyle(20);
			g->SetFillColorAlpha(kWhite, 0);

			legend->AddEntry( g, Names[i_graph] );

		}
		legend->Draw();

		
      // CMS_lumi( c, 111, 0 );
	}

	void CanvasWithGraphRatioPlot(TGraphAsymmErrors *g1, TGraphAsymmErrors *g2,
									TString Name1, TString Name2, TString Name_Ratio,
									Int_t color1 = kBlack, Int_t color2 = kRed,
									TString DrawOp1 = "EP", TString DrawOp2 = "EPSAME",
                           bool dodiff = false)
	{
		c->cd();
		// -- Top Pad -- //
		TopPad = new TPad("TopPad", "TopPad", 0.01, 0.01, 0.99, 0.99);
		TopPad->Draw();
		TopPad->cd();

		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();


		// -- ensure additional space at the bottom side for ratio plot -- //
		TopPad->SetBottomMargin(0.32);
		TopPad->SetRightMargin(0.05);

		g1->Draw(DrawOp1+"A");
		g2->Draw(DrawOp2);
		g1->Draw(DrawOp1);

		// -- Setting for g1 -- //
		g1->SetLineColor(color1);
		g1->SetLineWidth(1);
		g1->SetMarkerColor(color1);
		g1->SetMarkerSize(1);
		g1->SetMarkerStyle(20);
		g1->SetFillColorAlpha(kWhite, 0);

		// -- Setting for g2 -- //
		g2->SetLineColor(color2);
		g2->SetLineWidth(1);
		g2->SetMarkerColor(color2);
		g2->SetMarkerSize(1);
		g2->SetMarkerStyle(20);
		g2->SetFillColorAlpha(color2, 1);

		// -- X-axis Setting -- //
		g1->GetXaxis()->SetTitle( TitleX );
		g1->GetXaxis()->SetLabelSize(0);
		g1->GetXaxis()->SetTitleSize(0);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { g1->GetXaxis()->SetNoExponent(); g1->GetXaxis()->SetMoreLogLabels(); }
		if( LowerEdge_X != 0 || UpperEdge_X != 0 ) g1->GetXaxis()->SetLimits( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		g1->GetYaxis()->SetTitle( TitleY );
		g1->GetYaxis()->SetTitleSize(0.06);
		g1->GetYaxis()->SetTitleOffset(1.25);
		if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { g1->GetYaxis()->SetNoExponent(); g1->GetYaxis()->SetMoreLogLabels(); }
		if( LowerEdge_Y != 0 || UpperEdge_Y != 0 ) g1->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );

		// -- Add Legend -- //
		legend = new TLegend(Legend_x1, Legend_y1, Legend_x2, Legend_y2);
		legend->SetFillStyle(0);
		legend->SetBorderSize(0);
		legend->AddEntry(g1, Name1);
		legend->AddEntry(g2, Name2);
		legend->Draw();

      TopPad->Update();


		// -- Bottom Pad -- //
		BottomPad = new TPad("BottomPad","BottomPad",0.01,0.01,0.99,0.3);
		BottomPad->Draw();
		BottomPad->cd();

		BottomPad->SetBottomMargin(0.4);
		BottomPad->SetRightMargin(0.05);
      // BottomPad->SetLeftMargin(0.15);	
		if( isRatioPadAttached == kTRUE) BottomPad->SetTopMargin(0.00);

		if( isLogX == kTRUE ) gPad->SetLogx();

		// -- Make Ratio plot & Draw it -- //
		g_ratio = (TGraphAsymmErrors*)g1->Clone();
      if (!dodiff) MakeRatioGraph(g_ratio, g1, g2);
      else MakeDiffGraph(g_ratio, g1, g2, true);
		g_ratio->Draw(DrawOp2+"A");

		// -- General Setting -- //
		g_ratio->SetLineColor(color2);
		g_ratio->SetLineWidth(1);
		g_ratio->SetMarkerColor(color2);
		g_ratio->SetMarkerSize(1);
		g_ratio->SetMarkerStyle(20);
		g_ratio->SetFillColorAlpha(color2, 1);
      // g_ratio->SetLineColor(kBlack);
      // g_ratio->SetMarkerStyle(20);
      // g_ratio->SetMarkerSize(1);
      // g_ratio->SetMarkerColor(kBlack);

		// -- X-axis Setting -- //		
		g_ratio->GetXaxis()->SetTitle( TitleX );
		g_ratio->GetXaxis()->SetTitleOffset( 0.9 );
		g_ratio->GetXaxis()->SetTitleSize( 0.2 );
		g_ratio->GetXaxis()->SetLabelColor(1);
		g_ratio->GetXaxis()->SetLabelFont(42);
		g_ratio->GetXaxis()->SetLabelOffset(0.007);
		g_ratio->GetXaxis()->SetLabelSize(0.15);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { g_ratio->GetXaxis()->SetMoreLogLabels(); g_ratio->GetXaxis()->SetNoExponent(); }
		if( LowerEdge_X != 0 || UpperEdge_X != 0 ) g_ratio->GetXaxis()->SetLimits( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		g_ratio->GetYaxis()->SetTitle( Name_Ratio );
		g_ratio->GetYaxis()->SetTitleOffset( 0.4 );
		g_ratio->GetYaxis()->SetTitleSize( 0.1);
		g_ratio->GetYaxis()->SetLabelSize( 0.07 );
		g_ratio->GetYaxis()->SetRangeUser( LowerEdge_Ratio, UpperEdge_Ratio );

		// -- flat line = 1.00 -- //
		TF1 *f_line = new TF1("f_line", "1", -10000, 10000);
		f_line->SetLineColor(kAzure+1);
		f_line->SetLineWidth(1);
		f_line->Draw("SAME");

		g_ratio->Draw("PSAME");		

      // CMS_lumi( TopPad, 111, 0 );
	}

	void MakeDiffGraph(TGraphAsymmErrors *g_diff, TGraphAsymmErrors *g1, TGraphAsymmErrors *g2, bool ignoreErrorsFirst = false)
	{
		g_diff->Set(0); // -- Remove all points (reset) -- //

		Int_t NPoints = g1->GetN();
		for(Int_t i_p=0; i_p<NPoints; i_p++)
		{
			// -- Get g1 point -- //
			Double_t x1, y1;
			g1->GetPoint(i_p, x1, y1);
			Double_t error1 = ReturnLargerValue( g1->GetErrorYhigh(i_p), g1->GetErrorYlow(i_p) );

			// -- Get g2 point -- //
			Double_t x2, y2;
			g2->GetPoint(i_p, x2, y2);
			Double_t error2 = ReturnLargerValue( g2->GetErrorYhigh(i_p), g2->GetErrorYlow(i_p) );

			Double_t diff;
			Double_t diff_error;
         // -- calculate diff & error -- //
         diff = y1 - y2;
         if (ignoreErrorsFirst) diff_error = error2;
         else diff_error = sqrt(pow(error1,2)+pow(error2,2));

			// -- Set Central value -- //
			g_diff->SetPoint(i_p, x1, diff);

			// -- Set the error -- //
			Double_t error_XLow = g1->GetErrorXlow(i_p);
			Double_t error_Xhigh = g1->GetErrorXhigh(i_p);
			g_diff->SetPointError(i_p, error_XLow, error_Xhigh, diff_error, diff_error);
		}
	}

	void MakeRatioGraph(TGraphAsymmErrors *g_ratio, TGraphAsymmErrors *g1, TGraphAsymmErrors *g2, bool ignoreErrorsDenominator = false)
	{
		g_ratio->Set(0); // -- Remove all points (reset) -- //

		Int_t NPoints = g1->GetN();
		for(Int_t i_p=0; i_p<NPoints; i_p++)
		{
			// -- Get g1 point -- //
			Double_t x1, y1;
			g1->GetPoint(i_p, x1, y1);
			Double_t error1 = ReturnLargerValue( g1->GetErrorYhigh(i_p), g1->GetErrorYlow(i_p) );

			// -- Get g2 point -- //
			Double_t x2, y2;
			g2->GetPoint(i_p, x2, y2);
			Double_t error2 = ReturnLargerValue( g2->GetErrorYhigh(i_p), g2->GetErrorYlow(i_p) );

			Double_t ratio;
			Double_t ratio_error;
			if(y1 != 0 && error1 != 0 && y2 != 0 && error2 != 0)
			{
				// -- calculate ratio & error -- //
				ratio = y1 / y2;
				ratio_error = Error_PropagatedAoverB(y1, error1, y2, error2);
			}
			else if( y1 != 0 && y2 != 0 && (error1 == 0 || error2 == 0) )
			{
				ratio = y1 / y2;
				ratio_error = 0;
			}
			else
			{
				ratio = 0;
				ratio_error = 0;
			}

			// -- Set Central value -- //
			g_ratio->SetPoint(i_p, x1, ratio);

			// -- Set the error -- //
			Double_t error_XLow = g1->GetErrorXlow(i_p);
			Double_t error_Xhigh = g1->GetErrorXhigh(i_p);
			g_ratio->SetPointError(i_p, error_XLow, error_Xhigh, ratio_error, ratio_error);

         if (ignoreErrorsDenominator && ratio != 0) {
            g_ratio->SetPointError(i_p, error_XLow, error_Xhigh, g1->GetErrorYlow(i_p) / y2, g1->GetErrorYhigh(i_p) / y2);
         }
		}
	}

	void CanvasWithOneHistogram(TH1D *h, TString DrawOp = "EP", Int_t color = kRed)
	{
		c->cd();

		gPad->SetRightMargin(0.05);
		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();

		h->Draw(DrawOp+"SAME");

		h->SetXTitle( TitleX );
		h->SetYTitle( TitleY );

		// -- X-axis Setting -- //
		h->GetXaxis()->SetTitleSize(0.06);
		h->GetXaxis()->SetTitleOffset(0.9);
		h->GetXaxis()->SetLabelSize(0.06);
		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h->GetXaxis()->SetNoExponent(); h->GetXaxis()->SetMoreLogLabels(); }
		if( LowerEdge_X != 0 || UpperEdge_X != 0 ) h->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );

		// -- Y-axis Setting -- //
		h->GetYaxis()->SetTitleSize(0.06);
		h->GetYaxis()->SetTitleOffset(1.25);
		h->GetYaxis()->SetLabelSize(0.06);
		if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { h->GetYaxis()->SetNoExponent(); h->GetYaxis()->SetMoreLogLabels(); }
		if( LowerEdge_Y != 0 || UpperEdge_Y != 0 ) h->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );

		h->SetStats(kFALSE);
		h->SetLineColor(color);
		h->SetLineWidth(1);
		h->SetMarkerColor(color);
		h->SetMarkerSize(1);
		h->SetMarkerStyle(20);
		h->SetFillColorAlpha(kWhite, 0);
	}

	void CanvasWith2DHistogram( TH2D *_h_2D, TString DrawOp="COLZTEXT")
	{
		// gStyle->Reset();
		// gStyle->SetPalette(1);
		TH2D* h_2D = (TH2D*)_h_2D->Clone();


		if( DoTranspose )
			h_2D = this->Transpose(h_2D);

		
		c->cd();
		gPad->SetLeftMargin(0.14);
		gPad->SetRightMargin(0.15);//0.12 (Hyunchul)
		gPad->SetTopMargin(0.08);// 0.03 (Hyunchul)
		gPad->SetBottomMargin(0.12);// 0.10 (Hyunchul)
		// gPad->SetLeftMargin(0.12);
		// gPad->SetRightMargin(0.15);

		if( isLogX == kTRUE ) gPad->SetLogx();
		if( isLogY == kTRUE ) gPad->SetLogy();
		if( isLogZ == kTRUE ) gPad->SetLogz();


		h_2D->Draw(DrawOp);


		h_2D->SetStats(kFALSE);
		h_2D->SetXTitle(TitleX);
		h_2D->SetYTitle(TitleY);


		h_2D->GetYaxis()->SetNoExponent();
		h_2D->GetYaxis()->SetMoreLogLabels();
		h_2D->GetYaxis()->SetTitleOffset(2);
      if (LowerEdge_Z<UpperEdge_Z) h_2D->GetZaxis()->SetRangeUser(LowerEdge_Z, UpperEdge_Z);
		// h_2D->SetMinimum(LowerEdge_Z);
		// h_2D->SetMaximum(UpperEdge_Z);

		TPaletteAxis *palette = (TPaletteAxis*)h_2D->GetListOfFunctions()->FindObject("palette");
		if( palette != NULL )
		{
			// the following lines moe the paletter. Choose the values you need for the position.
			palette->SetX1NDC(0.885);

			palette->SetX2NDC(0.87);
			palette->SetY1NDC(0.10);
			palette->SetY2NDC(0.97);
			gPad->Modified();
			gPad->Update();
		}

		if( isSetNoExpo_MoreLogLabels_X == kTRUE ) { h_2D->GetXaxis()->SetNoExponent(); h_2D->GetXaxis()->SetMoreLogLabels(); }
		else if ( isSetNoExpo_MoreLogLabels_X == kFALSE ) { h_2D->GetXaxis()->SetNoExponent(kFALSE); h_2D->GetXaxis()->SetMoreLogLabels(kFALSE); } 
		if( LowerEdge_X != 0 || UpperEdge_X != 0 ) h_2D->GetXaxis()->SetRangeUser( LowerEdge_X, UpperEdge_X );
		if( isSetNoExpo_MoreLogLabels_Y == kTRUE ) { h_2D->GetYaxis()->SetNoExponent(); h_2D->GetYaxis()->SetMoreLogLabels(); }
		else if ( isSetNoExpo_MoreLogLabels_Y == kFALSE ) { h_2D->GetYaxis()->SetNoExponent(kFALSE); h_2D->GetYaxis()->SetMoreLogLabels(kFALSE); } 
		if( LowerEdge_Y != 0 || UpperEdge_Y != 0 ) h_2D->GetYaxis()->SetRangeUser( LowerEdge_Y, UpperEdge_Y );
	}

	TH2D* Transpose( TH2D* h_2D )
	{
		TH2D* h_2D_Transposed = (TH2D*)h_2D->Clone();
		h_2D_Transposed->SetDirectory(0);

		Int_t nBin_X = h_2D->GetNbinsX();
		Int_t nBin_Y = h_2D->GetNbinsY();

		if(nBin_X != nBin_Y )
		{
			printf("(nBin_X, nBin_Y) = (%d, %d): this is not squared matrix! ... transpose for this matrix is not provided by this function\n", nBin_X, nBin_Y);
			return NULL;
		}

		for(Int_t iter_x=0; iter_x<nBin_X; iter_x++)
		{
			Int_t i_binX = iter_x+1;
			for(Int_t iter_y=0; iter_y<nBin_Y; iter_y++)
			{
				Int_t i_binY = iter_y+1;

				Double_t value_before = h_2D->GetBinContent(i_binX, i_binY);

				h_2D_Transposed->SetBinContent(i_binY, i_binX, value_before);
			}
		}

		return h_2D_Transposed;
	}

	void PrintCanvas()
	{
		TString CanvasName = c->GetName();
		c->SaveAs(CanvasName+".pdf");
		c->SaveAs(CanvasName+".png");
      // c->SaveAs(CanvasName+".root");
	}

	void PrintCanvas_C()
	{
		TString CanvasName = c->GetName();
		c->SaveAs(CanvasName+".C");
	}

   static void CreateGradientColorTable() {
      // better for the correlation matrix
      const Int_t Number = 3;
      Double_t Red[Number]    = { 0.00, 1.00, 1.00};
      Double_t Green[Number]  = { 0.00, 1.00, 0.00};
      Double_t Blue[Number]   = { 1.00, 1.00, 0.00};
      Double_t Length[Number] = { 0.00, 0.50, 1.00 };
      Int_t nb=50;
      TColor::CreateGradientColorTable(Number,Length,Red,Green,Blue,nb);
   }

protected:
	Double_t Error_PropagatedAoverB(Double_t A, Double_t sigma_A, Double_t B, Double_t sigma_B)
	{
		Double_t ratio_A = (sigma_A) / A;
		Double_t ratio_B = (sigma_B) / B;

		Double_t errorSquare = ratio_A * ratio_A + ratio_B * ratio_B;

		return (A/B) * sqrt(errorSquare);
	}

	Double_t ReturnLargerValue(Double_t a, Double_t b)
	{
		if( a > b )
			return a;
		else
			return b;
	}

};
