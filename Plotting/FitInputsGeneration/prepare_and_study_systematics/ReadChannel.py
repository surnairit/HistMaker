import yaml
from methods_DoRead import *
import sys
#sys.path.insert(0, './methods/')

str_CH_config = "ChannelConfig.yaml"
outpath = os.path.dirname(os.path.abspath(__file__))   # default value
pdf_index = "PDF14000"   # default value

if len(sys.argv) >= 2:
    str_CH_config = sys.argv[1]
if len(sys.argv) >= 3:
    outpath = sys.argv[2]
if len(sys.argv) >= 4:
    pdf_index = sys.argv[3]
if len(sys.argv) >= 5:
    path_yaml = sys.argv[4]
if len(sys.argv) >= 6:
    file_yaml = sys.argv[5]


print("INIT ReadChannel.py")
print(f"Config file: {str_CH_config}")
print(f"Output path: {outpath}")
print(f"PDF_INDEX: {pdf_index}")
print(f"SIGNAL YAML FILE: {file_yaml}")

# Read channel config
with open(str_CH_config, "r") as yaml_CH:
  cfg_CH = yaml.safe_load(yaml_CH)

# Read systematics config

print("PATH TO SIGNAL, BKG and MJ YAML FILES: ", f"{path_yaml}")

print("===== READING", f"{outpath}/{file_yaml}")
with open(f"{outpath}/{file_yaml}", "r") as yaml_SYST:
  cfg_SYST = yaml.safe_load(yaml_SYST)
with open(f"{path_yaml}/mWsyst_BKG.yaml", "r") as yaml_BKG:
  cfg_BKG = yaml.safe_load(yaml_BKG)
with open(f"{path_yaml}/mWsyst_MJ.yaml", "r") as yaml_MJ:
  cfg_MJ = yaml.safe_load(yaml_MJ)

## Channel configuration, basic
#(1) 5 TeV W-enu, (2) 5 TeV W+enu, (3) 5 TeV W-munu, (4) 5 TeV W+munu, (5) 5 TeV W-enu, (6) 5 TeV W+enu, (7) 5 TeV W-munu, (8) 5 TeV W+munu
enu_channels = [1, 2, 5, 6]
index_CH=cfg_CH["Observable"]["channel"]
variable=cfg_CH["Observable"]["variable"]

print("CHECKING", cfg_SYST[pdf_index]["isHessian"])
if len(sys.argv)<2: # channel overwrite should be controlled by an input argument, this is just for testing
  index_CH=1 

prod_path=cfg_CH["Observable"]["path"] # Histmaker production main path
prod_path_syst=cfg_CH["Observable"]["path_syst"] # Histmaker production main path
prod_path_PDF=cfg_CH["Observable"]["path_PDF"]
#histname_core_part=cfg_CH["Observable"]["histname_core_part"] # array

# Select the appropriate histogram core part based on channel type
'''
if variable == "ptl":
  if index_CH in enu_channels:
    print("Reading enu categories")
    histname_core_part = cfg_CH["Observable"]["histname_core_part_enu"]
  else:
    print("Reading munu categories")
    histname_core_part = cfg_CH["Observable"]["histname_core_part_munu"]
elif variable == "mT":
'''
if index_CH in enu_channels:
  print("Reading enu categories")
  histname_core_part = cfg_CH["Observable"][f"histname_core_part_{variable}_enu"]
else:
  print("Reading munu categories")
  histname_core_part = cfg_CH["Observable"][f"histname_core_part_{variable}_munu"]

min_xRange=cfg_CH["Observable"]["min_xRange"]
max_xRange=cfg_CH["Observable"]["max_xRange"]

linkcode=cfg_CH["Observable"]["linkcode"] # joint fit (0), inclusive fit (-1), or fit in individual categories (>0) ?
doShapeAna=cfg_CH["Observable"]["ShapeSyst"] # shape analysis for the signal part?

LumiMulti = 1.0 # Multiply the integrated luminosity by this factor
doLumiMulti = False
if abs(LumiMulti-1.)>1e-10:
  doLumiMulti = True
  print("LumiMulti = ", LumiMulti)

array_cme=[5, 13]
array_process=["minusenu", "plusenu", "minusmunu", "plusmunu"]

#===============================================================================================================================

# Old production

# array_fname_nominal=[
#     	"mc16_5TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e4916_s3238_r10243_r10210_p3665",
# 			"mc16_5TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.e4916_s3238_r10243_r10210_p3665",
# 			"mc16_5TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e4916_s3238_r10243_r10210_p3665",
# 			"mc16_5TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e4916_s3238_r10243_r10210_p3665",
# 			"mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e3601_s3126_r10244+r11165_p3665",
# 			"mc16_13TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.e3601_s3126_r10244+r11165_p3665",
# 			"mc16_13TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e3601_s3126_r10244+r11165_p3665",
# 			"mc16_13TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e3601_s3126_r10244+r11165_p3665"
# 			]


# December Production

array_fname_nominal=[
      "mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243",
      "mc16_5TeV.603391.PhPy8EG_AZNLO_Wplusenu_v2_r10243",
      "mc16_5TeV.603395.PhPy8EG_AZNLO_Wminusmunu_v2_r10243",
      "mc16_5TeV.603392.PhPy8EG_AZNLO_Wplusmunu_v2_r10243",
      
      "mc16_13TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10244_r11165",
      "mc16_13TeV.603391.PhPy8EG_AZNLO_Wplusenu_v2_r10244_r11165",
      "mc16_13TeV.603395.PhPy8EG_AZNLO_Wminusmunu_v2_r10244_r11165",
      "mc16_13TeV.603392.PhPy8EG_AZNLO_Wplusmunu_v2_r10244_r11165"
			]



#===============================================================================================================================




cme=array_cme[int((index_CH-1) / 4)]
process=array_process[int((index_CH-1) % 4)]
fname_nominal=array_fname_nominal[index_CH-1]

num_cats=len(histname_core_part) # number of categories
tdir_central = 'W'+process+'Selection'
tdir_vars    = 'W'+process+'Selection_WeightVariations'

# A. signal part: Systematics switch (exp.+theo.)
includeHR=cfg_CH["IncludeSyst"]["includeHR"]
includeCalib=cfg_CH["IncludeSyst"]["includeCalib"]
includeSF=cfg_CH["IncludeSyst"]["includeSF"]
includePDF=cfg_CH["IncludeSyst"]["includePDF"]
includeWpT=cfg_CH["IncludeSyst"]["includeWpT"]
includeAi=cfg_CH["IncludeSyst"]["includeAi"]
includeEW=cfg_CH["IncludeSyst"].get("includeEW", False)

# B. BKG part
includeBKG=cfg_CH["IncludeSyst"]["includeBKG"]

# C. Multi-jet
includeMJ=cfg_CH["IncludeSyst"]["includeMJ"]

# A. signal part: containers for final output
summary_HRsyst = []
summary_HRstat5TeV = []
summary_HRstat13TeV = []

summary_ElCalibsyst5TeV = []
summary_ElCalibsyst13TeV = []
summary_ElCalibsyst = []
summary_MuCalibsyst = []

summary_ElecSF_reco = []
summary_ElecSF_id5TeV = []
summary_ElecSF_id13TeV = []
summary_ElecSF_iso5TeV = []
summary_ElecSF_iso13TeV = []
summary_ElecSF_trig5TeV = []
summary_ElecSF_trig13TeV = []
summary_MuonSF_reco = []
summary_MuonSF_ttva5TeV = []
summary_MuonSF_ttva13TeV = []
summary_MuonSF_iso5TeV = []
summary_MuonSF_iso13TeV = []
summary_MuonSF_trig5TeV = []
summary_MuonSF_trig13TeV = []

summary_PDF=[]
summary_WpT5TeVminus=[]
summary_WpT5TeVplus=[]
summary_WpT13TeVminus=[]
summary_WpT13TeVplus=[]
summary_Ai=[]
summary_EW=[]

# B. BKG part
summary_BKGcommon5TeV_var = []
summary_BKGcommon13TeV_var = []
summary_BKGWZ5TeVel_var=[]
summary_BKGWZ5TeVmu_var=[]
summary_BKGWZ13TeVel_var=[]
summary_BKGWZ13TeVmu_var=[]

# C. Multi-jet
summary_MJ_vars =[]

#cfg_CH debug
# print(index_CH, cme, process, fname_nominal, prod_path, histname_core_part, min_xRange, max_xRange, linkcode, includeHR, includeCalib, includeSF, includePDF, includeWpT, includeAi)

print("========================= Fit Input Preparation Parameters: =========================")
print("Channel:", index_CH)
print("CME:", cme)
print("observable:", variable)
print("Process:", process)
print("Filename Nominal:", fname_nominal)
print("Production Path nominal:", prod_path)
print("Production Path variations: ", prod_path_syst)
print("Observables:")
for obs in histname_core_part:
  print(f"  --->{obs}")
print("Fit Range:", min_xRange, "-", max_xRange)
print("=====================================================================================")

if doShapeAna:
  print("Shape variations of systematics will be used in the probability model.")
else:
  print("Use absolute variations for systematics.")

def BuildEWCorrectionVars(cats_hist_nominal_cut, list_cats, corr_hist, observable_name, linkcode):
  cats_arr_hist_EW_cut = []
  if observable_name not in ("ptl", "mT"):
    return []

  corr_stride = 100 if observable_name == "ptl" else 130 #correction binnig
  corr_name = corr_hist.GetName() if corr_hist else "None"
  print(f"Building EW correction vars from {corr_name} for {observable_name}...")

  for i_cat in range(len(list_cats)):
    this_cat_name = list_cats[i_cat]
    parsed = re.search(r"_uT(\d+)_lEta(\d+)_", this_cat_name)
    if not parsed:
      continue

    ut = int(parsed.group(1))
    eta = int(parsed.group(2))
    hist_nominal_cat = cats_hist_nominal_cut[i_cat]

    syst_prefix = this_cat_name
    hist_down = hist_nominal_cat.Clone(syst_prefix + "_EW_DOWN")
    hist_up = hist_nominal_cat.Clone(syst_prefix + "_EW_UP")
    hist_down.Reset()
    hist_up.Reset()

    for i_bin in range(1, hist_nominal_cat.GetNbinsX() + 1):
      corr_obs_bin = i_bin + 30
      if observable_name == "mT":
        corr_obs_bin = i_bin * 2 + 60 #to change correction binnning 1GeV --> 2 GeV, take left now

      corr_histo_index = (ut - 1) * 5 + (eta - 1)
      corr_global_bin = corr_histo_index * corr_stride + corr_obs_bin

      corr = 1.0
      corr_err = 0.0
      if corr_global_bin >= 1 and corr_global_bin <= corr_hist.GetNbinsX():
        corr = corr_hist.GetBinContent(corr_global_bin)
        corr_err = corr_hist.GetBinError(corr_global_bin)
      else:
        print(f"Warning: EW mapping out of range (cat={this_cat_name}, bin={i_bin}, corr_bin={corr_global_bin})")

      nom = hist_nominal_cat.GetBinContent(i_bin)
      nom_err = hist_nominal_cat.GetBinError(i_bin)

      up_val = nom * corr
      up_err = ROOT.TMath.Sqrt((nom_err * corr) * (nom_err * corr) + (nom * corr_err) * (nom * corr_err))

      down_factor = 2.0 - corr
      down_val = nom * down_factor
      down_err = ROOT.TMath.Sqrt((nom_err * down_factor) * (nom_err * down_factor) + (nom * corr_err) * (nom * corr_err))

      hist_up.SetBinContent(i_bin, up_val)
      hist_up.SetBinError(i_bin, up_err)
      hist_down.SetBinContent(i_bin, down_val)
      hist_down.SetBinError(i_bin, down_err)

    cats_arr_hist_EW_cut.append([hist_down, hist_up])

  print("EW categories used:", len(cats_arr_hist_EW_cut))

  arr_hist_EW_processed = ArrLinkCats(cats_arr_hist_EW_cut, linkcode, False)
  out = []
  for h in arr_hist_EW_processed:
    if h is None:
      continue
    try:
      _ = h.GetNbinsX()
      _ = h.GetName()
    except Exception:
      continue
    # Clone to detach from transient ownership and avoid null proxy writes.
    h_fix = h.Clone(h.GetName())
    h_fix.SetDirectory(0)
    out.append(h_fix)
  if len(out) % 2 != 0:
    out = out[:-1]
  return out

# W mass templates
DataIntegral = 0 # The normalization target for shape analysis
print("Gathering nominal MC, W mass templates and the data...")

#input_file_nominal = TFile.Open(prod_path+ 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/RecoilVar/' + fname_nominal + '.root') # root file contains nominal
input_file_nominal = TFile.Open(prod_path + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/Nominal/' + fname_nominal + '.root') # root file contains nominal

print("NOMINAL FILE", input_file_nominal)
if cfg_CH["PseudoData"]["isPseudoData"]:
  file_data = TFile.Open(prod_path + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/Nominal/' + fname_nominal + '.root') # data
else:
  # file_data = TFile.Open(prod_path+ 'WmassAnalysis_w'+process+'_DATA_'+str(cme)+'TeV/Nominal/data.root') # data
  if cme == 5:
    file_data = TFile.Open(prod_path + 'WmassAnalysis_w'+process+'_DATA_'+str(cme)+'TeV/Nominal/data17_WZ_lowMu_5TeV.root') # New December convention
  if cme == 13:
    file_data = TFile.Open(prod_path + 'WmassAnalysis_w'+process+'_DATA_'+str(cme)+'TeV/Nominal/data17_18_WZ_lowMu_13TeV.root') # New December convention

print("DATA FILE", file_data)

#file_data = TFile.Open(prod_path+ 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/ElecSF_reco/' + fname_nominal + '.root') ##### pseudo data for test
cats_hist_nominal=[]
cats_hist_data=[]
cats_arr_hist_MassTemplates=[]
cats_hist_nominal_cut=[]
cats_hist_data_cut=[]
cats_arr_hist_MassTemplates_cut=[]
#loop over categories
for i_cat in range(num_cats):
  cats_hist_data.append( GetDataHist(file_data, tdir_central, histname_core_part[i_cat], cme, process) )#get data histogram
  #cats_hist_data.append( GetDataHist(file_data, tdir_vars, histname_core_part[i_cat]+'_ElRecoSys_FullSim_corr10_up', cme, process) )#####get data histogram for test
  cats_hist_nominal.append( GetNominalHist(input_file_nominal, tdir_central, histname_core_part[i_cat]) )
  cats_arr_hist_MassTemplates.append( Arr_GetMassTemplates(input_file_nominal, cats_hist_nominal[i_cat], tdir_vars, templates_mass_shifts, histname_core_part[i_cat]) )
for i_cat in range(num_cats):
  #####for test only
  #cats_hist_data[i_cat].Scale(10)
  #cats_hist_data[i_cat].Add(cats_hist_nominal[i_cat])
  #####end for test only
  cats_hist_nominal_cut.append( ResetHistRangeX(cats_hist_nominal[i_cat], min_xRange, max_xRange, 0, 0) )
  cats_hist_data_cut.append( ResetHistRangeX(cats_hist_data[i_cat], min_xRange, max_xRange, 0, 1) )
  cats_arr_hist_MassTemplates_cut.append( arrResetHistRangeX(cats_arr_hist_MassTemplates[i_cat], min_xRange, max_xRange, 0) )
hist_nominal_plot=LinkCats(cats_hist_nominal, linkcode, variable=="uT")
hist_data_plot=LinkCats(cats_hist_data, linkcode, variable=="uT")
arr_hist_MassTemplates_plot=ArrLinkCats(cats_arr_hist_MassTemplates, linkcode, variable=="uT")

print("Preparing 2D categories joint histograms")
hist_nominal_processed=LinkCats(cats_hist_nominal_cut, linkcode, variable=="uT")
hist_data_processed=LinkCats(cats_hist_data_cut, linkcode, variable=="uT")
print("Preparing uT inclusive joint histograms")
hist_nominal_processed_uTinclusive=LinkCats(cats_hist_nominal_cut, linkcode, True)
hist_data_processed_uTinclusive=LinkCats(cats_hist_data_cut, linkcode, True)
print("Done")
arr_hist_MassTemplates_processed=ArrLinkCats(cats_arr_hist_MassTemplates_cut, linkcode, variable=="uT")
arr_hist_MassTemplates_processed_uTinclusive=ArrLinkCats(cats_arr_hist_MassTemplates_cut, linkcode, True)

if includePDF==False: # no PDF reweighting
  SignalIntegral=hist_nominal_processed.Integral()
  arrDoNormalization(SignalIntegral, arr_hist_MassTemplates_processed) # normalize templates

  SignalIntegral_uTinclusive=hist_nominal_processed_uTinclusive.Integral()
  arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_MassTemplates_processed_uTinclusive) # normalize templates

# PDF uncertainties
cats_PDFcentral=[]
cats_PDFcentral_cut=[]
DoCLConv=cfg_SYST[pdf_index]["CLConv"]
if includePDF==True:
  isHessian = cfg_SYST[pdf_index]["isHessian"]
  print("Processing PDF baseline and variations...")
  dir_PDF=prod_path_PDF + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST[pdf_index]["dirname"] + '/'
  fname_PDF14200=cfg_SYST[pdf_index]["array_filenames"][index_CH-1]
  PDF14200_corr, PDF14200_sources = ReadSources( index_CH, cfg_SYST[pdf_index]["array_correlation"], cfg_SYST[pdf_index]["array_sources"])
  str_list_PDF14200_vars=arr_GetInputVarsNames(dir_PDF, fname_PDF14200, tdir_vars,histname_core_part, PDF14200_sources) # returns a list in categories
  str_list_PDF_central=GetCentralPDF(str_list_PDF14200_vars) # the first string in each category is the name for the central value
  cats_arr_hist_PDF14200, cats_PDFcentral = arr_GetArrHistSystVars_PDF(cats_hist_nominal, dir_PDF, fname_PDF14200, str_list_PDF_central, str_list_PDF14200_vars, tdir_vars, histname_core_part, DoCLConv) # read all the PDF variations
  #cats_arr_hist_PDF14200=arr_GetArrHistSystVars_PDF(tdir_central, dir_PDF, fname_PDF14200, str_list_PDF14200_vars, tdir_vars, histname_core_part) # read all the PDF variations
  cats_arr_hist_PDF14200_cut=[]
  for i_cat in range(num_cats):
    if cfg_SYST[pdf_index]["singleVar"] == True: # 14257 is a single variation
      #Fix_SingleVar(cats_arr_hist_PDF14200[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat], cfg_SYST[pdf_index]["varname_to_fix"], cfg_SYST[pdf_index]["varname_fixed_down"], cfg_SYST[pdf_index]["varname_fixed_up"]) 
      Fix_SingleVar(cats_arr_hist_PDF14200[i_cat], cats_PDFcentral[i_cat], histname_core_part[i_cat], cfg_SYST[pdf_index]["varname_to_fix"], cfg_SYST[pdf_index]["varname_fixed_down"], cfg_SYST[pdf_index]["varname_fixed_up"]) 
    #print("READING SOURCES : ", len(cats_arr_hist_PDF14200[i_cat]), " == CATEGORY : ", i_cat)

    Nvariations=len(cats_arr_hist_PDF14200[i_cat])
    if isHessian == False:
      for i in range(0, Nvariations, 2):
        upName = cats_arr_hist_PDF14200[i_cat][i + 1].GetName()
        cats_arr_hist_PDF14200[i_cat][i].SetName( upName + "_DOWN")
        #print(f" -----> {i}-NAMES", cats_arr_hist_PDF14200[i_cat][i].GetName(), cats_arr_hist_PDF14200[i_cat][i+1].GetName(), "\n")

    arr_hist_PDF14200_cut=arrResetHistRangeX(cats_arr_hist_PDF14200[i_cat], min_xRange, max_xRange, 0) # set the fit range in each category
    cats_arr_hist_PDF14200_cut.append(arr_hist_PDF14200_cut)
    cats_PDFcentral_cut.append( ResetHistRangeX(cats_PDFcentral[i_cat], min_xRange, max_xRange, 0, 0) )

  hist_PDFcentral_processed=LinkCats(cats_PDFcentral_cut, linkcode, variable=="uT")
  hist_PDFcentral_processed_uTinclusive=LinkCats(cats_PDFcentral_cut, linkcode, True)
  arr_hist_PDF14200_plot=ArrLinkCats(cats_arr_hist_PDF14200, linkcode, variable=="uT") # original histograms for plotting purpose
  arr_hist_PDF14200_processed=ArrLinkCats(cats_arr_hist_PDF14200_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  
  arr_hist_PDF14200_processed_uTinclusive=ArrLinkCats(cats_arr_hist_PDF14200_cut, linkcode, True) # fully processed histograms for the fit
  
  #make the PDF reweighting ratio
  hist_PDFreweighting=hist_PDFcentral_processed.Clone('hist_PDFratio')
  hist_PDFreweighting.Divide(hist_nominal_processed)

  hist_PDFreweighting_uTinclusive=hist_PDFcentral_processed_uTinclusive.Clone('hist_PDFratio_uTinclusive')
  hist_PDFreweighting_uTinclusive.Divide(hist_nominal_processed_uTinclusive)

  if cfg_CH["PseudoData"]["isPseudoData"]: # reweight the baseline PDF in the Azimov data
    MultiplyPDFratio(hist_PDFreweighting, hist_data_processed)
    MultiplyPDFratio(hist_PDFreweighting_uTinclusive, hist_data_processed_uTinclusive)
  # reweight the nominal signal and templates
  MultiplyPDFratio(hist_PDFreweighting, hist_nominal_processed)
  MultiplyPDFratio(hist_PDFreweighting_uTinclusive, hist_nominal_processed_uTinclusive)
  for ihist in arr_hist_MassTemplates_processed:
    MultiplyPDFratio(hist_PDFreweighting, ihist)

  for ihist in arr_hist_MassTemplates_processed_uTinclusive: #uT inclusive
    MultiplyPDFratio(hist_PDFreweighting_uTinclusive, ihist) 
  
  # normalize the templates after the PDF reweighting
  SignalIntegral=hist_nominal_processed.Integral()
  arrDoNormalization(SignalIntegral, arr_hist_MassTemplates_processed)

  SignalIntegral_uTinclusive=hist_nominal_processed_uTinclusive.Integral()
  arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_MassTemplates_processed_uTinclusive)
  
  
  #arrSymmetrization(hist_nominal_processed, arr_hist_PDF14200_processed) # symmetrization of the systematic variations
  if doShapeAna==True:
      arrDoNormalization(SignalIntegral, arr_hist_PDF14200_processed)
      arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_PDF14200_processed_uTinclusive)

  print("NUMBER OF PDF EVs: ", len(arr_hist_PDF14200_processed))
  arrSymmetrization(hist_PDFcentral_processed, arr_hist_PDF14200_processed, cfg_SYST[pdf_index]["isHessian"]) # symmetrization of the systematic variations
  arrSymmetrization(hist_PDFcentral_processed_uTinclusive, arr_hist_PDF14200_processed_uTinclusive, cfg_SYST[pdf_index]["isHessian"]) # symmetrization of the systematic variations
  
  summary_PDF=arr_hist_PDF14200_processed # only the 14200 set is included for now
  summary_PDF += arr_hist_PDF14200_processed_uTinclusive

if includeBKG==True:
  print("Reading EW+top background...")
  #BKG files to read
  arr_files_BKGcommon = []
  arr_files_BKGWZ = []

  #BKG sources
  arr_BKGcommon_sources = []
  arr_BKGWZ_sources = []

  #BKG X-sec uncertainties
  arr_BKGcommon_uncertainties = []
  arr_BKGWZ_uncertainties = []
  
  #1. common BKG
  BKGlabel_flavor="mu"
  if (index_CH-1)%4<2:
    BKGlabel_flavor="el"

  BKGcommon_corr, arr_filenames_BKGcommon, arr_BKGcommon_sources, arr_BKGcommon_uncertainties = ReadSourcesBKG( index_CH, cfg_BKG["BKG_Xsec_common"+str(cme)+"TeV"]["array_correlation"], cfg_BKG["BKG_Xsec_common"+str(cme)+"TeV"]["array_filenames"], cfg_BKG["BKG_Xsec_common"+str(cme)+"TeV"]["array_sources"], cfg_BKG["BKG_Xsec_common"+str(cme)+"TeV"]["array_uncertainties"])
  dir_BKGcommon=cfg_BKG["BKG_Xsec_common"+str(cme)+"TeV"]["dirname"]
  for i_filename in range(len(arr_filenames_BKGcommon)):
    arr_filenames_BKGcommon[i_filename]=prod_path+ 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+dir_BKGcommon+'/'+arr_filenames_BKGcommon[i_filename]
    #print('DEBUG', arr_filenames_BKGcommon[i_filename])
    arr_files_BKGcommon.append(TFile.Open(arr_filenames_BKGcommon[i_filename],"READ"))
  #2. Zll + charge flip BKG
  BKGWZ_corr, arr_filenames_BKGWZ, arr_BKGWZ_sources, arr_BKGWZ_uncertainties = ReadSourcesBKG( index_CH, cfg_BKG["BKG_Xsec_WZ"+str(cme)+"TeV"+BKGlabel_flavor]["array_correlation"], cfg_BKG["BKG_Xsec_WZ"+str(cme)+"TeV"+BKGlabel_flavor]["array_filenames"], cfg_BKG["BKG_Xsec_WZ"+str(cme)+"TeV"+BKGlabel_flavor]["array_sources"], cfg_BKG["BKG_Xsec_WZ"+str(cme)+"TeV"+BKGlabel_flavor]["array_uncertainties"])
  dir_BKGWZ=cfg_BKG["BKG_Xsec_WZ"+str(cme)+"TeV"+BKGlabel_flavor]["dirname"]
  for i_filename in range(len(arr_filenames_BKGWZ)):
    if arr_filenames_BKGWZ[i_filename] == "ChargeFlip.root":
      arr_filenames_BKGWZ[i_filename] = array_fname_nominal[int(index_CH/2)+int((index_CH-1)/2)+2*(int(index_CH)%2)-1]+".root"
    arr_filenames_BKGWZ[i_filename]=prod_path+ 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+dir_BKGWZ+'/'+arr_filenames_BKGWZ[i_filename]
    arr_files_BKGWZ.append(TFile.Open(arr_filenames_BKGWZ[i_filename],"READ"))
  
  #nominal BKG histograms
  cats_arr_hist_BKGcommon = []
  cats_arr_hist_BKGcommon_cut = []
  cats_arr_hist_BKGWZ = []
  cats_arr_hist_BKGWZ_cut = []
  for i_cat in range(num_cats):
    arr_hist_BKGcommon = GetArrHistSystVars(arr_files_BKGcommon, arr_BKGcommon_sources, tdir_central, histname_core_part[i_cat])
    arr_hist_BKGWZ = GetArrHistSystVars(arr_files_BKGWZ, arr_BKGWZ_sources, tdir_central, histname_core_part[i_cat])
    arr_hist_BKGcommon_cut = arrResetHistRangeX(arr_hist_BKGcommon, min_xRange, max_xRange, 0)
    arr_hist_BKGWZ_cut = arrResetHistRangeX(arr_hist_BKGWZ, min_xRange, max_xRange, 0)
    cats_arr_hist_BKGcommon.append(arr_hist_BKGcommon)
    cats_arr_hist_BKGWZ.append(arr_hist_BKGWZ)
    cats_arr_hist_BKGcommon_cut.append(arr_hist_BKGcommon_cut)
    cats_arr_hist_BKGWZ_cut.append(arr_hist_BKGWZ_cut)
  arr_hist_BKGcommon_plot=ArrLinkCats(cats_arr_hist_BKGcommon, linkcode, variable=="uT") # original histograms for plotting purpose
  arr_hist_BKGWZ_plot=ArrLinkCats(cats_arr_hist_BKGWZ, linkcode, variable=="uT") # original histograms for plotting purpose

  arr_arr_hist_MCBKG=[]
  arr_hist_BKGcommon_processed=ArrLinkCats(cats_arr_hist_BKGcommon_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  arr_hist_BKGWZ_processed=ArrLinkCats(cats_arr_hist_BKGWZ_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  arrRemoveNegBin(arr_hist_BKGcommon_processed)
  arrRemoveNegBin(arr_hist_BKGWZ_processed)

  arr_arr_hist_MCBKG.append(arr_hist_BKGcommon_processed)
  arr_arr_hist_MCBKG.append(arr_hist_BKGWZ_processed)

  ###inclusive in uT
  arr_arr_hist_MCBKG_uTinclusive=[]
  arr_hist_BKGcommon_processed_uTinclusive=ArrLinkCats(cats_arr_hist_BKGcommon_cut, linkcode, True) # fully processed histograms for the fit
  arr_hist_BKGWZ_processed_uTinclusive=ArrLinkCats(cats_arr_hist_BKGWZ_cut, linkcode, True) # fully processed histograms for the fit
  arrRemoveNegBin(arr_hist_BKGcommon_processed_uTinclusive)
  arrRemoveNegBin(arr_hist_BKGWZ_processed_uTinclusive)

  arr_arr_hist_MCBKG_uTinclusive.append(arr_hist_BKGcommon_processed_uTinclusive)
  arr_arr_hist_MCBKG_uTinclusive.append(arr_hist_BKGWZ_processed_uTinclusive)

  #the nominal BKG: sum up 2 groups of simulated BKG
  BKG_name = histname_core_part[0]
  BKG_name_uTinclusive = histname_core_part[0].replace("_uT1_", "_")
  nominal_hist_BKG_processed=SumBKGSources(arr_arr_hist_MCBKG, BKG_name +'_NominalBKG')
  nominal_hist_BKG_processed_uTinclusive=SumBKGSources(arr_arr_hist_MCBKG_uTinclusive, BKG_name_uTinclusive +'_NominalBKG')
  #BKG X-sec variations
  arr_hist_BKGcommon5TeV_processed=[]
  arr_hist_BKGcommon13TeV_processed=[]
  
  arr_hist_BKGWZ5TeVel_processed=[]
  arr_hist_BKGWZ5TeVmu_processed=[]
  arr_hist_BKGWZ13TeVel_processed=[]
  arr_hist_BKGWZ13TeVmu_processed=[]
 
  if index_CH-1<4:
    arr_hist_BKGcommon5TeV_processed=BuildBKGXsecVars(nominal_hist_BKG_processed, arr_hist_BKGcommon_processed, arr_BKGcommon_uncertainties)
    arr_hist_BKGcommon5TeV_processed+=BuildBKGXsecVars(nominal_hist_BKG_processed_uTinclusive, arr_hist_BKGcommon_processed_uTinclusive, arr_BKGcommon_uncertainties)
  else:
    arr_hist_BKGcommon13TeV_processed=BuildBKGXsecVars(nominal_hist_BKG_processed, arr_hist_BKGcommon_processed, arr_BKGcommon_uncertainties)
    arr_hist_BKGcommon13TeV_processed+=BuildBKGXsecVars(nominal_hist_BKG_processed_uTinclusive, arr_hist_BKGcommon_processed_uTinclusive, arr_BKGcommon_uncertainties)
  
  if index_CH-1<4:
    if BKGlabel_flavor=="el":
      arr_hist_BKGWZ5TeVel_processed=BuildBKGXsecVars(nominal_hist_BKG_processed, arr_hist_BKGWZ_processed, arr_BKGWZ_uncertainties)
      arr_hist_BKGWZ5TeVel_processed+=BuildBKGXsecVars(nominal_hist_BKG_processed_uTinclusive, arr_hist_BKGWZ_processed_uTinclusive, arr_BKGWZ_uncertainties)
      
    else:
      arr_hist_BKGWZ5TeVmu_processed=BuildBKGXsecVars(nominal_hist_BKG_processed, arr_hist_BKGWZ_processed, arr_BKGWZ_uncertainties)
      arr_hist_BKGWZ5TeVmu_processed+=BuildBKGXsecVars(nominal_hist_BKG_processed_uTinclusive, arr_hist_BKGWZ_processed_uTinclusive, arr_BKGWZ_uncertainties)
  else:
    if BKGlabel_flavor=="el":
      arr_hist_BKGWZ13TeVel_processed=BuildBKGXsecVars(nominal_hist_BKG_processed, arr_hist_BKGWZ_processed, arr_BKGWZ_uncertainties)
      arr_hist_BKGWZ13TeVel_processed+=BuildBKGXsecVars(nominal_hist_BKG_processed_uTinclusive, arr_hist_BKGWZ_processed_uTinclusive, arr_BKGWZ_uncertainties)
    else:
      arr_hist_BKGWZ13TeVmu_processed=BuildBKGXsecVars(nominal_hist_BKG_processed, arr_hist_BKGWZ_processed, arr_BKGWZ_uncertainties)
      arr_hist_BKGWZ13TeVmu_processed+=BuildBKGXsecVars(nominal_hist_BKG_processed_uTinclusive, arr_hist_BKGWZ_processed_uTinclusive, arr_BKGWZ_uncertainties)

if includeMJ==True:
  print("Reading multijet input...")
  pathMJ=cfg_CH["Observable"]["pathMJ"]
  fnameMJ=cfg_MJ["MJsyst"]["array_filenames"][index_CH-1]
  
  listMJhist_cats_central, listMJhist_cats_arr_vars = GetAllMJHist(pathMJ, fnameMJ, cfg_MJ["MJsyst"]["TDirCentral"], cfg_MJ["MJsyst"]["arr_sources"], histname_core_part) # central & vars, retrieve all the MJ histograms (category -> variations)
  for i_cat in range(num_cats):
    listMJhist_cats_central[i_cat]=ResetHistRangeX(listMJhist_cats_central[i_cat], min_xRange, max_xRange, 0, 0)
    listMJhist_cats_arr_vars[i_cat]=arrResetHistRangeX(listMJhist_cats_arr_vars[i_cat], min_xRange, max_xRange, 0)
  hist_MJcentral_processed=LinkCats(listMJhist_cats_central, linkcode, variable=="uT")
  hist_MJcentral_processed_uTinclusive=LinkCats(listMJhist_cats_central, linkcode, True)
  
  arr_hist_MJsyst_processed=ArrLinkCats(listMJhist_cats_arr_vars, linkcode, variable=="uT")
  arr_hist_MJsyst_processed_uTinclusive=ArrLinkCats(listMJhist_cats_arr_vars, linkcode, True)
  
  summary_MJ_vars=arr_hist_MJsyst_processed
  summary_MJ_vars+=arr_hist_MJsyst_processed_uTinclusive
  

#####for study of uncertainty decomposition
'''
special_bin=1
file_serial=""
if len(sys.argv)==2:
  special_bin=int(sys.argv[1])
  file_serial=sys.argv[1]
  print(special_bin)
hist_data_processed.SetBinContent(special_bin, hist_data_processed.GetBinContent(special_bin)+ROOT.TMath.Sqrt(hist_data_processed.GetBinContent(special_bin)))
'''

#####for making BS toys
'''
DataSeed = 10000 #set to -1 to disable data fluctuation
file_serial=""
if len(sys.argv)==2:
  DataSeed=int(sys.argv[1])
  file_serial=sys.argv[1]
  print(DataSeed)
  np.random.seed(DataSeed)
for i_bin in range(hist_data_processed.GetNbinsX()):
  if hist_data_processed.GetBinContent(i_bin+1) > 0:# '==0' causes crash when using gaus random
    s_array=np.random.normal(hist_data_processed.GetBinContent(i_bin+1),ROOT.TMath.Sqrt(hist_data_processed.GetBinContent(i_bin+1)), 1)
    hist_data_processed.SetBinContent(i_bin+1, s_array[0])
  else:
    s_array=np.random.normal(0,1,1)
'''
##### end: BS toys

#if doShapeAna==True:
#  DataIntegral=hist_data_processed.Integral()
#if doShapeAna==True:
#  DoNormalization(DataIntegral, hist_nominal_processed) # normalize nominal


## Syst. variations
#HR
if includeHR==True:
  #print("Adding recoil calibration systematic variations...")
  dir_HRstat =  prod_path_syst + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST["HRstat"+str(cme)+"TeV"]["dirname"] + '/'
  print("Adding recoil calibration systematic variations : ", dir_HRstat)
  #the prefix indicates the correlation across channels
  HRstat_corr, HRstat_sources = ReadSources( index_CH, cfg_SYST["HRstat"+str(cme)+"TeV"]["array_correlation"], cfg_SYST["HRstat"+str(cme)+"TeV"]["array_sources"])
  #print(HRstat_corr, HRstat_sources)
  arr_files_HRstat = GetArrFilesSystVars(HRstat_sources, dir_HRstat, fname_nominal)
  cats_arr_hist_HRstat=[]
  cats_arr_hist_HRstat_cut=[]
  for i_cat in range(num_cats):
    arr_hist_HRstat = GetArrHistSystVars(arr_files_HRstat, HRstat_sources, tdir_central, histname_core_part[i_cat])
    arr_hist_HRstat_cut=arrResetHistRangeX(arr_hist_HRstat, min_xRange, max_xRange, 0)
    cats_arr_hist_HRstat.append(arr_hist_HRstat)
    cats_arr_hist_HRstat_cut.append(arr_hist_HRstat_cut)
  arr_hist_HRstat_plot=ArrLinkCats(cats_arr_hist_HRstat, linkcode, variable=="uT") # original histograms for plotting purpose
  arr_hist_HRstat_processed=ArrLinkCats(cats_arr_hist_HRstat_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  arr_hist_HRstat_processed_uTinclusive=ArrLinkCats(cats_arr_hist_HRstat_cut, linkcode, True) # fully processed histograms for the fit
  
  # PDF reweighting
  if includePDF==True:
    for ihist in arr_hist_HRstat_processed:
      MultiplyPDFratio(hist_PDFreweighting, ihist)
    for ihist in arr_hist_HRstat_processed_uTinclusive:
      MultiplyPDFratio(hist_PDFreweighting_uTinclusive, ihist)

  if doShapeAna==True:
    arrDoNormalization(SignalIntegral, arr_hist_HRstat_processed)
    arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_HRstat_processed_uTinclusive)

  #print("LEN HRstat: ", len(hist_nominal_processed), len(arr_hist_HRstat_processed))
  #print("LEN HRstat uT inclusive: ", len(hist_nominal_processed_uTinclusive), len(arr_hist_HRstat_processed_uTinclusive))
  
  arrSymmetrization(hist_nominal_processed, arr_hist_HRstat_processed) # symmetrization of the systematic variations
  arrSymmetrization(hist_nominal_processed_uTinclusive, arr_hist_HRstat_processed_uTinclusive) # symmetrization of the systematic variations
  
  if index_CH-1<4:#5TeV
    summary_HRstat5TeV=arr_hist_HRstat_processed
    summary_HRstat5TeV+=arr_hist_HRstat_processed_uTinclusive
  else:#13TeV
    summary_HRstat13TeV=arr_hist_HRstat_processed
    summary_HRstat13TeV+=arr_hist_HRstat_processed_uTinclusive

  dir_HRsyst = prod_path_syst + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST["HRsyst"]["dirname"] + '/'
  #the prefix indicates the correlation across channels
  HRsyst_corr, HRsyst_sources = ReadSources( index_CH, cfg_SYST["HRsyst"]["array_correlation"], cfg_SYST["HRsyst"]["array_sources"])
  #print(HRsyst_corr, HRsyst_sources)
 
  # nominal recoil
  cats_histHR_nominal=[]
  input_fileHR_nominal = TFile.Open(dir_HRsyst + fname_nominal + '.root') # root file contains nominal

  arr_files_HRsyst = GetArrFilesSystVars(HRsyst_sources, dir_HRsyst, fname_nominal)
  cats_arr_hist_HRsyst=[]
  cats_arr_hist_HRsyst_cut=[]
  for i_cat in range(num_cats):
    # append nominal recoil
    cats_histHR_nominal.append( GetNominalHist(input_fileHR_nominal, tdir_central, histname_core_part[i_cat]) )
    
    arr_hist_HRsyst = GetArrHistSystVars(arr_files_HRsyst, HRsyst_sources, tdir_central, histname_core_part[i_cat])
    #for i_hist in arr_hist_HRsyst:
    #  print(i_hist.GetName(), i_hist.GetBinContent(31))
    if cfg_SYST["HRsyst"]["singleVar"] == True: # SETSYS is a single variation
      Fix_SingleVar(arr_hist_HRsyst, cats_histHR_nominal[i_cat], histname_core_part[i_cat], cfg_SYST["HRsyst"]["varname_to_fix"], cfg_SYST["HRsyst"]["varname_fixed_down"], cfg_SYST["HRsyst"]["varname_fixed_up"]) # lazy bug-fix
      #Fix_SingleVar(arr_hist_HRsyst, cats_hist_nominal[i_cat], histname_core_part[i_cat], cfg_SYST["HRsyst"]["varname_to_fix"], cfg_SYST["HRsyst"]["varname_fixed_down"], cfg_SYST["HRsyst"]["varname_fixed_up"])
    arr_hist_HRsyst_cut=arrResetHistRangeX(arr_hist_HRsyst, min_xRange, max_xRange, 0)
    #for i_hist in arr_hist_HRsyst_cut:
    #  print(i_hist.GetName(),i_hist.GetBinContent(1))
    cats_arr_hist_HRsyst.append(arr_hist_HRsyst)
    cats_arr_hist_HRsyst_cut.append(arr_hist_HRsyst_cut)
  arr_hist_HRsyst_plot=ArrLinkCats(cats_arr_hist_HRsyst, linkcode, variable=="uT") # original histograms for plotting purpose
  arr_hist_HRsyst_processed=ArrLinkCats(cats_arr_hist_HRsyst_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  arr_hist_HRsyst_processed_uTinclusive=ArrLinkCats(cats_arr_hist_HRsyst_cut, linkcode, True) # fully processed histograms for the fit

  # PDF reweighting
  if includePDF==True:
    for ihist in arr_hist_HRsyst_processed:
      MultiplyPDFratio(hist_PDFreweighting, ihist)
    for ihist in arr_hist_HRsyst_processed_uTinclusive:
      MultiplyPDFratio(hist_PDFreweighting_uTinclusive, ihist)
    

  if doShapeAna==True:
    arrDoNormalization(SignalIntegral, arr_hist_HRsyst_processed)
    arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_HRsyst_processed_uTinclusive)
    
  #print("LEN HRsyst: ", len(hist_nominal_processed), len(arr_hist_HRsyst_processed))
  #print("LEN HRsyst uT inclusive: ", len(hist_nominal_processed_uTinclusive), len(arr_hist_HRsyst_processed_uTinclusive))
  
  arrSymmetrization(hist_nominal_processed, arr_hist_HRsyst_processed) # symmetrization of the systematic variations
  arrSymmetrization(hist_nominal_processed_uTinclusive, arr_hist_HRsyst_processed_uTinclusive) # symmetrization of the systematic variations
  
  summary_HRsyst=arr_hist_HRsyst_processed
  summary_HRsyst+=arr_hist_HRsyst_processed_uTinclusive

#lepton calibration
if includeCalib==True:
  print("Adding lepton calibration variations...")
  if (index_CH-1)%4<2:
    if index_CH-1<4:
      lcalib_flavor="ElCalibsyst5TeV"
    else:
      lcalib_flavor="ElCalibsyst13TeV"
  else:
    lcalib_flavor="MuCalibsyst"
  
  dir_Calib = prod_path_syst + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST[lcalib_flavor]["dirname"] + '/'
  Calib_corr, Calib_sources = ReadSources( index_CH, cfg_SYST[lcalib_flavor]["array_correlation"], cfg_SYST[lcalib_flavor]["array_sources"])
  arr_files_Calib = GetArrFilesSystVars(Calib_sources, dir_Calib, fname_nominal)
  cats_arr_hist_Calib=[]
  cats_arr_hist_Calib_cut=[]
  for i_cat in range(num_cats):
    arr_hist_Calib = GetArrHistSystVars(arr_files_Calib, Calib_sources, tdir_central, histname_core_part[i_cat])
    arr_hist_Calib_cut=arrResetHistRangeX(arr_hist_Calib, min_xRange, max_xRange, 0)
    cats_arr_hist_Calib.append(arr_hist_Calib)
    cats_arr_hist_Calib_cut.append(arr_hist_Calib_cut)
  
  arr_hist_Calib_plot=ArrLinkCats(cats_arr_hist_Calib, linkcode, variable=="uT") # original histograms for plotting purpose
  arr_hist_Calib_processed=ArrLinkCats(cats_arr_hist_Calib_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  arr_hist_Calib_processed_uTinclusive=ArrLinkCats(cats_arr_hist_Calib_cut, linkcode, True) # fully processed histograms for the fit

  ######## ELECTRON CALIB FOR 5 ¡ 13 TeV
  if index_CH in (1, 2, 5, 6):
    print("ELEC SYST CALBRATION FOR 5 AND 13 TeV")
    dir_CalibElec = prod_path_syst + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST["ElCalibsyst"]["dirname"] + '/'
    Calib_corrElec, Calib_sourcesElec = ReadSources( index_CH, cfg_SYST["ElCalibsyst"]["array_correlation"], cfg_SYST["ElCalibsyst"]["array_sources"])
    arr_files_CalibElec = GetArrFilesSystVars(Calib_sourcesElec, dir_CalibElec, fname_nominal)
    cats_arr_hist_CalibElec=[]
    cats_arr_hist_Calib_cutElec=[]
    for i_cat in range(num_cats):
      arr_hist_CalibElec = GetArrHistSystVars(arr_files_CalibElec, Calib_sourcesElec, tdir_central, histname_core_part[i_cat])
      arr_hist_Calib_cutElec=arrResetHistRangeX(arr_hist_CalibElec, min_xRange, max_xRange, 0)
      cats_arr_hist_CalibElec.append(arr_hist_CalibElec)
      cats_arr_hist_Calib_cutElec.append(arr_hist_Calib_cutElec)
    
    arr_hist_Calib_plotElec=ArrLinkCats(cats_arr_hist_CalibElec, linkcode, variable=="uT") # original histograms for plotting purpose
    arr_hist_Calib_processedElec=ArrLinkCats(cats_arr_hist_Calib_cutElec, linkcode, variable=="uT") # fully processed histograms for the fit
    arr_hist_Calib_processed_uTinclusiveElec=ArrLinkCats(cats_arr_hist_Calib_cutElec, linkcode, True) # fully processed histograms for the fit

    # PDF reweighting
    if includePDF==True:
      for ihist in arr_hist_Calib_processedElec:
        MultiplyPDFratio(hist_PDFreweighting, ihist)
      for ihist in arr_hist_Calib_processed_uTinclusiveElec:
        MultiplyPDFratio(hist_PDFreweighting_uTinclusive, ihist)

    if doShapeAna==True:
      arrDoNormalization(SignalIntegral, arr_hist_Calib_processedElec)
      arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_Calib_processed_uTinclusiveElec)
    
    arrSymmetrization(hist_nominal_processed, arr_hist_Calib_processedElec) # symmetrization of the systematic variations
    arrSymmetrization(hist_nominal_processed_uTinclusive, arr_hist_Calib_processed_uTinclusiveElec) # symmetrization of the systematic variations
    
    #save summary
    summary_ElCalibsyst=arr_hist_Calib_processedElec
    summary_ElCalibsyst+=arr_hist_Calib_processed_uTinclusiveElec   

  # PDF reweighting
  if includePDF==True:
    for ihist in arr_hist_Calib_processed:
      MultiplyPDFratio(hist_PDFreweighting, ihist)
    for ihist in arr_hist_Calib_processed_uTinclusive:
      MultiplyPDFratio(hist_PDFreweighting_uTinclusive, ihist)

  if doShapeAna==True:
    arrDoNormalization(SignalIntegral, arr_hist_Calib_processed)
    arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_Calib_processed_uTinclusive)
    
  #print("LEN CALIB: ", len(hist_nominal_processed), len(arr_hist_Calib_processed))
  #print("LEN CALIB: ", len(hist_nominal_processed_uTinclusive), len(arr_hist_Calib_processed_uTinclusive))
  
  arrSymmetrization(hist_nominal_processed, arr_hist_Calib_processed) # symmetrization of the systematic variations
  arrSymmetrization(hist_nominal_processed_uTinclusive, arr_hist_Calib_processed_uTinclusive) # symmetrization of the systematic variations
  
  if lcalib_flavor=="ElCalibsyst5TeV":
    summary_ElCalibsyst5TeV=arr_hist_Calib_processed
    summary_ElCalibsyst5TeV+=arr_hist_Calib_processed_uTinclusive
    
  elif lcalib_flavor=="ElCalibsyst13TeV":
    summary_ElCalibsyst13TeV=arr_hist_Calib_processed
    summary_ElCalibsyst13TeV+=arr_hist_Calib_processed_uTinclusive
    
  else: # MuCalib
    ### test the reduction of muon calibration systematics
    ###print("Test for mW workshop: MuCalib/4")
    ###ScaleDownVars(hist_nominal_processed, arr_hist_Calib_processed)
    summary_MuCalibsyst=arr_hist_Calib_processed
    summary_MuCalibsyst+=arr_hist_Calib_processed_uTinclusive
    

#lepton SF
if includeSF==True:
  type_SF=[]
  type_arr_hist_SF_plot=[]
  type_arr_hist_SF_processed=[]
  type_arr_hist_SF_processed_uTinclusive=[]
  if (index_CH-1)%4<2:
    type_SF=["ElecSF_reco", "ElecSF_id"+str(cme)+"TeV", "ElecSF_iso"+str(cme)+"TeV", "ElecSF_trig"+str(cme)+"TeV"]
  else:
    type_SF=["MuonSF_reco", "MuonSF_ttva"+str(cme)+"TeV", "MuonSF_iso"+str(cme)+"TeV", "MuonSF_trig"+str(cme)+"TeV"]
  for i_type in range(len(type_SF)): # loop over types of SF
    dir_SF = prod_path_syst + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST[type_SF[i_type]]["dirname"] + '/'
    SF_corr, SF_sources = ReadSources( index_CH, cfg_SYST[type_SF[i_type]]["array_correlation"], cfg_SYST[type_SF[i_type]]["array_sources"])
    # read SF variations
    print("Adding "+type_SF[i_type]+" variations...")
    str_list_SF_vars=arr_GetInputVarsNames(dir_SF, fname_nominal, tdir_vars,histname_core_part,[]) # returns a list in categories
    cats_arr_hist_SF=arr_GetArrHistSystVars_SF(dir_SF, fname_nominal, str_list_SF_vars, tdir_vars, histname_core_part, cats_hist_nominal) # already a list in categories
    cats_arr_hist_SF_cut=[]
    for i_cat in range(num_cats):
      #####
      if "MuonSF_trig" in type_SF[i_type]:
        FixSyst_MuonSF_trig(cats_arr_hist_SF[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat]) # MuTrigSys_PtEta_corr_iso_loose_avg MuTrigSys_PtEta_corr_dPhi_avg, MuTrigSys_PtEta_corr_noIP_avg, MuTrigSys_PtEta_corr_iso_tight_avg, MuTrigSys_PtEta_corr_mlltight_avg
        #Fix_SingleVar(cats_arr_hist_SF[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat], "MuTrigSys_PtEta_corr_iso_loose_avg", "MuTrigSys_PtEta_corr_iso_loose_avg_down", "MuTrigSys_PtEta_corr_iso_loose_avg_up" )
        Fix_SingleVar(cats_arr_hist_SF[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat], "MuTrigSys_PtEta_corr_dPhi_avg", "MuTrigSys_PtEta_corr_dPhi_down", "MuTrigSys_PtEta_corr_dPhi_up" )
        Fix_SingleVar(cats_arr_hist_SF[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat], "MuTrigSys_PtEta_corr_noIP_avg", "MuTrigSys_PtEta_corr_noIP_down" ,"MuTrigSys_PtEta_corr_noIP_up" )
        #Fix_SingleVar(cats_arr_hist_SF[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat], "MuTrigSys_PtEta_corr_iso_tight_avg", "MuTrigSys_PtEta_corr_iso_tight_avg_down" ,"MuTrigSys_PtEta_corr_iso_tight_avg_up" )
        Fix_SingleVar(cats_arr_hist_SF[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat], "MuTrigSys_PtEta_corr_mlltight_avg", "MuTrigSys_PtEta_corr_mlltight_down", "MuTrigSys_PtEta_corr_mlltight_up" )
    
      arr_hist_SF_cut=arrResetHistRangeX(cats_arr_hist_SF[i_cat], min_xRange, max_xRange, 0) # set the fit range in each category
      #print("category"+str(i_cat+1), "number of SF variations: ", len(arr_hist_SF_cut))
      cats_arr_hist_SF_cut.append(arr_hist_SF_cut)
    type_arr_hist_SF_plot.append( ArrLinkCats( cats_arr_hist_SF, linkcode , variable=="uT"))
    this_arr_hist_SF_processed=ArrLinkCats( cats_arr_hist_SF_cut, linkcode , variable=="uT")
    this_arr_hist_SF_processed_uTinclusive=ArrLinkCats( cats_arr_hist_SF_cut, linkcode, True)
    
     # PDF reweighting
    if includePDF==True:
      for ihist in this_arr_hist_SF_processed:
        MultiplyPDFratio(hist_PDFreweighting, ihist)
      for ihist in this_arr_hist_SF_processed_uTinclusive:
        MultiplyPDFratio(hist_PDFreweighting_uTinclusive, ihist)

    if doShapeAna==True:
      arrDoNormalization(SignalIntegral, this_arr_hist_SF_processed)
      arrDoNormalization(SignalIntegral_uTinclusive, this_arr_hist_SF_processed_uTinclusive)
      
    #print("LEN SF: ", len(hist_nominal_processed), len(this_arr_hist_SF_processed))
    #print("LEN SF uT inclusive: ", len(hist_nominal_processed_uTinclusive), len(this_arr_hist_SF_processed_uTinclusive))
    
    arrSymmetrization(hist_nominal_processed, this_arr_hist_SF_processed)
    arrSymmetrization(hist_nominal_processed_uTinclusive, this_arr_hist_SF_processed_uTinclusive)
    
    type_arr_hist_SF_processed.append( this_arr_hist_SF_processed )
    type_arr_hist_SF_processed_uTinclusive.append( this_arr_hist_SF_processed_uTinclusive )
    
  if (index_CH-1)%4<2:
    summary_ElecSF_reco=type_arr_hist_SF_processed[0]
    summary_ElecSF_reco+=type_arr_hist_SF_processed_uTinclusive[0]
    if index_CH-1<4:#5TeV
      summary_ElecSF_id5TeV=type_arr_hist_SF_processed[1]
      summary_ElecSF_iso5TeV=type_arr_hist_SF_processed[2]
      summary_ElecSF_trig5TeV=type_arr_hist_SF_processed[3]

      summary_ElecSF_id5TeV+=type_arr_hist_SF_processed_uTinclusive[1]
      summary_ElecSF_iso5TeV+=type_arr_hist_SF_processed_uTinclusive[2]
      summary_ElecSF_trig5TeV+=type_arr_hist_SF_processed_uTinclusive[3]
    else:#13TeV
      summary_ElecSF_id13TeV=type_arr_hist_SF_processed[1]
      summary_ElecSF_iso13TeV=type_arr_hist_SF_processed[2]
      summary_ElecSF_trig13TeV=type_arr_hist_SF_processed[3]

      summary_ElecSF_id13TeV+=type_arr_hist_SF_processed_uTinclusive[1]
      summary_ElecSF_iso13TeV+=type_arr_hist_SF_processed_uTinclusive[2]
      summary_ElecSF_trig13TeV+=type_arr_hist_SF_processed_uTinclusive[3]
  else:
    summary_MuonSF_reco=type_arr_hist_SF_processed[0]
    summary_MuonSF_reco+=type_arr_hist_SF_processed_uTinclusive[0]
    if index_CH-1<4:#5TeV
      summary_MuonSF_ttva5TeV=type_arr_hist_SF_processed[1]
      summary_MuonSF_iso5TeV=type_arr_hist_SF_processed[2]
      summary_MuonSF_trig5TeV=type_arr_hist_SF_processed[3]

      summary_MuonSF_ttva5TeV+=type_arr_hist_SF_processed_uTinclusive[1]
      summary_MuonSF_iso5TeV+=type_arr_hist_SF_processed_uTinclusive[2]
      summary_MuonSF_trig5TeV+=type_arr_hist_SF_processed_uTinclusive[3]
    else:#13TeV
      summary_MuonSF_ttva13TeV=type_arr_hist_SF_processed[1]
      summary_MuonSF_iso13TeV=type_arr_hist_SF_processed[2]
      summary_MuonSF_trig13TeV=type_arr_hist_SF_processed[3]

      summary_MuonSF_ttva13TeV+=type_arr_hist_SF_processed_uTinclusive[1]
      summary_MuonSF_iso13TeV+=type_arr_hist_SF_processed_uTinclusive[2]
      summary_MuonSF_trig13TeV+=type_arr_hist_SF_processed_uTinclusive[3]

'''
# PDF uncertainties
cats_PDFcentral=[]
cats_PDFcentral_cut=[]
if includePDF==True:
  print("Adding PDF variations...")
  dir_PDF=prod_path_syst + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST["PDF14200"]["dirname"] + '/'
  fname_PDF14200=cfg_SYST["PDF14200"]["array_filenames"][index_CH-1]
  PDF14200_corr, PDF14200_sources = ReadSources( index_CH, cfg_SYST["PDF14200"]["array_correlation"], cfg_SYST["PDF14200"]["array_sources"])
  str_list_PDF14200_vars=arr_GetInputVarsNames(dir_PDF, fname_PDF14200, tdir_vars,histname_core_part, PDF14200_sources) # returns a list in categories
  str_list_PDF_central=GetCentralPDF(str_list_PDF14200_vars) # the first string in each category is the name for the central value
  cats_arr_hist_PDF14200, cats_PDFcentral = arr_GetArrHistSystVars_PDF(cats_hist_nominal, dir_PDF, fname_PDF14200, str_list_PDF_central, str_list_PDF14200_vars, tdir_vars, histname_core_part) # read all the PDF variations
  #cats_arr_hist_PDF14200=arr_GetArrHistSystVars_PDF(tdir_central, dir_PDF, fname_PDF14200, str_list_PDF14200_vars, tdir_vars, histname_core_part) # read all the PDF variations
  cats_arr_hist_PDF14200_cut=[]
  for i_cat in range(num_cats):
    if cfg_SYST["PDF14200"]["singleVar"] == True: # 14257 is a single variation
      #Fix_SingleVar(cats_arr_hist_PDF14200[i_cat], cats_hist_nominal[i_cat], histname_core_part[i_cat], cfg_SYST["PDF14200"]["varname_to_fix"], cfg_SYST["PDF14200"]["varname_fixed_down"], cfg_SYST["PDF14200"]["varname_fixed_up"]) 
      Fix_SingleVar(cats_arr_hist_PDF14200[i_cat], cats_PDFcentral[i_cat], histname_core_part[i_cat], cfg_SYST["PDF14200"]["varname_to_fix"], cfg_SYST["PDF14200"]["varname_fixed_down"], cfg_SYST["PDF14200"]["varname_fixed_up"]) 
    arr_hist_PDF14200_cut=arrResetHistRangeX(cats_arr_hist_PDF14200[i_cat], min_xRange, max_xRange, 0) # set the fit range in each category
    cats_arr_hist_PDF14200_cut.append(arr_hist_PDF14200_cut)
    cats_PDFcentral_cut.append( ResetHistRangeX(cats_PDFcentral[i_cat], min_xRange, max_xRange, 0, 0) )

  hist_PDFcentral_processed=LinkCats(cats_PDFcentral_cut, linkcode, variable=="uT")
  arr_hist_PDF14200_plot=ArrLinkCats(cats_arr_hist_PDF14200, linkcode, variable=="uT") # original histograms for plotting purpose
  arr_hist_PDF14200_processed=ArrLinkCats(cats_arr_hist_PDF14200_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  #arrSymmetrization(hist_nominal_processed, arr_hist_PDF14200_processed) # symmetrization of the systematic variations
  #arrSymmetrization(hist_PDFcentral_processed, arr_hist_PDF14200_processed) # symmetrization of the systematic variations
  print("asymmetric PDF variations!!!")
  summary_PDF=arr_hist_PDF14200_processed # only the 14200 set is included for now
  
  #make the PDF reweighting ratio
  hist_PDFreweighting=hist_PDFcentral_processed.Clone('hist_PDFratio')
  hist_PDFreweighting.Divide(hist_nominal_processed)
  for ibin in range(hist_PDFreweighting.GetNbinsX()):
    hist_PDFreweighting.SetBinError(ibin+1, 0)
'''

# WpT
if includeWpT==True:
  print("Adding WpT variations...")
  WpT_sign="plus"
  if "minus" in process:
    WpT_sign="minus"
  dir_WpTVar =  prod_path_syst + 'WmassAnalysis_w'+process+'_MC_'+str(cme)+'TeV/'+cfg_SYST["WpT"+str(cme)+"TeV"+WpT_sign]["dirname"] + '/'
  #the prefix indicates the correlation across channels
  WpTVar_corr, WpTVar_sources = ReadSources( index_CH, cfg_SYST["WpT"+str(cme)+"TeV"+WpT_sign]["array_correlation"], cfg_SYST["WpT"+str(cme)+"TeV"+WpT_sign]["array_sources"] )
  #print(WpTVar_corr, WpTVar_sources)
  arr_files_WpTVar = GetArrFilesSystVars(WpTVar_sources, dir_WpTVar, fname_nominal)
  cats_arr_hist_WpTVar=[]
  cats_arr_hist_WpTVar_cut=[]
  for i_cat in range(num_cats):
    arr_hist_WpTVar = GetArrHistSystVars(arr_files_WpTVar, WpTVar_sources, tdir_central, histname_core_part[i_cat])
    arr_hist_WpTVar_cut=arrResetHistRangeX(arr_hist_WpTVar, min_xRange, max_xRange, 0)
    cats_arr_hist_WpTVar.append(arr_hist_WpTVar)
    cats_arr_hist_WpTVar_cut.append(arr_hist_WpTVar_cut)
  arr_hist_WpTVar_plot=ArrLinkCats(cats_arr_hist_WpTVar, linkcode, variable=="uT") # original histograms for plotting purpose
  arr_hist_WpTVar_processed=ArrLinkCats(cats_arr_hist_WpTVar_cut, linkcode, variable=="uT") # fully processed histograms for the fit
  arr_hist_WpTVar_processed_uTinclusive=ArrLinkCats(cats_arr_hist_WpTVar_cut, linkcode, True) # fully processed histograms for the fit

  # PDF reweighting
  if includePDF==True:
    for ihist in arr_hist_WpTVar_processed:
      MultiplyPDFratio(hist_PDFreweighting, ihist)
    for ihist in arr_hist_WpTVar_processed_uTinclusive:
      MultiplyPDFratio(hist_PDFreweighting_uTinclusive, ihist)

  if doShapeAna==True:
      arrDoNormalization(SignalIntegral, arr_hist_WpTVar_processed)
      arrDoNormalization(SignalIntegral_uTinclusive, arr_hist_WpTVar_processed_uTinclusive)
      
  #print("LEN WPT: ", len(hist_nominal_processed), len(arr_hist_WpTVar_processed))
  #print("LEN WPT uT inclusive: ", len(hist_nominal_processed_uTinclusive), len(arr_hist_WpTVar_processed_uTinclusive))
  
  arrSymmetrization(hist_nominal_processed, arr_hist_WpTVar_processed) # symmetrization of the systematic variations
  arrSymmetrization(hist_nominal_processed_uTinclusive, arr_hist_WpTVar_processed_uTinclusive) # symmetrization of the systematic variations
  
  if index_CH==1 or index_CH==3:
    summary_WpT5TeVminus=arr_hist_WpTVar_processed
    summary_WpT5TeVminus+=arr_hist_WpTVar_processed_uTinclusive
  elif index_CH==2 or index_CH==4:
    summary_WpT5TeVplus=arr_hist_WpTVar_processed
    summary_WpT5TeVplus+=arr_hist_WpTVar_processed_uTinclusive
  elif index_CH==5 or index_CH==7:
    summary_WpT13TeVminus=arr_hist_WpTVar_processed
    summary_WpT13TeVminus+=arr_hist_WpTVar_processed_uTinclusive
  else:
    summary_WpT13TeVplus=arr_hist_WpTVar_processed
    summary_WpT13TeVplus+=arr_hist_WpTVar_processed_uTinclusive

# External EW correction
if includeEW==True:
  print("Adding EW correction variations...")
  EWcorr_cfg = cfg_CH["Observable"]
  EWcorr_hist_name = f"{cme}TeV_W{process}"
  EWcorr_file = ""
  if variable == "mT":
    EWcorr_file = EWcorr_cfg.get("file_EWcorr_mT", "")
  elif variable == "ptl":
    EWcorr_file = EWcorr_cfg.get("file_EWcorr_ptl", "")

  EWcorr_path = EWcorr_cfg.get("path_EWcorr", "")
  EWcorr_fullpath = EWcorr_file
  if EWcorr_path != "":
    EWcorr_fullpath = os.path.join(EWcorr_path, EWcorr_file)

  if EWcorr_file == "":
    print("Warning: includeEW=True but correction file is not configured. Skipping EWcorr.")
  elif not os.path.exists(EWcorr_fullpath):
    print("Warning: EW correction file does not exist:", EWcorr_fullpath)
  else:
    EWcorr_input = TFile.Open(EWcorr_fullpath, "READ")
    EWcorr_hist = EWcorr_input.Get(EWcorr_hist_name)
    if not EWcorr_hist:
      print("Warning: cannot find EW correction histogram:", EWcorr_hist_name)
    else:
      arr_hist_EW_processed = BuildEWCorrectionVars(cats_hist_nominal_cut, histname_core_part, EWcorr_hist, variable, linkcode)

      if len(arr_hist_EW_processed):
        print("EW processed variations:", len(arr_hist_EW_processed))
        print("EW processed Nbins:", [h.GetNbinsX() for h in arr_hist_EW_processed])

        if includePDF==True:
          for ihist in arr_hist_EW_processed:
            MultiplyPDFratio(hist_PDFreweighting, ihist)

        if doShapeAna==True:
          arrDoNormalization(SignalIntegral, arr_hist_EW_processed)

        arrSymmetrization(hist_nominal_processed, arr_hist_EW_processed)
        summary_EW = arr_hist_EW_processed
      else:
        print("Warning: EWcorr produced no valid histograms after EW build/sanitization.")
    EWcorr_input.Close()

##save the summary of histograms in this channel
print("Save intermediate root files...")
label_link=""
if linkcode==0: # joint fit
  label_link="_2Dcategorization"
elif linkcode==-1: # inclusive fit
  label_link="_inclusive"
else:
  label_link="_cat"+str(linkcode)
#####     1. Signal part     #####
summary_signal_out = TFile.Open(outpath + "/summary_signal_W"+process+str(cme)+"TeV"+label_link+f"_{variable}.root","RECREATE")
#write data
summary_signal_out.mkdir("data")
summary_signal_out.cd("data")
if doLumiMulti:
  hist_data_processed.Scale(LumiMulti)
  hist_data_processed_uTinclusive.Scale(LumiMulti)
hist_data_processed.Write()
hist_data_processed_uTinclusive.Write()
summary_signal_out.cd()
#write nominal & mW templates
summary_signal_out.mkdir("nominal")
summary_signal_out.cd("nominal")
if doLumiMulti:
  hist_nominal_processed.Scale(LumiMulti)
hist_nominal_processed.Write()
if doLumiMulti:
  hist_nominal_processed_uTinclusive.Scale(LumiMulti)
hist_nominal_processed_uTinclusive.Write()
for i_var in arr_hist_MassTemplates_processed:
  if doLumiMulti:
    i_var.Scale(LumiMulti)
  i_var.Write()
for i_var in arr_hist_MassTemplates_processed_uTinclusive:
  if doLumiMulti:
    i_var.Scale(LumiMulti)
  i_var.Write()
summary_signal_out.cd()
#write systematics. The name of TDirectory has to be consistent with that in the config
write_syst_vars(summary_signal_out, pdf_index, summary_PDF, doLumiMulti, LumiMulti, True, cfg_SYST[pdf_index]['isHessian'])

write_syst_vars(summary_signal_out, "HRstat5TeV", summary_HRstat5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "HRstat13TeV", summary_HRstat13TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "HRsyst", summary_HRsyst, doLumiMulti, LumiMulti)

write_syst_vars(summary_signal_out, "ElCalibsyst5TeV", summary_ElCalibsyst5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElCalibsyst13TeV", summary_ElCalibsyst13TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElCalibsyst", summary_ElCalibsyst, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuCalibsyst", summary_MuCalibsyst, doLumiMulti, LumiMulti)

write_syst_vars(summary_signal_out, "ElecSF_reco", summary_ElecSF_reco, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElecSF_id5TeV", summary_ElecSF_id5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElecSF_id13TeV", summary_ElecSF_id13TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElecSF_iso5TeV", summary_ElecSF_iso5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElecSF_iso13TeV", summary_ElecSF_iso13TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElecSF_trig5TeV", summary_ElecSF_trig5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "ElecSF_trig13TeV", summary_ElecSF_trig13TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuonSF_reco", summary_MuonSF_reco, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuonSF_ttva5TeV", summary_MuonSF_ttva5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuonSF_ttva13TeV", summary_MuonSF_ttva13TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuonSF_iso5TeV", summary_MuonSF_iso5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuonSF_iso13TeV", summary_MuonSF_iso13TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuonSF_trig5TeV", summary_MuonSF_trig5TeV, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "MuonSF_trig13TeV", summary_MuonSF_trig13TeV, doLumiMulti, LumiMulti)


write_syst_vars(summary_signal_out, "WpT5TeVminus", summary_WpT5TeVminus, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "WpT5TeVplus", summary_WpT5TeVplus, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "WpT13TeVminus", summary_WpT13TeVminus, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "WpT13TeVplus", summary_WpT13TeVplus, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "Ai", summary_Ai, doLumiMulti, LumiMulti)
write_syst_vars(summary_signal_out, "EWcorr", summary_EW, doLumiMulti, LumiMulti)

summary_signal_out.Close()
print("SAVING: ", summary_signal_out.GetName())

#####     2. BKG part     #####
if includeBKG:
  summary_BKG_out = TFile.Open(outpath + "/summary_BKG_W"+process+str(cme)+"TeV"+label_link+f"_{variable}.root","RECREATE")
  summary_BKG_out.mkdir("nominal")
  summary_BKG_out.cd("nominal")
  if doLumiMulti:
    nominal_hist_BKG_processed.Scale(LumiMulti)
  nominal_hist_BKG_processed.Write()
  if doLumiMulti:
    nominal_hist_BKG_processed_uTinclusive.Scale(LumiMulti)
  nominal_hist_BKG_processed_uTinclusive.Write()
  summary_BKG_out.cd()
  write_syst_vars(summary_BKG_out, "BKG_Xsec_common5TeV", arr_hist_BKGcommon5TeV_processed, doLumiMulti, LumiMulti)
  write_syst_vars(summary_BKG_out, "BKG_Xsec_common13TeV", arr_hist_BKGcommon13TeV_processed, doLumiMulti, LumiMulti)
  write_syst_vars(summary_BKG_out, "BKG_Xsec_WZ5TeVel", arr_hist_BKGWZ5TeVel_processed, doLumiMulti, LumiMulti)
  write_syst_vars(summary_BKG_out, "BKG_Xsec_WZ5TeVmu", arr_hist_BKGWZ5TeVmu_processed, doLumiMulti, LumiMulti)
  write_syst_vars(summary_BKG_out, "BKG_Xsec_WZ13TeVel", arr_hist_BKGWZ13TeVel_processed, doLumiMulti, LumiMulti)
  write_syst_vars(summary_BKG_out, "BKG_Xsec_WZ13TeVmu", arr_hist_BKGWZ13TeVmu_processed, doLumiMulti, LumiMulti)
  summary_BKG_out.Close()
  print("SAVING: ", summary_BKG_out.GetName())

#####     3. Multijet part     #####
if includeMJ:
  summary_MJ_out = TFile.Open(outpath + "/summary_MJ_W"+process+str(cme)+"TeV"+label_link+f"_{variable}.root","RECREATE")
  summary_MJ_out.mkdir("nominal")
  summary_MJ_out.cd("nominal")
  if doLumiMulti:
    hist_MJcentral_processed.Scale(LumiMulti)
  hist_MJcentral_processed.Write()
  if doLumiMulti:
    hist_MJcentral_processed_uTinclusive.Scale(LumiMulti)
  hist_MJcentral_processed_uTinclusive.Write()

  summary_MJ_out.cd()
  write_syst_vars(summary_MJ_out, "MJsyst", summary_MJ_vars, doLumiMulti, LumiMulti)
  print("SAVING: ", summary_MJ_out.GetName())

print("Channel "+str(index_CH)+" done.")
