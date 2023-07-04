
import ROOT
import os
import argparse
import yaml
import math
from Style import AtlasStyle
from Label import ATLASLabel, myText
 
parser = argparse.ArgumentParser()
parser.add_argument('configfile', type=str, help='input config file')
parser.add_argument('--ratiopercent', type=float, default = 20, help='percent from 1 shown on ratio plot')
args = parser.parse_args()
configfile = args.configfile
ratiopercent = args.ratiopercent

ROOT.TH1.SetDefaultSumw2(True)
c1 = ROOT.TCanvas()
style = AtlasStyle()
ROOT.gROOT.SetStyle( style.GetName() )
ROOT.gROOT.ForceStyle()
ROOT.TGaxis.SetMaxDigits(3)
ROOT.gStyle.SetPalette(1)

with open(configfile, 'r') as stream:
    #Setup
    config = yaml.load(stream)
    inputpath = config['inputpath']
    outputpath = config['outputpath']
    selection = config['selection']
    selectiontex = config['selectiontex']
    selectiontexplus = config['selectiontexplus']
    selectiontexminus = config['selectiontexminus']
    energytag = config['energytag']
    L1= float(config['luminosity'])

    if not os.path.exists(outputpath):
        os.makedirs(outputpath)
    
    f = ROOT.TFile.Open("%s/%s" % (inputpath,config['Data']['filelist'][0]), 'read') 
    h_cutflow = f.Get('%s/%sCutFlow' % (selection, selection))
    cutstring = str(h_cutflow.GetSize() - 3)
    histlist = []
    for k in f.Get(selection).GetListOfKeys():
        if (k.GetName().endswith(cutstring) and k.GetClassName() == 'TH1F'):
            histname = k.GetName()
            histname = histname[:-(len(cutstring)+4)]
            histlist.append(histname)
    f.Close()
    
    #Begin Plotting
    for hist in histlist:
        f = ROOT.TFile.Open("%s/%s" % (inputpath,config['Data']['filelist'][0]), 'read')
        h_temp = f.Get('%s/%s_cut%s' % (selection,hist,cutstring)).Clone()
        h_temp.SetDirectory(0)
        h_temp.Reset()
        f.Close()
        h_data = h_temp.Clone()
        h_mc = h_temp.Clone()
        h_stack = ROOT.THStack("h_stack","h_stack")

        leg=ROOT.TLegend(0.,00,1.0,1.0)
        
        for i in config['Data']['filelist']:
            f = ROOT.TFile.Open("%s/%s" % (inputpath,i), 'read')
            h = f.Get('%s/%s_cut%s' % (selection,hist,cutstring)).Clone()
            h_data.Add(h)
            
        if (len(config['MonteCarlo']) !=0):
            for mc in reversed(config['MonteCarlo']):
                name = mc['name']
                h_sum = h_temp.Clone()
                h_sum.SetDirectory(0)
                for filename in mc['filelist']:
                    if (filename != "false"):
                        f = ROOT.TFile.Open("%s/%s" % (inputpath,filename), 'read')
                        h_lumi = f.Get('GLOBAL/h_mcLumi')
                        L2 = h_lumi.GetBinContent(1)*(10**(9))
                        Scaler = (L1/L2)
                        h = f.Get('%s/%s_cut%s' % (selection,hist,cutstring)).Clone()
                        h.Scale(Scaler)
                        h_sum.Add(h)
                        f.Close()
                label= mc['label']
                rootcol= int(mc['rootcol'])
                h_sum.SetFillColor(rootcol)        
                h_sum.SetLineColor(1)
                h_mc.Add(h_sum)
                h_stack.Add(h_sum)

        histKeys = h_stack.GetHists()
        keySize =  histKeys.GetSize()        
        leg.AddEntry(h_data, 'Data', 'PE')
        for i in reversed(range(0,keySize)):
            leg.AddEntry(histKeys[i],  str(config['MonteCarlo'][keySize-i-1]['label']), 'F')
                
        h_ratio = h_data.Clone("h_ratio")
        h_ratio.Divide(h_mc)
        h_ratio.Sumw2()
        h_mc_error = h_mc.Clone("h_mc_error")
        h_mc_error.Divide(h_mc)
        h_mc_error.Sumw2()

        pad1=ROOT.TPad("pad1","pad1",0,0.22,1.0,1.0)
        pad1.SetBottomMargin(0.1)
        pad1.Draw()
        pad1.cd()
        h_data.SetMinimum(0.1)
        h_data.Draw('EP')
        
        #Crude Attempt at Sensible plotting..... 
        totL = 0
        totR = 0
        totM = 0        
        for i in range(1,(2*h_data.GetNbinsX()/5)+1):
            totL = totL + h_data.GetBinContent(i)
        for i in range((2*h_data.GetNbinsX()/5)+1,3*h_data.GetNbinsX()/5+1):
            totM = totM + h_data.GetBinContent(i)
        for i in range(3*h_data.GetNbinsX()/5+1,h_data.GetNbinsX()+1):
            totR = totR + h_data.GetBinContent(i)
            
        if (totL>totM+totR and abs((totL-totM-totR)/(totL+totR+totM)) > 0.7):
            h_data.SetMaximum(1.1*h_data.GetMaximum())        
            ATLASLabel(0.56, 0.85, "Internal")
            if ('plus' in hist):
                myText(0.56, 0.79, selectiontexplus)
            elif ('minus' in hist):
                myText(0.56, 0.79, selectiontexminus)
            else:
                myText(0.56, 0.79, selectiontex)
            myText(0.56, 0.73, "%s, %s pb^{-1}" % (energytag,  (float(L1)/(10**(12))))) 
            padL = ROOT.TPad("padL","padL",0.80,0.73,0.92,0.92)
            leg.SetNColumns(1)
        elif (totR>totL+totM and abs((totR-totM-totL)/(totL+totR+totM)) > 0.7):
            h_data.SetMaximum(1.1*h_data.GetMaximum())        
            ATLASLabel(0.56, 0.85, "Internal")
            if ('plus' in hist):
                myText(0.56, 0.79, selectiontexplus)
            elif ('minus' in hist):
                myText(0.56, 0.79, selectiontexminus)
            else:
                myText(0.56, 0.79, selectiontex)
            myText(0.56, 0.73, "%s, %s pb^{-1}" % (energytag,  (float(L1)/(10**(12))))) 
            padL = ROOT.TPad("padL","padL",0.80,0.73,0.92,0.92)
            leg.SetNColumns(1)
        else:
            h_data.SetMaximum(1.35*h_data.GetMaximum())        
            ATLASLabel(0.2, 0.85, "Internal")
            if ('plus' in hist):
                myText(0.2, 0.79, selectiontexplus)
            elif ('minus' in hist):
                myText(0.2, 0.79, selectiontexminus)
            else:
                myText(0.2, 0.79, selectiontex)
            myText(0.2, 0.73, "%s, %s pb^{-1}" % (energytag,  (float(L1)/(10**(12)))))
            padL = ROOT.TPad("padL","padL",0.70,0.77,0.92,0.92)
            leg.SetNColumns(2)
            
        #Formatting From Here on     

        leg.SetBorderSize(0)
        leg.SetFillStyle(0)
        leg.SetTextSize(0.1)        
        
        h_data.GetYaxis().SetTitle("Entries")
        h_data.GetXaxis().SetLabelSize(0)
        h_stack.Draw('HIST SAME')
        h_data.Draw('EP SAME')
        
        ROOT.gPad.RedrawAxis()
        c1.cd()
        padL.SetTopMargin(0)
        padL.SetBottomMargin(0)
        padL.Draw()
        padL.cd()
        leg.Draw()

        c1.cd()
        pad2 = ROOT.TPad("pad2","pad2",0,0.02,1.0,0.28)
        pad2.SetTopMargin(0.1)
        pad2.SetBottomMargin(0.4)
        pad2.Draw()
        pad2.cd()
        pad2.SetGridy()

        h_mc_error.GetXaxis().SetTitleSize(0.15)
        h_mc_error.GetXaxis().SetLabelSize(0.1)
        h_mc_error.GetYaxis().SetNdivisions(505)
        h_mc_error.GetYaxis().SetTitle("Data/MC   ")
        h_mc_error.GetYaxis().SetTitleOffset(0.3)
        h_mc_error.GetYaxis().SetTitleSize(0.1)
        h_mc_error.GetYaxis().SetLabelSize(0.1)
        h_mc_error.GetYaxis().SetRangeUser(1-ratiopercent/100.,1+ratiopercent/100.)
        h_mc_error.SetFillColor(ROOT.kGray)                                                                       
        h_mc_error.SetMarkerSize(0)
        
        h_mc_error.Draw("E2")
        h_ratio.Draw("PE,same")

        c1.Print("%s/%s_%s.pdf" % (outputpath,hist,energytag))

        pad1.cd()
        ROOT.gPad.SetLogy(1)
        h_data.SetMaximum(500*h_data.GetMaximum())        
        ROOT.gPad.RedrawAxis()
        
        c1.Print("%s/%s_%s_log.pdf" % (outputpath,hist,energytag))

        ROOT.gPad.SetLogy(0)
        ROOT.gPad.RedrawAxis()
        c1.Clear()
        
