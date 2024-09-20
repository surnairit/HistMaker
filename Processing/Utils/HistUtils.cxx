#include "HistUtils.h"

#include <iostream>

#include "TH1.h"

TH2D* HistUtils::Convert1DTo2D(TFile* file, std::string name) {
    if (!file || !file->IsOpen())
        return NULL;
    TH1D* h1 = (TH1D*)file->Get(name.c_str());
    if (!h1)
        return NULL;

    // Create a 2D histogram with 1 bin in the Y-axis
    TH2D* h2 = NULL;
    // Get the number bins of the original histo (for variable bin width)
    const TArrayD* xbins = h1->GetXaxis()->GetXbins();
    int nbinsX = xbins->GetSize() - 1;
    if (nbinsX > 0) {
        h2 = new TH2D("h2", "2D Histogram with one Y bin", nbinsX,
                      xbins->GetArray(), 1, -4, 4);
    } else {  // fixed bin size
        nbinsX = h1->GetNbinsX();
        double xMin = h1->GetXaxis()->GetXmin();
        double xMax = h1->GetXaxis()->GetXmax();

        h2 = new TH2D("h2", "2D Histogram with one Y bin", nbinsX, xMin, xMax,
                      1, -4, 4);
    }

    // Fill the 2D histogram with the content of the 1D histogram
    for (int i = 0; i <= nbinsX + 1; i++) {
        double content = h1->GetBinContent(i);
        double x = h1->GetBinCenter(i);
        int bin = h2->FindBin(x, 1);

        // Fill the 2D histogram, placing all content in the single Y-axis
        // bin
        h2->SetBinContent(bin, content);
    }

    // Return the newly created 2D histogram
    return h2;
}
