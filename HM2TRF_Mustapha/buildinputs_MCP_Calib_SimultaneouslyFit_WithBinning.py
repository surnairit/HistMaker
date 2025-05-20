#!/usr/bin/env python

import os, sys, glob
from optparse import OptionParser
import tools
import numpy as np
import ROOT
import re

mznom = 91.1876
widthnom = 2.49
histdir = 'ZmumuSelection'
thehist = "mllGeV_cut7"
histname = histdir+'/'+thehist
mclumi=139e3


thehist_2D = "mllGeV_ZpT_cut7"
histname_2D = histdir+'/'+thehist_2D

histdir_emu = 'emuSelection'
thehist_emu = "mllGeV_cut7"
histname_emu = histdir_emu+'/'+thehist_emu


histdir_pdf='ZmumuSelection_WeightVariations'
PDF_HIST= "mllGeV_cut7_CT18NLO_0"
PDF_HIST_name=histdir_pdf+'/'+PDF_HIST


totalLumi201516=36.24e3
lumi = {"y2015": 3.24e3, "y2016": 33.40e3, "y2017": 44.63e3, "y2018":58.79e3}
dlumi = {y: 10e-2 for y in lumi.keys()} # dummy flat 10% for now
years = []
year="2018"

def parse_args():
   description="A utility to generate the inputs to TRExFitter (ROOT files and master config) from the output of HistMaker."
   parser = OptionParser(description=description)
   parser.add_option("-a", "--analysis", 
         dest="analysis", default="ZmassAnalysis",
         help="desired analysis", metavar="ANALYSIS")
   parser.add_option("-c", "--channel", 
         dest="channel", default="zmumu",
         help="desired channel", metavar="CHANNEL")
   parser.add_option("-i", "--indir", 
         dest="indir", default="",
         help="input directory", metavar="PATH")
   parser.add_option("-o", "--outdir", 
         dest="outdir", default="./",
         help="output directory", metavar="PATH")
   parser.add_option("--lumifactor", 
         dest="lumifactor", default=-1., type="float",
         help="lumi factor (to be applied to all MC samples)", metavar="LUMIFACTOR")
   parser.add_option("-l", "--lumi", 
         dest="lumi", default=-1., type="float",
         help="luminosity (in pb-1)", metavar="LUMI")
   parser.add_option("--xsecfile", 
         dest="xsecfile", default="../Scripts/PMGxsecDB_mc16.txt", type="str",
         help="path to file containing sample cross sections", metavar="XSECFILE")
   parser.add_option("--histname",
         dest="thehist", default=thehist, type="str",
         help="Histogram to read (default: "+thehist+")")
   parser.add_option("--mclumi",
         dest="mclumi", default=mclumi, type="float",
         help="Lumi which was used to normalise input MC histos, in pb-1 (default: "+str(mclumi)+")")
   parser.add_option("--year",
         dest="year", default="2018", type="str",
         help="Put the year you want to proccess")

   return parser.parse_args()

if __name__ == "__main__":
   (options, args) = parse_args()
   print(options)

   if options.thehist != "":
      thehist = options.thehist
      histname = histdir+'/'+thehist

   if options.lumi>0 and options.lumifactor>0:
      print("ERROR you can't provide both lumi and lumifactor.")
      sys.exit(0)

   year = options.year
   options.indir ="/eos/user/m/mbiyabi/Mustapha_PDFS/"
      
   sigfilename = "Signal_CT18NLO_"+year+".root"    
   ztautaufilename = "MC_ztautau_"+year+".root"
   dibosonfilename = "MC_diboson_"+year+".root"
   ttbarfilename = "MC_ttbar_"+year+".root"

  ## EMU Selections:
   ttbarfilename_EMU = "ttbar_EMU.root"
   dibosonfilename_EMU = "diboson_EMU.root"
   tautaufilename_EMU = "ztautau_EMU.root"

   # import ROOT only now to avoid interference with OptionParser
   from ROOT import TFile, TH1D
   from configfile import ConfigFile

   outdir_inputs = options.outdir + "/Inputs_MCP_Simultaneously__Binning__"+year
   os.makedirs(outdir_inputs)

   ######################################
   # first check which years to process #
   ######################################
   datadir = options.indir + "/" + options.analysis + "_" + options.channel + "_DATA_13TeV"
   datadir_nominal = datadir + "/Nominal"
   datasets = ["y2015", "y2016", "y2017", "y2018"]
   for d in datasets:
      files = glob.glob(options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_DATA_13TeV/Nominal/"+"Data_"+year+".root")
      if len(files) > 1:
         print("ERROR, found %d files for dataset %s" % (len(files), d))
         sys.exit(-1)
      if len(files)==0:
         continue
      f = files[0]
      tf = TFile(f)
      hist = tf.Get(histname)
      if hist.GetEntries()==0:
         continue
      years.append(d)
   ## account for lumi options here: we'll rescale the default lumis as needed
   totallumi = 0
   for d in years:
      totallumi = totallumi + lumi[d]
   if options.lumifactor>0:
      lumi = {y: lumi[y]*options.lumifactor for y in years}
   elif options.lumi>0:
      lumi = {y: lumi[y]*options.lumi/totallumi for y in years}

   mclumi = options.mclumi
   
   ########################
   # init the config file #
   ########################
   histnames = {
    "zmumu": "ZmumuSelection/mllGeV_cut7",  
    "emu": "emuSelection/mllGeV_cut7"   
}

   cf = ConfigFile(histnames=histnames, outdir_inputs=outdir_inputs, mclumi=mclumi, lumi={thehist: totallumi})
   #cf = ConfigFile(histname=histname, outdir_inputs=outdir_inputs, mclumi=mclumi, lumi={thehist: totallumi})
   cf.buildJobSection()
   cf.buildFitSection()
   cf.buildMorphingSection()
   cf.buildRegionSection(thehist)

   ###############
   # add samples #
   ###############
   ## DATA
   tfdata = TFile(outdir_inputs+"/Data.root","RECREATE")
   hdata = None
   for d in years:
      files = glob.glob(options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_DATA_13TeV/Nominal/"+"Data_"+year+".root")
      #print("file len",len(files))
      if len(files) > 1:
         print("ERROR, found %d files for dataset %s" % (len(files), d))
         sys.exit(-1)
      if len(files)==0:
         continue
         
      f = files[0]
      tf = TFile(f)
      hist = tf.Get(histname)
      hist.SaveAs(outdir_inputs + '/' + d + '.root', 'RECREATE')

      tfdata.cd()
      if hdata:
         #hdata.Add(hist)
         print("This does nothing")
      else:
         hdata = hist.Clone(thehist)

   tfdata.Write()
   tfdata.Close()

   ## Binning in Z-pT : data
   histnom_data_2D = tf.Get(histname_2D)
   output_file_Bining_Data = f"{outdir_inputs}/pT_Binning_Data.root"
   output_tf_Bins = ROOT.TFile(output_file_Bining_Data,"RECREATE")
   pt_bins = [0, 20, 40, 60, 80, 120, 300]
   for i in range(len(pt_bins) - 1):
        pt_low = pt_bins[i]
        pt_high = pt_bins[i + 1]
    # Find bin range in Y-axis (pT) of the 2D histogram
        y_axis = histnom_data_2D.GetYaxis()
        bin_low = y_axis.FindBin(pt_low + 1e-5)
        bin_high = y_axis.FindBin(pt_high - 1e-5)
    # Project mll for this pT bin
        hist_mll = histnom_data_2D.ProjectionX(
              f"mll_pt_Data_{pt_low:.0f}_{pt_high:.0f}",
               bin_low, bin_high, "e"                 
        )
        hist_name = f"mll_pt_Data_{pt_low:.0f}_{pt_high:.0f}"
        hist_mll.Write()
        sample_name = f"pt_{pt_low}_{pt_high}"
        cf.addGenericSection(
            "Sample",
            "\""+tools.strip_filename(output_file_Bining_Data),
            Type="DATA",
            Title=f'"Data{pt_low:.0f}_{pt_high:.0f}"',
            HistoFile= "\""+tools.strip_filename(output_file_Bining_Data)+"\"",  
            HistoName=f'"{hist_name}"',           
        )
   
   ### DATA FOR Emu Selections :
   tfdata_EMU = TFile(outdir_inputs+"/Data_EMU.root","RECREATE")
   hdata_emu = None
   for d in years:
       files_EMU = glob.glob(options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_DATA_13TeV/Nominal/"+"Data_EMU.root")
       print("file len",len(files_EMU))
       if len(files_EMU) > 1:
          print("ERROR, found %d files for dataset %s" % (len(files_EMU), d))
          sys.exit(-1)
       if len(files_EMU)==0:
          continue
       f = files_EMU[0]
       tf = TFile(f)
       hist = tf.Get(histname_emu)
       hist.SaveAs(outdir_inputs + '/' + d + '_emu' + '.root', 'RECREATE')
       tfdata_EMU.cd()
       if hdata_emu:
           print("This does nothing")
       else:
           hdata_emu = hist.Clone(thehist)

   tfdata_EMU.Write()
   tfdata_EMU.Close() 

   ##Same Sign Files
   ss_data = options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_ss_DATA_13TeV/Nominal/"+"Data_ss_"+year+".root"
   file = TFile(ss_data)
   hist_ss_data = file.Get(histname_2D)
   output_file_Bining_Data_ss = f"{outdir_inputs}/pT__Data_ss_Binning.root"
   output_tf_Bins_Data_ss = ROOT.TFile(output_file_Bining_Data_ss,"RECREATE")

  
   ## SIGNAL
   sigsamples = []
   mcdir_nominal=options.indir
   sigfilename = mcdir_nominal+"ZmassAnalysis_zmumu_MC_13TeV_"+year+"/Nominal/MC_"+year+".root"
   files = glob.glob(options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/MC_"+year+".root")
   if len(files) != 1:
      print("ERROR, found %d files for nominal signal" % len(files))
      sys.exit(-1)
   f = files[0]
   histvars = {}
   tf = TFile(f)
   #histname
   histnom_1D = tf.Get(histname)
   histnom = tf.Get(histname_2D)
  
   ## Binning in Z-pT Signal Nominal:
   output_file_Bining = f"{outdir_inputs}/pT_Binning.root"
   output_tf_Bins = ROOT.TFile(output_file_Bining,"RECREATE")
   pt_bins = [0, 20, 40, 60, 80, 120, 300]
   for i in range(len(pt_bins) - 1):
        pt_low = pt_bins[i]
        pt_high = pt_bins[i + 1]
    # Find bin range in Y-axis (pT) of the 2D histogram
        y_axis = histnom.GetYaxis()
        bin_low = y_axis.FindBin(pt_low + 1e-5)   
        bin_high = y_axis.FindBin(pt_high - 1e-5)
    # Project mll for this pT bin
        hist_mll = histnom.ProjectionX(
              f"mll_pt_{pt_low:.0f}_{pt_high:.0f}",  
               bin_low, bin_high, "e"                 
        )
        hist_name = f"mll_pt_{pt_low:.0f}_{pt_high:.0f}"
        hist_mll.Write()  
        sample_name = f"pt_{pt_low}_{pt_high}"
        
        cf.addGenericSection(
            "Sample",
            "\""+tools.strip_filename(output_file_Bining)+"\"",
            Type="SIGNAL",
            Title=f'"Zmumu_{pt_low:.0f}_{pt_high:.0f}"',
            FillColor="2",
            LineColor="2",
            HistoFile= "\""+tools.strip_filename(output_file_Bining)+"\"",  
            HistoName=f'"{hist_name}"',           
        )   


   ## Xsec From Histos (NormVariations):
   histvars_2 = {}
   td2 = tf.Get(histdir+"_NormVariations")
   histvarnames_2 = [h2.GetName() for h2 in td2.GetListOfKeys()]
   histvarnames_2 = [hn2 for hn2 in histvarnames_2]

   for hn2 in histvarnames_2:
       histvars_2[hn2] = tf.Get(histdir + '_NormVariations/' + hn2)

   ## Zmumu Xsec : 
       if hn2 == "mllGeV_cut7_Xsec_up_Zmumu":
          zmumu_Xsec_Up = histvars_2[hn2]
       elif hn2 == "mllGeV_cut7_Xsec_down_Zmumu":
          zmumu_Xsec_Down = histvars_2[hn2]

   ## Luminosity : 
       if hn2 == "mllGeV_cut7_Lumi_up_Zmumu":
          zmumu_Lim_Up = histvars_2[hn2]
       elif hn2 == "mllGeV_cut7_Lumi_down_Zmumu":
          zmumu_Lim_Down = histvars_2[hn2]

   output_file = f"{outdir_inputs}/Lumi_XSec_output.root"
   output_tf = ROOT.TFile(output_file, "RECREATE")

# Write the selected histograms to the file
   if 'zmumu_Xsec_Up' in locals():
       zmumu_Xsec_Up.Write("mllGeV_cut7_Xsec_up_Zmumu")

   if 'zmumu_Xsec_Down' in locals():
       zmumu_Xsec_Down.Write("mllGeV_cut7_Xsec_down_Zmumu")

   if 'zmumu_Lim_Up' in locals():
       zmumu_Lim_Up.Write("mllGeV_cut7_Lumi_up_Zmumu")

   if 'zmumu_Lim_Down' in locals():
       zmumu_Lim_Down.Write("mllGeV_cut7_Lumi_down_Zmumu")

# Close the output file
   output_tf.Close()

   ## Bining in Z-Pt (Morphing) :
   def process_pt_bins(hist_2D,file_name, massvar, widthvar):
    output_file = f"{file_name}"
    with ROOT.TFile(output_file, "RECREATE") as output_tf:
        pt_bins = [0, 20, 40, 60, 80, 120, 300]
        for i in range(len(pt_bins) - 1):
            pt_low = pt_bins[i]
            pt_high = pt_bins[i + 1]
            y_axis = hist_2D.GetYaxis()
            bin_low = y_axis.FindBin(pt_low + 1e-5)
            bin_high = y_axis.FindBin(pt_high - 1e-5)
            hist_name = f"mll_pt_{pt_low:.0f}_{pt_high:.0f}"  # 
            #print("hist name : ", hist_name)
            hist_mll = hist_2D.ProjectionX(hist_name, bin_low, bin_high, "e")
            hist_mll.Write()
            # TRExFitter configuration
            cf.addGenericSection(
                "Sample",
                "\""+tools.strip_filename(output_file)+"\"",
                Type="GHOST",
                Title=f'"({pt_low} < p_T < {pt_high})"',
                FillColor="2",
                LineColor="2",
                HistoFile="\""+tools.strip_filename(output_file)+"\"",
                HistoName=f'"{hist_name}"',
                Template="mz:"+str(massvar)+",wz:"+str(widthvar)
            )   
   td = tf.Get(histdir+"_WeightVariations")
   histvarnames = [h.GetName() for h in td.GetListOfKeys()]
   histvarnames = [hn for hn in histvarnames]
  
   filtered_histvarnames_two = [
     hn_2D for hn_2D in histvarnames
     if "mllGeV_ZpT_cut7_dM" in hn_2D 
   ]

   h_var_2D ={}
   for hn_2D in filtered_histvarnames_two:
       h_var_2D[hn_2D] = tf.Get(histdir + '_WeightVariations/' + hn_2D)
   
   for hn_2D, h2 in h_var_2D.items():
       h2.Add(histnom)  ## 2D hist
       filename_2D = outdir_inputs+'/'+hn_2D[hn_2D.find('dM'):]+'.root'
       print("the File name is ",hn_2D[hn_2D.find('dM'):])
       mznomva = mznom + 0.001*int(hn_2D[hn_2D.find('dM')+2:hn_2D.find('_',hn_2D.find('dM'))])
       widthnomva = widthnom + 0.001*int(hn_2D[hn_2D.find('dG')+2:hn_2D.find('_',hn_2D.find('dG'))]) 
       process_pt_bins(h2,filename_2D,mznomva,widthnomva)  # Pass single histogram

   
   ## Reweight : Without Binning (Original)    
   filtered_histvarnames = [
     hn for hn in histvarnames
     if "mllGeV_cut7_dM" in hn
   ]
   for hn in filtered_histvarnames:
       histvars[hn] = tf.Get(histdir + '_WeightVariations/' + hn)
 
   histnom_1D.SaveAs(outdir_inputs+'/zmumu_nom.root', 'RECREATE')
   sigsamples.append("zmumu_nom")

   for hn, h in histvars.items():
      h.Add(histnom_1D)
      h.SetName(thehist)
      filename = outdir_inputs+'/zmumu_nom_'+hn[hn.find('dM'):]+'.root'
      h.SaveAs(filename)
      mznomvar = mznom + 0.001*int(hn[hn.find('dM')+2:hn.find('_',hn.find('dM'))])
      widthnomvar = widthnom + 0.001*int(hn[hn.find('dG')+2:hn.find('_',hn.find('dG'))])
      cf.addGenericSection("Sample", "\"zmumu_"+hn[hn.find('dM'):]+"\"",      
            Type="GHOST",
            Title="\"Z #rightarrow #mu#mu\"",
            FillColor="2",
            LineColor="2",
            HistoFile="\""+tools.strip_filename(filename)+"\"",
            Template="mz:"+str(mznomvar)+",wz:"+str(widthnomvar))
      sigsamples.append("zmumu_"+hn[hn.find('dM'):]+hn[hn.find('dG'):])
   # write nominal last
   cf.addGenericSection("Sample", "\"zmumu_nom\"",
         Type="SIGNAL",
         Title="\"Z #to #mu#mu\"",
         FillColor="2",
         LineColor="2",
         HistoFile="\"zmumu_nom\"",
         Template="mz:"+str(mznom)+",wz:"+str(widthnom))

   ## BACK TO DATA
   cf.addGenericSection("Sample", "\"Data\"",
         Type="DATA",
         Title="\"Data "+d[3:]+"\"",
         HistoFile="\"Data\"")

   ## BACKGROUNDS
   # Ztautau
   bkgfilename = glob.glob(options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+ztautaufilename)
   doztautau = cf.addBkg("ztautau", bkgfilename[0],
         Type="BACKGROUND",
         Title="\"Z #rightarrow #tau#tau\"",
         FillColor="3",
         LineColor="3",
         HistoFile="ztautau_nom",
         HistoName="zmumu")  
   
   f_tautau = bkgfilename[0]
   histvars_tautau = {}
   tf_tautau = TFile(f_tautau)

   td_tautau = tf_tautau.Get(histdir+"_NormVariations")
 
   histvarnames_tautau = [h_tautau.GetName() for h_tautau in td_tautau.GetListOfKeys()]
   histvarnames_tautau = [h_tautau for h_tautau in histvarnames_tautau]

   for h_tautau in histvarnames_tautau:
       histvars_tautau[h_tautau] = tf_tautau.Get(histdir + '_NormVariations/' + h_tautau)

       if h_tautau == "mllGeV_cut7_Xsec_up_ztautau":
           tautau_Xsec_Up = histvars_ttbar[h_tautau]
       elif h_tautau == "mllGeV_cut7_Xsec_down_ztautau":
           tautau_Xsec_Down = histvars_tautau[h_tautau]

   output_tautau_Xsec = f"{outdir_inputs}/XSec_tautau_output.root"
   output_tautau_Xsec = ROOT.TFile(output_tautau_Xsec, "RECREATE")

   if 'tautau_Xsec_Up' in locals():
      tautau_Xsec_Up.Write("mllGeV_cut7_Xsec_up_ztautau")
   if 'tautau_Xsec_Down' in locals():
      tautau_Xsec_Down.Write("mllGeV_cut7_Xsec_down_ztautau")

   output_tautau_Xsec.Close()

   bkgfilename = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+tautaufilename_EMU
   #hist = bkgfilename.Get(histname_emu)
   tf = TFile(bkgfilename)  # Open the ROOT file
   hist_ztautau = tf.Get(histname_emu) 
   doztautau_emu = cf.addBkg("ztautau_emu", bkgfilename,
         Type="BACKGROUND",
         Title="\"Z #rightarrow #tau#tau\"",
         FillColor="3",
         LineColor="3",
         HistoFile="ztautau_nom_emu",
         HistoName="emu")        

   bkgfilename_tt = glob.glob(options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+ttbarfilename)
   dott = cf.addBkg("ttbar", bkgfilename_tt[0],
         Type="BACKGROUND",
         Title="\"ttbar\"",
         FillColor="4",
         LineColor="4",
         HistoFile="ttbar",
         HistoName="zmumu")
   f_ttbar = bkgfilename_tt[0]
   histvars_ttbar = {}
   tf_ttbar = TFile(f_ttbar)

   td_ttbar = tf_ttbar.Get(histdir+"_NormVariations")
   histvarnames_ttbar = [h_ttbar.GetName() for h_ttbar in td_ttbar.GetListOfKeys()]
   histvarnames_ttbar = [h_ttbar for h_ttbar in histvarnames_ttbar]
   
   for h_ttbar in histvarnames_ttbar:
       histvars_ttbar[h_ttbar] = tf_ttbar.Get(histdir + '_NormVariations/' + h_ttbar)
       if h_ttbar == "mllGeV_cut7_Xsec_up_ttbar":
           ttbar_Xsec_Up = histvars_ttbar[h_ttbar]
       elif h_ttbar == "mllGeV_cut7_Xsec_down_ttbar":
           ttbar_Xsec_Down = histvars_ttbar[h_ttbar]

   output_ttbar_Xsec = f"{outdir_inputs}/XSec_ttbar_output.root"
   output_ttbar_Xsec = ROOT.TFile(output_ttbar_Xsec, "RECREATE")

   if 'ttbar_Xsec_Up' in locals():
      ttbar_Xsec_Up.Write("mllGeV_cut7_Xsec_up_ttbar")
   if 'ttbar_Xsec_Down' in locals():
      ttbar_Xsec_Down.Write("mllGeV_cut7_Xsec_down_ttbar")
   output_ttbar_Xsec.Close()


   bkgfilename = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+ttbarfilename_EMU

   doztautau_emu = cf.addBkg("ttbar_emu", bkgfilename,
         Type="BACKGROUND",
         Title="\" ttbar_emu\"",
         FillColor="4",
         LineColor="4",
         HistoFile="ttbar_emu",
         HistoName="emu")
  
   bkgfilename_dib = glob.glob(options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+dibosonfilename)

   doWW = cf.addBkg("diboson", bkgfilename_dib[0],
         Type="BACKGROUND",
         Title="\"diboson\"",
         FillColor="5",
         LineColor="5",
         HistoFile="diboson",
         HistoName="zmumu")  

   bkgfilename = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+dibosonfilename_EMU

   doWW_emu = cf.addBkg("diboson_emu", bkgfilename,
         Type="BACKGROUND",
         Title="\"diboson_emu\"",
         FillColor="4",
         LineColor="4",
         HistoFile="diboson_emu", 
         HistoName="emu")  # Get the correct histogram name
  
   dobb=False
   docc=False

   ################
   # norm factors #
   ################
   cf.buildNormFactorSectionMass()
   cf.buildNormFactorSectionWidth()
   cf.buildNormFactorSectionXsec([sigsamples[0]])

   ###############
   # systematics #
   ###############
      ## Lumi_XSec_output.root
   cf.addGenericSection("Systematic", "\"Lumi\"",
             Title="\"Luminosity\"",
             Type="HISTO",
             Samples="all",
             HistoFileUp="\"Lumi_XSec_output\"",
             HistoFileDown="\"Lumi_XSec_output\"",
             HistoNameUp="\"mllGeV_cut7_Lumi_up_Zmumu\"",
             HistoNameDown="\"mllGeV_cut7_Lumi_down_Zmumu\"",
             SubCategory="Lumi")


   cf.addGenericSection("Systematic", "\"ZmumuXsec\"",
             Title="\"ZmumuXsec\"",
             Type="HISTO",
             Samples="all",
             HistoFileUp="\"Lumi_XSec_output\"",
             HistoFileDown="\"Lumi_XSec_output\"",
             HistoNameUp= "\"mllGeV_cut7_Xsec_up_Zmumu\"",
             HistoNameDown="\"mllGeV_cut7_Xsec_down_Zmumu\"",
             SubCategory="XSec_Zmumu")

   cf.addGenericSection("Systematic", "\"ttbarXsec\"",
             Title="\"ttbarXsec\"",
             Type="HISTO",
             Samples="all",
             HistoFileUp="\"XSec_ttbar_output\"",
             HistoFileDown="\"XSec_ttbar_output\"",
             HistoNameUp= "\"mllGeV_cut7_Xsec_up_ttbar\"",
             HistoNameDown= "\"mllGeV_cut7_Xsec_down_ttbar\"",
             SubCategory="XSec_tt")

   cf.addGenericSection("Systematic", "\"ztautauXsec\"",
             Title="\"ztautauXsec\"",
             Type="HISTO",
             Samples="all",
             HistoFileUp="\"XSec_Ztautau_output\"",
             HistoFileDown="\"XSec_Ztautau_output\"",
             HistoNameUp= "\"mllGeV_cut7_Xsec_up_ztautau\"",
             HistoNameDown= "\"mllGeV_cut7_Xsec_down_ztautau\"",
             SubCategory="XSec_ztautau")

   #########################
   # write the config file #
   #########################
   cf.dump(options.outdir + '/mzFit_Simultaneously_Binning_'+year+'.config')


