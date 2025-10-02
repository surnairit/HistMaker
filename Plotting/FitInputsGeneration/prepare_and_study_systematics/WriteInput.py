from methods_DoWrite import *
import sys

# Handle input args
if len(sys.argv) < 5:
    print("Usage: python WriteInput.py <some_number> <yaml_file> <comma_separated_channel_indices> <input_dir> <uTinclusive> <yaml_path> <pdf_index> <mW_signal.yaml>")
    sys.exit(1)

some_number = int(sys.argv[1])
str_CH_config = sys.argv[2]
channel_list_raw = sys.argv[3]
input_dir = sys.argv[4]
uTinclusive = sys.argv[5].lower() in ("true", "1", "yes")
yaml_path = sys.argv[6]
pdf_index = sys.argv[7]
mw_yaml = sys.argv[8]

print("INIT: WriteInput.py")
print(f"YAML config: {str_CH_config}")
print(f"Channel list (raw): {channel_list_raw}")
print(f"Input directory: {input_dir}")
print(f"uT inclusive: {input_dir}")

list_index_CH = [int(i) for i in channel_list_raw.split(',')]

print("WriteInput.py: YAML", str_CH_config)
print("Preparing channels: ", list_index_CH)

# Read channel config
with open(str_CH_config, "r") as yaml_CH:
  cfg_CH = yaml.safe_load(yaml_CH)

# Read systematics config
with open(f"{input_dir}/{mw_yaml}", "r") as yaml_SYST:
  cfg_SYST = yaml.safe_load(yaml_SYST)
with open(f"{yaml_path}/mWsyst_BKG.yaml", "r") as yaml_BKG:
  cfg_BKG = yaml.safe_load(yaml_BKG)
with open(f"{yaml_path}/mWsyst_MJ.yaml", "r") as yaml_MJ:
  cfg_MJ = yaml.safe_load(yaml_MJ)

# The root files
#list_index_CH=[1, 2, 3, 4]
#list_index_CH=[1]
# list_index_CH=[1, 2, 3, 4, 5, 6, 7, 8]

list_input_signal=[]
list_input_BKG=[]
list_input_MJ=[]

categorization_appendix="inclusive" # default is inclusive (-1)
if cfg_CH["Observable"]["linkcode"]==0: # (uT, lEta)
  categorization_appendix="2Dcategorization"

includeBKG=cfg_CH["IncludeSyst"]["includeBKG"]
includeMJ=cfg_CH["IncludeSyst"]["includeMJ"]

for i_ch in range(len(list_index_CH)):
  index_CH=list_index_CH[i_ch]
  # center of mass energy: 5 or 13 TeV
  this_cme=5
  if index_CH>4:
    this_cme=13
  # W decay
  str_process="minusenu"
  if index_CH%4==2:
    str_process="plusenu"
  elif index_CH%4==3:
    str_process="minusmunu"
  elif index_CH%4==0:
    str_process="plusmunu"
  list_input_signal.append(input_dir + "/summary_signal_W"+str_process+str(this_cme)+"TeV_"+categorization_appendix+f"_{cfg_CH['Observable']['variable']}.root")
  
  # EW+top background
  if includeBKG:
    list_input_BKG.append(input_dir + "/summary_BKG_W"+str_process+str(this_cme)+"TeV_"+categorization_appendix+f"_{cfg_CH['Observable']['variable']}.root")
  # MJ background
  if includeMJ:
    list_input_MJ.append(input_dir + "/summary_MJ_W"+str_process+str(this_cme)+"TeV_"+categorization_appendix+f"_{cfg_CH['Observable']['variable']}.root")

print("LIST", list_input_signal)
print("LIST BKG", list_input_BKG)
print("LIST MJ", list_input_MJ)

# MC statistics
isPoissonScaling=False # An aggressive approximation, not used anymore
doBBL=True # Default HistFactory prescription, a robust and reliable choice

#pseudo data
isPseudoData=cfg_CH["PseudoData"]["isPseudoData"]
doFluctuation=0 # random seed for statistical fluctuation of the pseudo data 10000
NumBStoys=100 # number of BS toys
# Do NP reduction
isReduceNPtotal=False # NP reduction to the total covariance of experimental systematics
print("NPs reduction?", isReduceNPtotal)
trunc_level=1e-2 # 1e-2, those uncertainty with small systematic variations are considered to be bin-by-bin uncorrelated

# Read all the systematics names, their correlations and the corresponding NP features
#1. Signal part
arr_syst_correlation=[]
arr_NPtype=[]
arr_syst_groups=[]
arr_syst_correlation, arr_NPtype, arr_syst_groups=GetAllSystNames(cfg_SYST)
#2. BKG part
arr_syst_correlation_BKG=[]
arr_NPtype_BKG=[]
arr_syst_groups_BKG=[]
arr_syst_correlation_BKG, arr_NPtype_BKG, arr_syst_groups_BKG=GetAllSystNames(cfg_BKG)
#3. MJ part
arr_syst_correlation_MJ=[]
arr_NPtype_MJ=[]
arr_syst_groups_MJ=[]
arr_syst_correlation_MJ, arr_NPtype_MJ, arr_syst_groups_MJ=GetAllSystNames(cfg_MJ)

# Read all the histograms
#1. Signal part
AllNominalHist=[] # channel -> a list of nominal+templates (signal part)
AllDataHist=[] # channel -> data
AllSystHist=[] # channel -> syst. group -> a list of variation (signal part)
for fname_input in list_input_signal:
  temp_list=GetAllHistograms(fname_input, arr_syst_groups, "nominal", "data", uTinclusive)
  AllNominalHist.append(temp_list[0])
  AllDataHist.append(temp_list[1])
  AllSystHist.append(temp_list[2])

'''
print("I AM HERE", cfg_SYST[pdf_index]['isHessian'])
if cfg_SYST[pdf_index]['isHessian'] == False:

  for i in AllSystHist:
    for j in i:
      print("SIZE = ", len(j))
      for k in j:
        print(k.GetName())
      print(" ")
    print(" ")

print(arr_syst_groups)
'''


# For each channel, save the bin-by-bin uncorrelated errors other than data stat.
AllUncorrErr=[]
for i_hist in range(len(AllNominalHist)):
  thishist_UncorrErr = AllNominalHist[i_hist][0].Clone()
  histname_UncorrErr = AllNominalHist[i_hist][0].GetName()+'_ch'+str(list_index_CH[i_hist])+'_Uncorr'
  thishist_UncorrErr.SetName(histname_UncorrErr)
  AllUncorrErr.append(thishist_UncorrErr) # the statistical uncertainty of signal MC

#2. BKG part
AllNominalHist_BKG=[] # channel -> nominal (BKG part)
AllSystHist_BKG=[] # channel -> syst. group -> a list of variations (BKG part)
if includeBKG:
  for fname_input in list_input_BKG:
    temp_list=GetAllHistograms_BKG(fname_input, arr_syst_groups_BKG, "nominal", uTinclusive)
    AllNominalHist_BKG.append(temp_list[0])
    AllSystHist_BKG.append(temp_list[1])
  if isPoissonScaling:
    ArrAddUncorrError(AllUncorrErr, AllNominalHist_BKG) # add the bin-by-bin uncorrelated error in each channel

#3. MJ part
AllNominalHist_MJ = [] # channel -> MJ central value
AllSystHist_MJ = [] # channel -> syst. group (according to the correlation) -> a list of variations (MJ part)
if includeMJ:
  for fname_input in list_input_MJ:
    temp_list=GetAllHistograms_BKG(fname_input, arr_syst_groups_MJ, "nominal", uTinclusive)
    AllNominalHist_MJ.append(temp_list[0])
    AllSystHist_MJ.append(temp_list[1])
  if isPoissonScaling:
    ArrAddUncorrError(AllUncorrErr, AllNominalHist_MJ) # add the bin-by-bin uncorrelated error in each channel

#debug
#print(len(AllSystHist[0][0]), arr_syst_groups[0])

total_Nbins, arr_Nbins, arr_bin_edges=GetNbinsPerChannel(AllDataHist) # get the total number of bins, as well as the number of bins in each channel
print("Total number of bins to fit = " + str(total_Nbins) + ", number of bins in each channel: " + str(arr_Nbins)+" -> up edges: " + str(arr_bin_edges))

if isPseudoData==1:
  for i_ch in range(len(AllDataHist)):
    if includeBKG:
      AllDataHist[i_ch].Add(AllNominalHist_BKG[i_ch]) # if there are backgrounds, add them to tbe pseudo-data
    if includeMJ:
      AllDataHist[i_ch].Add(AllNominalHist_MJ[i_ch]) # if there are multijet, add them to tbe pseudo-data
    for i_bin in range(AllDataHist[i_ch].GetNbinsX()):
      AllDataHist[i_ch].SetBinError(i_bin+1, ROOT.TMath.Sqrt(AllDataHist[i_ch].GetBinContent(i_bin+1))) # modify the bin error of data

# for unc. decomposition
###special_bin=1
###file_serial=""
###if len(sys.argv)==2:
###  special_bin=int(sys.argv[1])
###  file_serial=sys.argv[1]
###print(special_bin)
#AllDataHist[0].SetBinContent(special_bin, AllDataHist[0].GetBinContent(special_bin)+ROOT.TMath.Sqrt(AllDataHist[0].GetBinContent(special_bin)))
# end: unc. decomposition

# systematics
#### note: len(AllSystHist[i]) == len(arr_syst_correlation), syst deviation = syst variation - nominal
#1. Signal part
LabelVarCorr(AllNominalHist, AllSystHist, list_index_CH, arr_syst_correlation)

# NP reduction, Poisson scaling/BBL
arr_hist_debug=[]
arr_group_ch_smallerror = [] # save the small errors in the format: groups of systematics -> channels
for i_group in range(len(arr_syst_correlation)):
  #print("DIRECTORIES", arr_syst_groups[i_group])
  arr_thisgroup_vars = []
  if isReduceNPtotal==True and arr_NPtype[i_group]=='exp':
    dummy_nominal, arr_thisgroup_vars=BuildGroupVars(i_group, AllNominalHist, AllSystHist, arr_Nbins, list_index_CH, arr_syst_correlation) # link the correlated variations into one histogram
    '''
    #debug
    if arr_syst_groups[i_group]=="ElCalibsyst5TeV":
      for i_hist in range(len(arr_thisgroup_vars)):
        debug_var=arr_thisgroup_vars[i_hist].Clone()
        for i_bin in range(AllSystHist[1][i_group][i_hist].GetNbinsX()):
	  debug_var.SetBinContent(i_bin+21, debug_var.GetBinContent(i_bin+21)-AllSystHist[1][i_group][i_hist].GetBinContent(i_bin+1))
        arr_hist_debug.append(debug_var)
    #end debug
    '''
    # check if the list is empty
    if len(arr_thisgroup_vars):
      # CovM: covariance matrix of systematics, SigmaM: error matrix of systematics, list_systname: a list of names for the original variations
      CovM_group, SigmaM_group, list_systname_group=BuildCovM(arr_thisgroup_vars)
      arr_thisgroup_vars, hist_thisgroup_smallerror=BuildNewVars(CovM_group, SigmaM_group, list_systname_group, dummy_nominal, arr_syst_groups[i_group], trunc_level, this_cme, str_process, cfg_CH['Observable']['variable'], input_dir) # use a dummy for naming, the last argument is for the level of truncation (0~1)
      SplitGroupVars(i_group, AllSystHist, arr_thisgroup_vars, arr_Nbins, list_index_CH, arr_syst_correlation)
      # save the small bin-by-bin uncorrelated errors
      group_ch_smallerror = RecoverVar2Channels(i_group, AllNominalHist, hist_thisgroup_smallerror, arr_Nbins, list_index_CH, arr_syst_correlation)
      ArrAddUncorrError(AllUncorrErr, group_ch_smallerror)
      arr_group_ch_smallerror.append(group_ch_smallerror)
      #print("Print1", len(arr_group_ch_smallerror))
    dummy_nominal.SetName('dummy'+str(i_group))
'''
f_debug=ROOT.TFile("fdebug.root", "RECREATE")
for i_hist in arr_hist_debug:
  i_hist.Write()
f_debug.Close()
'''
#2. BKG part
if includeBKG:
  LabelVarCorr_BKG(AllNominalHist_BKG, AllSystHist_BKG, list_index_CH, arr_syst_correlation_BKG)

#3. MJ part
if includeMJ:
  LabelVarCorr_BKG(AllNominalHist_MJ, AllSystHist_MJ, list_index_CH, arr_syst_correlation_MJ) # reuse of the function

### data fluctuation ###
if len(sys.argv)>=2:
  doFluctuation=int(sys.argv[1])
list_BStoys=[] # list of toys -> histograms for each channel
if doFluctuation>0:
  NumBStoys=doFluctuation
  for i_toy in range(NumBStoys):
    thistoy_ch_AllDataHist=[]
    thistoy_ch_MCHist=[]
    # print("fluctuation!!! Seed = "+str(i_toy+1))
    # BS for data
    np.random.seed(i_toy+1)
    for i_ch in range(len(AllDataHist)):
      ch_AllDataHist=AllDataHist[i_ch].Clone("flag"+str(list_index_CH[i_ch])+"flag"+AllDataHist[i_ch].GetName()+"_toy"+str(i_toy))
      for i_bin in range(ch_AllDataHist.GetNbinsX()):
        if isPoissonScaling: # apply Poisson scaling to account for MC stat. and small systematics
          ###s_array=np.random.normal(ch_AllDataHist.GetBinContent(i_bin+1),ROOT.TMath.Sqrt(ch_AllDataHist.GetBinContent(i_bin+1) + AllUncorrErr[i_ch].GetBinError(i_bin+1)*AllUncorrErr[i_ch].GetBinError(i_bin+1)), 1)
	  ###  just for testing the data scaling ###
          #s_array=np.random.normal(ch_AllDataHist.GetBinContent(i_bin+1),ROOT.TMath.Sqrt(ch_AllDataHist.GetBinContent(i_bin+1)), 1)
          s_array=np.random.poisson(ch_AllDataHist.GetBinContent(i_bin+1), 1)
        else:
          #s_array=np.random.normal(ch_AllDataHist.GetBinContent(i_bin+1),ROOT.TMath.Sqrt(ch_AllDataHist.GetBinContent(i_bin+1)), 1)
          s_array=np.random.poisson(ch_AllDataHist.GetBinContent(i_bin+1), 1)
        ch_AllDataHist.SetBinContent(i_bin+1, s_array[0])
      thistoy_ch_AllDataHist.append(ch_AllDataHist) # append the histogram for a given channel to a toy
    
    # BS for MC
    if isPoissonScaling == False:
      np.random.seed(i_toy+1)
      for i_ch in range(len(AllDataHist)):
        ch_MCHist=AllNominalHist[i_ch][0].Clone("flag"+str(list_index_CH[i_ch])+"flag"+AllDataHist[i_ch].GetName()+"Asimov_toy"+str(i_toy))
        if includeBKG:
          ch_MCHist.Add(AllNominalHist_BKG[i_ch])
        if includeMJ:
          ch_MCHist.Add(AllNominalHist_MJ[i_ch])
        for i_bin in range(ch_AllDataHist.GetNbinsX()):
          s_arrayAsimov=np.random.normal(ch_MCHist.GetBinContent(i_bin+1), ch_MCHist.GetBinError(i_bin+1), 1)
          ch_MCHist.SetBinContent(i_bin+1, s_arrayAsimov[0])
        thistoy_ch_MCHist.append(ch_MCHist)
      list_BStoys.append(thistoy_ch_MCHist)
    list_BStoys.append(thistoy_ch_AllDataHist) # append to the list of toys

# split into individual channels
AllSystHist = RemoveEmptySystVars(list_index_CH, AllNominalHist, AllSystHist, cfg_SYST[pdf_index]['isHessian'])
list_channel_hist=[] # Signal part: a list sorted by channels. each element of channel contains three sub-lists: data, nominal+templates and syst vars
list_channel_hist_BKG=[] # BKG part: a list sorted by channels. each element of channel contains BKG & variations 
list_channel_hist_MJ=[] # signal part: a list sorted by channels. each element of channel contains MJ and variations
list_channel_hist=SortSignalByChannel(list_index_CH, AllNominalHist, AllDataHist, AllSystHist)

if includeBKG:
  list_channel_hist_BKG=SortBKGByChannel(list_index_CH, AllNominalHist_BKG, AllSystHist_BKG)

if includeMJ:
  list_channel_hist_MJ=SortBKGByChannel(list_index_CH, AllNominalHist_MJ, AllSystHist_MJ)

if isPoissonScaling: # apply Poisson scaling to account for MC stat. and small systematics
  ApplyPoissonScaling(list_index_CH, list_channel_hist, list_channel_hist_BKG, list_channel_hist_MJ, list_BStoys, AllUncorrErr)
elif doBBL: # add small systematics to statistical uncertainty of signal MC
  AddSyst2MCStat(list_index_CH, list_channel_hist, AllUncorrErr)

# create the root and xml files for Histfactory
#print(len(list_channel_hist[0][2]),len(list_channel_hist[1][2]))
#For the signal part, nominal is added to up/down systematics variations
obs_variable=cfg_CH["Observable"]["variable"]
if uTinclusive:
  obs_variable += "_uTinclusive"
  
SaveAsRoot(list_index_CH, list_channel_hist, list_channel_hist_BKG, list_channel_hist_MJ, list_BStoys, cfg_CH["Observable"]["Output"], '', obs_variable) # channel, histograms, path, label
SaveAsXML(list_index_CH, list_channel_hist, list_channel_hist_BKG, list_channel_hist_MJ, cfg_CH["Observable"]["Output"], '', cfg_CH["Observable"]["suffix_TemplateUp"], cfg_CH["Observable"]["suffix_TemplateDown"], cfg_CH["Luminosity"]["includeLumi"], cfg_CH["Luminosity"]["LumiErr_5TeV"], cfg_CH["Luminosity"]["LumiErr_13TeV"], doBBL, obs_variable) # channel, histograms, path, label, LumiUnc_5TeV, LumiUnc_13TeV

'''
# test the array of small errors
f_smallerror=ROOT.TFile.Open("test_smallerror.root","RECREATE")
for i_hist in AllUncorrErr:
  i_hist.Write()
for i_group in range(len(arr_group_ch_smallerror)):
  for i_ch in range(len(arr_group_ch_smallerror[i_group])):
    arr_group_ch_smallerror[i_group][i_ch].Write()
f_smallerror.Close()
'''

'''
# quick test
for i_ch in range(len(list_channel_hist)):
  f_debug=ROOT.TFile("fdebug"+str(i_ch+1)+".root", "RECREATE")
  for i_hist in range(len(list_channel_hist[i_ch][0])):
    list_channel_hist[i_ch][0][i_hist].Write(list_channel_hist[i_ch][0][i_hist].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
  list_channel_hist[i_ch][1].Write(list_channel_hist[i_ch][1].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
  for i_hist in range(len(list_channel_hist[i_ch][2])):
    list_channel_hist[i_ch][2][i_hist].Add(list_channel_hist[i_ch][0][0]) # add nominal to up & down variations
    list_channel_hist[i_ch][2][i_hist].Write(list_channel_hist[i_ch][2][i_hist].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
  f_debug.Close()
'''
