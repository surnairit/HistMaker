#!/usr/bin/env python
import os, sys, glob
from optparse import OptionParser
import tools
import numpy as np
import ROOT

mznom = 91.1876
widthnom = 2.49
histdir = 'ZmumuSelection'
thehist = "mllGeV_cut7"
histname = histdir+'/'+thehist
mclumi=139e3

## 2D histos :
thehist_2D = "mllGeV_ZpT_cut7"
histname_2D = histdir+'/'+thehist_2D

## emu selections histos : 1D and 2D
histdir_emu = 'emuSelection'
thehist_emu = "mllGeV_cut7"
thehist_emu_2D = "mllGeV_ZpT_cut7"
histname_emu = histdir_emu+'/'+thehist_emu
histname_emu_2D = histdir_emu+'/'+thehist_emu_2D


## PDF histos :
histdir_pdf='ZmumuSelection_WeightVariations'
PDF_HIST= "mllGeV_cut7_CT18NLO_0"
PDF_HIST_name=histdir_pdf+'/'+PDF_HIST


totalLumi201516=36.24e3
lumi = {"y2015": 3.24e3, "y2016": 33.40e3, "y2017": 44.63e3, "y2018":58.79e3}
dlumi = {y: 10e-2 for y in lumi.keys()} # 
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
   ttbarfilename_EMU = "MC_ttbar_"+year+"EMU.root"
   dibosonfilename_EMU = "MC_diboson_"+year+"EMU.root"
   tautaufilename_EMU = "MC_Ztautau_"+year+"EMU.root"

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
   cf.buildJobSection()
   cf.buildFitSection()
   cf.buildMorphingSection()
   cf.buildRegionSection(thehist)
   cf.buildBkgSection(thehist)


   ###############
   # add samples #
   ###############
   ## DATA
   tfdata = TFile(outdir_inputs+"/Data.root","RECREATE")
   hdata = None
   output_file_Bining_Data = f"{outdir_inputs}/pT_Binning_Data.root"
   output_tf_Bins = ROOT.TFile(output_file_Bining_Data,"RECREATE")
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
      hist = tf.Get(histname_2D)
      hist.SaveAs(outdir_inputs + '/' + d + '.root', 'RECREATE')
      
      tfdata.cd()
      if hdata:
         #hdata.Add(hist)
         print("This does nothing")
      else:
         hdata = hist.Clone(thehist_2D) ## save histo without bining :
         histnom_data_2D = tf.Get(histname_2D)
         pt_bins = [0,20,40,60,80,120,300]

         for i in range(len(pt_bins) - 1):
             pt_low = pt_bins[i]
             pt_high = pt_bins[i + 1]
             y_axis = histnom_data_2D.GetYaxis()
             bin_low = y_axis.FindBin(pt_low + 1e-5)
             bin_high = y_axis.FindBin(pt_high - 1e-5)
             hist_mll = histnom_data_2D.ProjectionX(f"mll_pt_Data_{pt_low:.0f}_{pt_high:.0f}", bin_low, bin_high, "e")
             hist_name = f"mll_pt_Data_{pt_low:.0f}_{pt_high:.0f}"
             output_tf_Bins.cd()
             hist_mll.Write()
             #output_tf_Bins.Close()
             sample_name = f"pt_{pt_low}_{pt_high}"
             cf.addGenericSection("Sample","\""+tools.strip_filename(output_file_Bining_Data),Title=f'"Data{pt_low:.0f}_{pt_high:.0f}"',HistoFile= "\""+tools.strip_filename(output_file_Bining_Data)+"\"",HistoName=f'"{hist_name}"')

   tfdata.Write()
   tfdata.Close()


   
   ### DATA FOR Emu Selections :
   tfdata_EMU = TFile(outdir_inputs+"/Data_EMU.root","RECREATE")
   hdata_emu = None
   output_file_Bining_Data_emu = f"{outdir_inputs}/pT_Binning_Data_Emu.root"
   output_tf_Bins_emu = ROOT.TFile(output_file_Bining_Data_emu,"RECREATE")
 
   for d in years:
       files_EMU = glob.glob(options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_DATA_13TeV/Nominal/"+"Data_emu_Binning_"+year+".root")
       print("file len",len(files_EMU))
       if len(files_EMU) > 1:
          print("ERROR, found %d files for dataset %s" % (len(files_EMU), d))
          sys.exit(-1)
       if len(files_EMU)==0:
          continue
       f = files_EMU[0]
       tf = TFile(f)
       hist = tf.Get(histname_emu_2D)
       hist.SaveAs(outdir_inputs + '/' + d + '_emu' + '.root', 'RECREATE')
       tfdata_EMU.cd()
       if hdata_emu:
           print("This does nothing")
       else:
           hdata_emu = hist.Clone(thehist_2D)
           histnom_data_2D_emu = tf.Get(histname_emu_2D)
           pt_bins = [0,20,40,60,80,120,300]
           for i in range(len(pt_bins) - 1):
             pt_low = pt_bins[i]
             pt_high = pt_bins[i + 1]
             y_axis = histnom_data_2D_emu.GetYaxis()
             bin_low = y_axis.FindBin(pt_low + 1e-5)
             bin_high = y_axis.FindBin(pt_high - 1e-5)
             hist_mll = histnom_data_2D_emu.ProjectionX(f"mll_pt_Data_emu_{pt_low:.0f}_{pt_high:.0f}", bin_low, bin_high, "e")
             hist_name = f"mll_pt_Data_emu_{pt_low:.0f}_{pt_high:.0f}"
             output_tf_Bins_emu.cd()
             hist_mll.Write()
             #output_tf_Bins_emu.Close()
             sample_name = f"pt_{pt_low}_{pt_high}"
             cf.addGenericSection("Sample","\""+tools.strip_filename(output_file_Bining_Data_emu),Title=f'"Data_emu{pt_low:.0f}_{pt_high:.0f}"',HistoFile= "\""+tools.strip_filename(output_file_Bining_Data_emu)+"\"",HistoName=f'"{hist_name}"')

   #output_tf_Bins_emu.Close()
   tfdata_EMU.Write()
   tfdata_EMU.Close() 

  
   ## SIGNAL
   sigsamples = []
   files = glob.glob(options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/MC_"+year+".root")
   if len(files) != 1:
      print("ERROR, found %d files for nominal signal" % len(files))
      sys.exit(-1)
   f_signal = files[0]
   histvars = {}
   tf = TFile(f_signal)
   
  ##GET THE histos :
   histnom_1D = tf.Get(histname)
   histnom = tf.Get(histname_2D)
  
   ## Binning in Z-pT Signal Nominal:
   output_file_Bining = f"{outdir_inputs}/pT_Binning.root"
   output_tf_Bins = ROOT.TFile(output_file_Bining,"RECREATE")
   pt_bins = [0, 20, 40, 60, 80, 120, 300]
   for i in range(len(pt_bins) - 1):
        pt_low = pt_bins[i]
        pt_high = pt_bins[i + 1]
    # Find bin range in Y-axis (pT) of the 2D histo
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
            Template="mz:"+str(91.1867)+",wz:"+str(2.49)            
        )   

   ## Bining in Z-Pt (Morphing) :

   process_pt_bins(h2,filename_2D,mznomva,widthnomva)
   def process_pt_bins(hist_2D,file_name, massvar, widthvar):
    output_file = f"{file_name}"
    #print("filename for morphine ",file_name)
    with ROOT.TFile(output_file, "RECREATE") as output_tf:
        pt_bins = [0,20 , 40, 60, 80, 120, 300]
        for i in range(len(pt_bins) - 1):
            pt_low = pt_bins[i]
            pt_high = pt_bins[i + 1]
            y_axis = hist_2D.GetYaxis()
            bin_low = y_axis.FindBin(pt_low + 1e-5)
            bin_high = y_axis.FindBin(pt_high - 1e-5)
            hist_name = f"mll_pt_{pt_low:.0f}_{pt_high:.0f}"  # 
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
       print(f"h2 is{h2} and histom is {histnom}")
       filename_2D = outdir_inputs+'/'+hn_2D[hn_2D.find('dM'):]+'.root'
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


  

   ######################
   # systematics+Bkg #
   #####################
   #pt_bins = [20, 40]
   pt_bins = [0,20, 40,60,80,120,300]
   def process_pt_bins_Syst(up_hist, down_hist, output_file, pt_bins,Name):
           #output_file.cd()
           if not up_hist or not down_hist:
              print("Error: Up or Down histogram not found")
              return
           for i in range(len(pt_bins) - 1):
               pt_low = pt_bins[i]
               pt_high = pt_bins[i + 1]
            # Find Y-axis bins :
               y_axis_up = up_hist.GetYaxis()
               bin_low_up = y_axis.FindBin(pt_low + 1e-5)  
               bin_high_up = y_axis.FindBin(pt_high - 1e-5)
         
               y_axis_down = down_hist.GetYaxis()
               bin_low_down = y_axis_down.FindBin(pt_low + 1e-5)  # Avoid boundary issues
               bin_high_down = y_axis_down.FindBin(pt_high - 1e-5) 

              #Project mll up/down for this pT range
               up_proj = up_hist.ProjectionX(
                     f"mllGeV_cut7_{Name}_up_ptbin{pt_low}_{pt_high}",
                     bin_low_up, bin_high_up
               )
               up_proj.SetTitle(f"{Name} Up: {pt_low} < pT < {pt_high} GeV")
               up_proj.Write()

               down_proj = down_hist.ProjectionX(
               f"mllGeV_cut7_{Name}_down_ptbin{pt_low}_{pt_high}",
               bin_low_down, bin_high_down
            )
               down_proj.SetTitle(f" {Name} Down: {pt_low} < pT < {pt_high} GeV")
               down_proj.Write()


   ## BACKGROUNDS
   # Ztautau
   output_binning = "Zpt_binned_backgrounds.root"
   output_tf_Bins = ROOT.TFile(outdir_inputs + "/" + output_binning, "RECREATE")
   pt_bins = [0, 20, 40, 60, 80, 120, 300]
   def process_pt_Bkg(hist_2d, process, bkg_name, Selection_type,Region):
            for i in range(len(pt_bins) - 1):
               pt_low = pt_bins[i]
               pt_high = pt_bins[i+1]
               print("hist 2D",hist_2d) 
               y_axis = hist_2d.GetYaxis()
               bin_low = y_axis.FindBin(pt_low)
               bin_high = y_axis.FindBin(pt_high) - 1  # Prevent bin overlap
         
        # Project mll for this Z-pT bin
               proj_name = f"mll_{process}_{pt_low}to{pt_high}"
               hist_mll = hist_2d.ProjectionX(proj_name, bin_low, bin_high, "e")
               print("the output ",output_tf_Bins)
               output_tf_Bins.cd()
               hist_mll.Write()
 
               #original_tfile.Close()
               #original_path = original_tfile.GetName()
               cf.addBkg(
                 "process",           # Process name
                 output_tf_Bins,     # Background file path
                 Type="BACKGROUND",
                 Title="\"Z #rightarrow #tau#tau\"",
                 FillColor=3,
                 LineColor=3,
                 HistoFile="first_bin",  #path 
                 HistoName=proj_name,      # Projection name
                 Regions=Region
        )



   #bkgfilename_ztautau = (options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+ztautaufilename)
   #bkg_file_ztau = TFile.Open(bkgfilename_ztautau)
   #bkg_file = ROOT.TFile(bkgfilename_ztautau,"UPDATE")  # Open in UPDATE mode
   #bkg_file = TFile.Open(bkgfilename)
   #hist_2d_ztautau = bkg_file_ztau.Get("ZmumuSelection/mllGeV_ZpT_cut7")
   #print(" Hiiiiiiiii, histo 2D",hist_2d_ztautau)
   #process_pt_Bkg(hist_2d_ztautau, "ztautau", bkgfilename_ztautau, "zmumu","SR",bkg_file)


   '''
   ### Extratc the sigma :
   f_tautau = bkgfilename
   histvars_tautau = {}
   tf_tautau = TFile(f_tautau)
   td_tautau = tf_tautau.Get(histdir+"_NormVariations")
 
   histvarnames_tautau = [h_tautau.GetName() for h_tautau in td_tautau.GetListOfKeys()]
   histvarnames_tautau = [h_tautau for h_tautau in histvarnames_tautau]

   for h_tautau in histvarnames_tautau:
       histvars_tautau[h_tautau] = tf_tautau.Get(histdir + '_NormVariations/' + h_tautau)

       if h_tautau == "mllGeV_ZpT_cut7_Xsec_up_Ztautau":
            tautau_Xsec_Up = histvars_tautau[h_tautau]
       elif h_tautau == "mllGeV_ZpT_cut7_Xsec_down_Ztautau":
             tautau_Xsec_Down = histvars_tautau[h_tautau]

       output_tautau = f"{outdir_inputs}/XSec_tautau_output.root"
       output_tautau_Xsec = ROOT.TFile(output_tautau, "RECREATE")

       if 'tautau_Xsec_Up' in locals():
           tautau_Xsec_Up.Write("mllGeV_ZpT_cut7_Xsec_up_Ztautau")
       if 'tautau_Xsec_Down' in locals():
           tautau_Xsec_Down.Write("mllGeV_ZpT_cut7_Xsec_down_Ztautau")

       if 'tautau_Xsec_Up' in locals() and 'tautau_Xsec_Down' in locals():
           process_pt_bins_Syst(
                tautau_Xsec_Up, 
                tautau_Xsec_Down, 
                output_tautau_Xsec,
                pt_bins,
                "Xsec")
       output_tautau_Xsec.Close()
''' 

   bkgfilename_ztautau_emu = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+tautaufilename_EMU
   #bkg_file_emu = TFile.Open(bkgfilename_ztautau_emu)
   bkg_file_emu = ROOT.TFile(bkgfilename_ztautau_emu,"UPDATE")  # Open in UPDATE mode
   hist_2d_ztautau_emu = bkg_file_emu.Get("emuSelection/mllGeV_ZpT_cut7")
   #process_pt_Bkg(hist_2d_ztautau_emu, "ztautau_emu", bkgfilename_ztautau_emu, "emu","CR_emu",bkg_file_emu)
   process_pt_Bkg(hist_2d_ztautau_emu, "ztautau_emu", bkgfilename_ztautau_emu, "emu","CR_emu")


'''
   ## ttbar : 
   bkgfilename_tt = (options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+ttbarfilename)
   bkg_file_tt = TFile.Open(bkgfilename_tt)
   hist_2d_ttbar = bkg_file_tt.Get("ZmumuSelection/mllGeV_ZpT_cut7")
   process_pt_Bkg(hist_2d_ttbar, "ttbar",bkgfilename_tt, "zmumu","SR")


   ### NormVariation for ttbar :
   f_ttbar = bkgfilename_tt
   histvars_ttbar = {}
   tf_ttbar = TFile(f_ttbar)

   td_ttbar = tf_ttbar.Get(histdir+"_NormVariations")
   histvarnames_ttbar = [h_ttbar.GetName() for h_ttbar in td_ttbar.GetListOfKeys()]
   histvarnames_ttbar = [h_ttbar for h_ttbar in histvarnames_ttbar]
   
   for h_ttbar in histvarnames_ttbar:
       histvars_ttbar[h_ttbar] = tf_ttbar.Get(histdir + '_NormVariations/' + h_ttbar)
       if h_ttbar == "mllGeV_ZpT_cut7_Xsec_up_ttbar":
           ttbar_Xsec_Up = histvars_ttbar[h_ttbar]
       elif h_ttbar == "mllGeV_ZpT_cut7_Xsec_down_ttbar":
           ttbar_Xsec_Down = histvars_ttbar[h_ttbar]

   output_ttbar = f"{outdir_inputs}/XSec_ttbar_output.root"
   output_ttbar_Xsec = ROOT.TFile(output_ttbar, "RECREATE")
   
   if 'ttbar_Xsec_Up' in locals():
      ttbar_Xsec_Up.Write("mllGeV_ZpT_cut7_Xsec_up_ttbar")
   if 'ttbar_Xsec_Down' in locals():
      ttbar_Xsec_Down.Write("mllGeV_ZpT_cut7_Xsec_down_ttbar")

   if 'ttbar_Xsec_Up' in locals() and 'ttbar_Xsec_Down' in locals():
       process_pt_bins_Syst(
                ttbar_Xsec_Up,
                ttbar_Xsec_Down,
                output_ttbar_Xsec,
                pt_bins,
                "Xsec")

   output_ttbar_Xsec.Close()

  
   bkgfilename_ttbar_emu = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+ttbarfilename_EMU
   bkg_ttbar_emu = TFile.Open(bkgfilename_ttbar_emu)
   hist_2d_ttbar_emu = bkg_ttbar_emu.Get("emuSelection/mllGeV_ZpT_cut7")
   process_pt_Bkg(hist_2d_ttbar_emu, "ttbar_emu", bkgfilename_ttbar_emu, "emu","CR_emu")
 
    ##Same Sign Files
   ss_data = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_ss_DATA_13TeV/Nominal/" + "Data_ss_" + year + ".root"
   bkg_ss = TFile.Open(ss_data)
   hist_2d_ss = bkg_ss.Get("ZmumuSelection/mllGeV_ZpT_cut7")
   process_pt_Bkg(hist_2d_ss, "ss_data", ss_data, "zmumu","SR")
   
   ##Same Sign-DATA  emu :
   #ss_data_emu = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_ss_DATA_13TeV/Nominal/" + "Data_ss_EMU_" + year + ".root"
   #bkg_ss_emu = TFile.Open(ss_data_emu)
   #hist_2d_ss_emu = bkg_ss_emu.Get("emuSelection/mllGeV_ZpT_cut7")
   #process_pt_Bkg(hist_2d_ss_emu, "ss_data_emu", ss_data_emu, "emu")

    #### Diboson :
   bkgfilename_dib = (options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+dibosonfilename)
   bkg_dib = TFile.Open(bkgfilename_dib)
   hist_2d_dib = bkg_dib.Get("ZmumuSelection/mllGeV_ZpT_cut7")
   process_pt_Bkg(hist_2d_dib, "diboson", bkgfilename_dib, "zmumu","SR")  

   ## diboson emu :
   bkgfilename_dib_emu = options.indir + "histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/"+dibosonfilename_EMU
   bkg_dib_emu = TFile.Open(bkgfilename_dib_emu)
   hist_2d_dib_emu = bkg_dib_emu.Get("emuSelection/mllGeV_ZpT_cut7")
   process_pt_Bkg(hist_2d_dib_emu, "diboson_emu", bkgfilename_dib_emu, "emu","CR_emu")
'''
 
   ################
   # norm factors #
   ################
   cf.buildNormFactorSectionMass()
   cf.buildNormFactorSectionWidth()

   ## Systematics Block for Ztautau:
   for i in range(len(pt_bins) - 1):
      pt_low = pt_bins[i]
      pt_high = pt_bins[i + 1]
      cf.addGenericSection(
         "Systematic", f"\"Ztautau_Xsec_{pt_low}_{pt_high}\"",
          Title=f"\"Ztautau_Xsec_Bin{i} ({pt_low}<pT<{pt_high})\"",
          Type="HISTO",
          Samples="ztautau,ztautau_emu",
          HistoFileUp="\"XSec_tautau_output\"",
          HistoFileDown="\"XSec_tautau_output\"",
          HistoNameUp="\"mllGeV_cut7_Xsec_up_ptbin" + str(pt_low) + "_" + str(pt_high) + "\"",
          HistoNameDown="\"mllGeV_cut7_Xsec_down_ptbin" + str(pt_low) + "_" + str(pt_high) +"\"",
          SubCategory="Xsec")

   ## Systematics Block for ttbar:
   for i in range(len(pt_bins) - 1):
       pt_low = pt_bins[i]
       pt_high = pt_bins[i + 1]
       cf.addGenericSection(
        "Systematic",
        "\"ttbar_Xsec_" + str(pt_low) + "_" + str(pt_high) + "\"",
        Title=f"\"ttbarXsec_Bin{i} (" + str(pt_low) + "<pT<" + str(pt_high) + ")\"",
        Type="HISTO",
        Samples="ttbar,ttbar_emu",
        HistoFileUp="\"XSec_ttbar_output\"",
        HistoFileDown="\"XSec_ttbar_output\"",
        HistoNameUp="\"mllGeV_cut7_Xsec_up_ptbin" + str(pt_low) + "_" + str(pt_high) + "\"",
        HistoNameDown="\"mllGeV_cut7_Xsec_down_ptbin" + str(pt_low) + "_" + str(pt_high) + "\"",
        SubCategory="Xsec"
    ) 

   ## MC : Signal
   ## Xsec From Histos (NormVariations):
   files = glob.glob(options.indir+"histograms/v20250223_mbiyabi_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/MC_"+year+".root")
   f = files[0]
   tf = TFile(f)
   histvars_2={}
   td2 = tf.Get(histdir+"_NormVariations")
   histvarnames_2 = [h2.GetName() for h2 in td2.GetListOfKeys()]
   histvarnames_2 = [hn2 for hn2 in histvarnames_2]
  
   for hn2 in histvarnames_2:
       histvars_2[hn2] = tf.Get(histdir + '_NormVariations/' + hn2)

   ## Zmumu Xsec :
       if hn2 == "mllGeV_ZpT_cut7_Xsec_up_Zmumu":
          zmumu_Xsec_Up = histvars_2[hn2]
          print("zmumu_Xsec",zmumu_Xsec_Up)
       elif hn2 == "mllGeV_ZpT_cut7_Xsec_down_Zmumu":
          zmumu_Xsec_Down = histvars_2[hn2]

   output_file_Xsec_Lum = f"{outdir_inputs}/Lumi_XSec_output.root"
   output_tf_Xsec_Lum = ROOT.TFile(output_file_Xsec_Lum, "RECREATE")

# Write the selected histograms to the file
   if 'zmumu_Xsec_Up' in locals():
       zmumu_Xsec_Up.Write("mllGeV_ZpT_cut7_Xsec_up_Zmumu")
   if 'zmumu_Xsec_Down' in locals():
       zmumu_Xsec_Down.Write("mllGeV_ZpT_cut7_Xsec_down_Zmumu")

   if 'zmumu_Xsec_Up' in locals() and 'zmumu_Xsec_Down' in locals():
         process_pt_bins_Syst(
                zmumu_Xsec_Up,
                zmumu_Xsec_Down,
                output_file_Xsec_Lum,
                pt_bins,
                "Xsec"
          )

   output_tf_Xsec_Lum.Close()

   for i in range(len(pt_bins) - 1):
        pt_low = pt_bins[i]
        pt_high = pt_bins[i + 1]
        cf.addGenericSection(
           "Systematic", f"\"zmumu_Xsec_{pt_low}_{pt_high}\"",
            Title=f"\"zmumuXsec_Bin{i} ({pt_low}<pT<{pt_high})\"",
            Type="HISTO",
            Samples="pT_Binning",
            HistoFileUp="\"Lumi_XSec_output\"",
            HistoFileDown="\"Lumi_XSec_output\"",
            HistoNameUp="\"mllGeV_cut7_Xsec_up_ptbin" + str(pt_low) + "_" + str(pt_high) +"\"",
            HistoNameDown="\"mllGeV_cut7_Xsec_down_ptbin"+ str(pt_low) + "_" + str(pt_high) +"\"")

   dobb=False
   docc=False


   #########################
   # write the config file #
   #########################
   cf.dump(options.outdir + '/mzFit_Simultaneously_Binning_'+year+'.config')
   ###############



