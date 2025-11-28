import yaml
from global_pythonlibs import *
from global_rootlibs import *

from os import listdir

# the correlation - label mapping
corr_label_map=[
# 1. correlated across all the 8 channels
[[1,2,3,4,5,6,7,8], "5n13_pm_emu"],
# 2. 5/13 TeV correlation
[[1,2,3,4], "5TeV_pm_emu"],
[[5,6,7,8], "13TeV_pm_emu"],
# 3. electron, 5/13 TeV correlation
[[1,2], "5TeV_pm_el"],
[[5,6], "13TeV_pm_el"],
# 4. muon, 5/13 TeV correlation
[[3,4], "5TeV_pm_muon"],
[[7,8], "13TeV_pm_muon"],
# 5. all the electron channels
[[1,2,5,6], "5n13_pm_el"],
# 6. all the muon channels
[[3,4,7,8], "5n13_pm_muon"],
# 7. 5/13 TeV plus/minus
[[1,3], "5TeV_minus"],
[[2,4], "5TeV_plus"],
[[5,7], "13TeV_minus"],
[[6,8], "13TeV_plus"],
# 8. uncorrelated
[[1],"ch1"],
[[2],"ch2"],
[[3],"ch3"],
[[4],"ch4"],
[[5],"ch5"],
[[6],"ch6"],
[[7],"ch7"],
[[8],"ch8"]
]

# syst name, NP features and channel correlation
def GetAllSystNames(cfg):
  arr_correlation=[]
  arr_NPtype=[]
  arr_syst_groups=[]
  for ikey in cfg:
    #print(ikey)
    arr_correlation.append(cfg[ikey]["array_correlation"])
    arr_NPtype.append(cfg[ikey]["NPtype"])
    arr_syst_groups.append(ikey)
  return arr_correlation, arr_NPtype, arr_syst_groups

# loop all the histograms in a rootfile
#1. signal part
def GetAllHistograms(fname, groups, tdir1, tdir2, uTinclusive):
  output_list=[] # a list of all the histograms in a channel
  f_input=ROOT.TFile.Open("file:" + fname,"READ")
  # element 0 should be a list of nominal & mass templates
  list_tdir1=[]
  f_input.cd(tdir1)
  histnames_list=ROOT.gDirectory.GetListOfKeys()
  
  f_input.cd()
  for i_hist in histnames_list:
    
    this_hist=f_input.Get(tdir1+"/"+i_hist.GetName())
    this_hist.SetDirectory(0)
    if re.search(r"_uT\d+_lEta\d+", this_hist.GetName()) and uTinclusive == False:
      #print(tdir1+"/"+i_hist.GetName())
      list_tdir1.append(this_hist)
    #if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and not re.search(r"_0", this_hist.GetName()) and uTinclusive:
    if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and uTinclusive:
      #print(tdir1+"/"+i_hist.GetName())
      list_tdir1.append(this_hist)
  output_list.append(list_tdir1)
  # element 1 should be the data
  #print("INSIDE THE FUNCTION 2")
  f_input.cd(tdir2)
  histnames_list=ROOT.gDirectory.GetListOfKeys()
  f_input.cd()
  for i_hist in histnames_list:
    
    this_hist=f_input.Get(tdir2+"/"+i_hist.GetName())
    this_hist.SetDirectory(0)
    if re.search(r"_uT\d+_lEta\d+", this_hist.GetName()) and uTinclusive == False:
      #print(tdir2+"/"+i_hist.GetName())
      output_list.append(this_hist)
    #if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and not re.search(r"_0", this_hist.GetName()) and uTinclusive:
    if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and uTinclusive:
      #print(tdir2+"/"+i_hist.GetName())
      output_list.append(this_hist)
  # element 2 is a list of systematic variations in groups
  #print("INSIDE THE FUNCTION 3")
  arr_groups_hist=[]
  for i_group in groups:
    arr_hist=[]
    f_input.cd(i_group)
    histnames_list=ROOT.gDirectory.GetListOfKeys()
    f_input.cd()
    for i_hist in histnames_list:
      this_hist=f_input.Get(i_group+"/"+i_hist.GetName())
      this_hist.SetDirectory(0)
      this_hist.SetName(i_hist.GetName())
      if re.search(r"_uT\d+_lEta\d+", this_hist.GetName()) and uTinclusive == False:
        #print(i_group+"/"+this_hist.GetName())
        arr_hist.append(this_hist)
      #if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and not re.search(r"_0", this_hist.GetName()) and uTinclusive:
      if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and uTinclusive:
        #print(i_group+"/"+this_hist.GetName())
        arr_hist.append(this_hist)
    arr_groups_hist.append(arr_hist)
  output_list.append(arr_groups_hist)
  return output_list

#2. BKG part
def GetAllHistograms_BKG(fname, groups, tdir1, uTinclusive):
  
  output_list=[] # a list of all the histograms in a channel
  f_input=ROOT.TFile.Open(fname,"READ")
  # element 0 should be the nominal BKG
  f_input.cd(tdir1)
  histnames_list=ROOT.gDirectory.GetListOfKeys()
  f_input.cd()
  for i_hist in histnames_list:
    this_hist=f_input.Get(tdir1+"/"+i_hist.GetName())
    this_hist.SetDirectory(0)
    for ibin in range(this_hist.GetNbinsX()):
      if np.isnan(this_hist.GetBinContent(ibin+1)):
        this_hist.SetBinContent(ibin+1, 0)
      if np.isnan(this_hist.GetBinError(ibin+1)):
        this_hist.SetBinError(ibin+1, 0)

    if re.search(r"_uT\d+_lEta\d+", this_hist.GetName()) and uTinclusive == False:
      output_list.append(this_hist)
    #if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and not re.search(r"_0", this_hist.GetName()) and uTinclusive:
    if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and uTinclusive:
      if output_list==[]:
        output_list.append(this_hist)
      if not this_hist.GetName() == output_list[-1].GetName():
        output_list.append(this_hist)

  # element 1 is a list of systematic variations in groups
  arr_groups_hist=[]
  for i_group in groups:
    arr_hist=[]
    f_input.cd(i_group)
    histnames_list=ROOT.gDirectory.GetListOfKeys()
    f_input.cd()
    for i_hist in histnames_list:
      this_hist=f_input.Get(i_group+"/"+i_hist.GetName())
      this_hist.SetDirectory(0)
      if re.search(r"_uT\d+_lEta\d+", this_hist.GetName()) and uTinclusive == False:
        arr_hist.append(this_hist)
      #if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and not re.search(r"_0", this_hist.GetName()) and uTinclusive:
      if re.search(r"_lEta\d+", this_hist.GetName()) and not re.search(r"_uT\d+", this_hist.GetName()) and uTinclusive:
        arr_hist.append(this_hist)
    arr_groups_hist.append(arr_hist)
  output_list.append(arr_groups_hist)
  return output_list

# get the number of bins
def GetNbinsPerChannel(arr_channels_data):
  arr_Nbins=[]
  arr_incremental=[] # incremental up edges
  total_Nbins=0
  for hist in arr_channels_data:
    this_Nbins=hist.GetNbinsX()
    arr_Nbins.append(this_Nbins)
    total_Nbins=total_Nbins+this_Nbins
    arr_incremental.append(total_Nbins)
  return total_Nbins, arr_Nbins, arr_incremental

# Add up quadratically the bin-by-bin uncorrelated errors other than data stat. Each element in the list is the nominal histogram of a channel. len(arr_UncorrErr)==len(arr_NewSources)
def ArrAddUncorrError(arr_UncorrErr, arr_NewSources):
  for i_hist in range(len(arr_UncorrErr)):
    for i_bin in range(1, arr_UncorrErr[i_hist].GetNbinsX()+1): # The bin content doesn't matter. Bin errors are added up in quadrature.
      error2=arr_UncorrErr[i_hist].GetBinError(i_bin)*arr_UncorrErr[i_hist].GetBinError(i_bin) + arr_NewSources[i_hist].GetBinError(i_bin)*arr_NewSources[i_hist].GetBinError(i_bin)
      arr_UncorrErr[i_hist].SetBinError(i_bin, ROOT.TMath.Sqrt(error2))

# concatenate data, nominal and mass templates
#1. for signal
def SimpleConcatenation(AllNominalHist, AllDataHist, arr_bin_edges):
  OneDataHist=ROOT.TH1D("hData", "", arr_bin_edges[len(arr_bin_edges)-1], 0, arr_bin_edges[len(arr_bin_edges)-1])
  arr_OneNominalHist=[]
  for i_hist in range(len(AllNominalHist[0])):
    this_NominalHist=ROOT.TH1D("hNominal", "", arr_bin_edges[len(arr_bin_edges)-1], 0, arr_bin_edges[len(arr_bin_edges)-1])
    temp_name=AllNominalHist[0][i_hist].GetName()
    AllNominalHist[0][i_hist].SetName(temp_name+'0')
    this_NominalHist.SetName(temp_name)
    arr_OneNominalHist.append(this_NominalHist)
  for i_ch in range(len(AllDataHist)):
    if i_ch==0:
      fill_offset=0
    else:
      fill_offset=arr_bin_edges[i_ch-1]
    for i_bin in range(1, AllDataHist[i_ch].GetNbinsX()+1):
      OneDataHist.SetBinContent(i_bin+fill_offset, AllDataHist[i_ch].GetBinContent(i_bin))
      OneDataHist.SetBinError(i_bin+fill_offset, AllDataHist[i_ch].GetBinError(i_bin))
      for i_var in range(len(arr_OneNominalHist)):
        arr_OneNominalHist[i_var].SetBinContent(i_bin+fill_offset, AllNominalHist[i_ch][i_var].GetBinContent(i_bin))
        arr_OneNominalHist[i_var].SetBinError(i_bin+fill_offset, AllNominalHist[i_ch][i_var].GetBinError(i_bin))
  return arr_OneNominalHist, OneDataHist

#2. for BKG
def SimpleConcatenation_BKG(AllNominalHist_BKG, arr_bin_edges):
  OneNominalHist_BKG=ROOT.TH1D("hNominalBKG", "", arr_bin_edges[len(arr_bin_edges)-1], 0, arr_bin_edges[len(arr_bin_edges)-1])
  temp_name=AllNominalHist_BKG[0].GetName()
  AllNominalHist_BKG[0].SetName(temp_name+'0')
  OneNominalHist_BKG.SetName(temp_name)
  for i_ch in range(len(AllNominalHist_BKG)):
    if i_ch==0:
      fill_offset=0
    else:
      fill_offset=arr_bin_edges[i_ch-1]
    for i_bin in range(1, AllNominalHist_BKG[i_ch].GetNbinsX()+1):
      OneNominalHist_BKG.SetBinContent(i_bin+fill_offset, AllNominalHist_BKG[i_ch].GetBinContent(i_bin))
      OneNominalHist_BKG.SetBinError(i_bin+fill_offset, AllNominalHist_BKG[i_ch].GetBinError(i_bin))
  return OneNominalHist_BKG

# link the channels for NP reduction, needs the knowledge of correlation
def BuildVarsForCovM_0(AllNominalHist, AllSystHist, arr_bin_edges):
  arr_vars_output=[]
  count_var=0
  for i_ch in range(len(AllSystHist)):
    for i_group in range(len(AllSystHist[i_ch])):
      for i_var in range(1,len(AllSystHist[i_ch][i_group]),2): # only pick the up variations
        count_var+=1
        temp_var=ROOT.TH1D("hvar"+str(count_var),"", arr_bin_edges[len(arr_bin_edges)-1], 0, arr_bin_edges[len(arr_bin_edges)-1])
        if i_ch==0:
          fill_offset=0
        else:
          fill_offset=arr_bin_edges[i_ch-1]
        for i_bin in range(1, len(AllNominalHist[i_ch][0])+1):
          temp_var.SetBinContent(i_bin+fill_offset, AllSystHist[i_ch][i_group][i_var].GetBinContent(i_bin)-AllNominalHist[i_ch][0].GetBinContent(i_bin))
        arr_vars_output.append(temp_var)
  return arr_vars_output

def GetCorrLabel(arr_corr_set):
  for i_map in corr_label_map:
    if arr_corr_set == i_map[0]:
      return i_map[1]
  return "PleaseCheck" # something is wrong

#1. for the signal
def LabelVarCorr(AllNominalHist, AllSystHist, arr_index_CH, arr_correlation):
  for i_ch in range(len(AllSystHist)):
    for i_group in range(len(AllSystHist[i_ch])):
      this_CorrLabel = GetCorrLabel(arr_correlation[i_group])
      for i_var in range(len(AllSystHist[i_ch][i_group])):
        AllSystHist[i_ch][i_group][i_var].SetName(this_CorrLabel+'_'+AllSystHist[i_ch][i_group][i_var].GetName())
        AllSystHist[i_ch][i_group][i_var].Add(AllNominalHist[i_ch][0], -1)

def LabelVarCorr_BKG(AllNominalHist_BKG, AllSystHist_BKG, arr_index_CH, arr_correlation_BKG):
  for i_ch in range(len(AllSystHist_BKG)):
    for i_group in range(len(AllSystHist_BKG[i_ch])):
      this_CorrLabel = GetCorrLabel(arr_correlation_BKG[i_group])
      for i_var in range(len(AllSystHist_BKG[i_ch][i_group])):
        AllSystHist_BKG[i_ch][i_group][i_var].SetName(this_CorrLabel+'_'+AllSystHist_BKG[i_ch][i_group][i_var].GetName())
        AllSystHist_BKG[i_ch][i_group][i_var].Add(AllNominalHist_BKG[i_ch], -1)

def BuildGroupVars(i_group, AllNominalHist, AllSystHist, arr_Nbins, arr_index_CH, arr_correlation):
  out_arr_vars=[] # linked (variation-nominal) in one syst group

  arr_ich_correlated=[] # the indices of channels in concern
  NumBins=0
  for i_ch in range(len(arr_index_CH)):
    if arr_index_CH[i_ch] in arr_correlation[i_group]:
      arr_ich_correlated.append(i_ch)
      NumBins+=arr_Nbins[i_ch]

  dummy_nominal=AllNominalHist[0][0].Clone()
  if len(arr_ich_correlated)!=0:
    dummy_nominal=ROOT.TH1D(AllNominalHist[0][0].GetName()+'dummy','',NumBins, 0, NumBins)
    for i_var in range(len(AllSystHist[arr_ich_correlated[0]][i_group])):
      temp_var=ROOT.TH1D(GetCorrLabel(arr_correlation[i_group])+'_'+AllSystHist[arr_ich_correlated[0]][i_group][i_var].GetName(),"",NumBins, 0, NumBins) # create the linked histogram
      temp_var.SetDirectory(0)
      bin_offset=0
      for i_ch in arr_ich_correlated:
        for i_bin in range(AllSystHist[i_ch][i_group][i_var].GetNbinsX()):
          temp_var.SetBinContent(i_bin+1+bin_offset, AllSystHist[i_ch][i_group][i_var].GetBinContent(i_bin+1)) # set the bin content
          temp_var.SetBinError(i_bin+1+bin_offset,0)
        bin_offset+=arr_Nbins[i_ch]
      out_arr_vars.append(temp_var)
  return dummy_nominal, out_arr_vars

# convert the variation of a systematic variation in a certain group to an array of channels
def RecoverVar2Channels(i_group, AllNominalHist, input_hist, arr_Nbins, arr_index_CH, arr_correlation):
  AllRecoveryHist = [] # A list: one histogram per channel
  for i_ch in range(len(AllNominalHist)):
    ch_histname=AllNominalHist[i_ch][0].GetName()+'_recovery_ch'+str(i_ch+1)+'_group'+str(i_group)
    ch_hist=AllNominalHist[i_ch][0].Clone(ch_histname)
    ch_hist.SetDirectory(0)
    ch_hist.Reset()
    AllRecoveryHist.append(ch_hist)
  
  # In case of empty input?
  i_bin=1
  if input_hist.GetNbinsX()<i_bin:
    return AllRecoveryHist
  
  # Start from the first bin of the input histogram
  for i_ch in range(len(arr_index_CH)):
    # Fill the output with the content & error of the input
    if arr_index_CH[i_ch] in arr_correlation[i_group]:
      for j_bin in range(1, AllRecoveryHist[i_ch].GetNbinsX()+1):
        AllRecoveryHist[i_ch].SetBinContent(j_bin, input_hist.GetBinContent(i_bin))
        AllRecoveryHist[i_ch].SetBinError(j_bin, input_hist.GetBinError(i_bin))
        i_bin=i_bin+1
    # For those channels not concerned by this systematics, 
    else:
      for j_bin in range(1, AllRecoveryHist[i_ch].GetNbinsX()+1):
        AllRecoveryHist[i_ch].SetBinContent(j_bin, 0)
        AllRecoveryHist[i_ch].SetBinError(j_bin, 0)
  return AllRecoveryHist

#2. for BKG ???
# maybe NP reduction is unnecessary for the BKG?

# build the covariance matrix with provided variations. For each source, choose one from up/down pair
def BuildCovM(arr_vars_input):
  Nbins=0
  if len(arr_vars_input):
    Nbins=arr_vars_input[0].GetNbinsX()
    print("histogram bins:", Nbins, "variations = ", len(arr_vars_input))
  else:
    print("Error: Empty list of variations for building covariance matrix!")
  CovM_out=ROOT.TMatrixDSym(Nbins)
  list_systname_out=[]
  # sum up the covariances of all systematic sources
  for k in range(0, len(arr_vars_input), 2):
    list_systname_out.append(arr_vars_input[k].GetName()) # save names of the variations
    # calculate the covariance matrix for each source
    CovM_k=ROOT.TMatrixDSym(Nbins)
    arr_rowi=[]
    for i in range(1, Nbins+1):
      ck_i=arr_vars_input[k].GetBinContent(i)
      for j in range(1, Nbins+1):
        ck_j=arr_vars_input[k].GetBinContent(j)
        arr_rowi.append(ck_i*ck_j)
    arr_rowi=np.array(arr_rowi)
    CovM_k.SetMatrixArray(arr_rowi,"")
    CovM_out+=CovM_k
  # Compute the error matrix
  SigmaM_out=ROOT.TMatrixD(int(len(arr_vars_input)/2), Nbins)
  arr_for_sigma=[]
  for i_NP in range(0, len(arr_vars_input), 2): # row
    for i_bin in range(1, Nbins+1): # column
      arr_for_sigma.append(arr_vars_input[i_NP].GetBinContent(i_bin))
  arr_for_sigma=np.array(arr_for_sigma)
  SigmaM_out.SetMatrixArray(arr_for_sigma, "")
  # quality check
  if CovM_out.IsSymmetric():
    return CovM_out, SigmaM_out, list_systname_out
  else:
    print('Warning: Covariance matrix is asymmetric!')
    return CovM_out, SigmaM_out, list_systname_out

# (1) build the diagonalized variations; (2) return the small eigenvalues
def BuildNewVars(CovM_in, SigmaM_in, list_systname_in, hist_nominal, label_NP, trunc_level, this_cme, str_process, observable, output_path):
  name_prefix=hist_nominal.GetName().replace("_nominaldummy","_") # the nominal histogram always comes with a "_nominal" appendix in its name
  name_prefix=name_prefix+label_NP
  arr_vars_output=[]
  NRows=CovM_in.GetNrows()
  NBins=hist_nominal.GetNbinsX()
  # decompose the symmetrical matrix according to its eigenvalues. TMatrixDSymEigen gives right eigenvectors
  M_eigen=ROOT.TMatrixDSymEigen(CovM_in)
  f_eigen=M_eigen.GetEigenValues()
  V_eigen=M_eigen.GetEigenVectors()
  #print(NRows, NBins)
  #f_eigen.Print()
  #V_eigen.Print()
  V_eigen.T() # do the transpose: since covariance matrix is symmetric, left eigenvectors is the transpose of right eigenvectors"
  M_diag=ROOT.TMatrixD(NRows,NRows)
  arr_diag=[]
  arr_neg_idiag=[]
  for idiag in range(0,NRows):
    for jdiag in range(0,NRows):
      if idiag == jdiag:
        arr_diag.append(ROOT.TMath.Sqrt(abs(f_eigen(idiag))))
        if f_eigen(idiag)<0:
          arr_neg_idiag.append(idiag)
      else:
        arr_diag.append(0)
  
  # warning message in case of negative eigenvalues
  if len(arr_neg_idiag)>0:
    print("Warning: Number of negative eigenvalues = "+str(len(arr_neg_idiag)))
    print(arr_neg_idiag)
  
  arr_diag=np.array(arr_diag)
  M_diag.SetMatrixArray(arr_diag,"")
  #M_diag.Print()
  # the matrix of new variations = sqrt(eigenvalues) * left eigenvectors
  M_gamma=ROOT.TMatrixD(M_diag,ROOT.TMatrixD.kMult,V_eigen)
 
  # prepare the coefficient matrix
  M_gamma_inv=ROOT.TMatrixD(M_diag,ROOT.TMatrixD.kMult,V_eigen)
  #SigmaM_in.Print()
  #M_gamma_inv.Print()
  M_gamma_inv.Invert()
  #M_gamma_inv.Print()
  SigmaM_in=ROOT.TMatrixD(SigmaM_in, ROOT.TMatrixD.kMult, M_gamma_inv) # the coefficient matrix. Number of rows = number of original NPs, number of columns = number of new NPs

  # reduce the number of NPs, but return the array of small errors
  ###if NPtruncation>0 and NPtruncation<NRows:
  ###  NRows=NPtruncation
  list_RevSumEigenValues=[]
  SumEigenValues=0
  NumNP_kept=NRows
  for idiag in range(0, NRows):
    SumEigenValues+=abs(f_eigen(idiag))
    this_RevSumEigenValues=0
    for jdiag in range(idiag, NRows):
      this_RevSumEigenValues+=abs(f_eigen(jdiag))
    list_RevSumEigenValues.append(this_RevSumEigenValues)

  # use 0.1 as the default truncation level
  if trunc_level<=0 or trunc_level>1:
    trunc_level=0.1
  for idiag in range(0, NRows):
    #print(idiag, list_RevSumEigenValues[idiag], SumEigenValues, list_RevSumEigenValues[idiag]/SumEigenValues)
    if SumEigenValues>0 and list_RevSumEigenValues[idiag]/SumEigenValues<trunc_level:
      NumNP_kept=idiag # truncate to this number
      break
  if NumNP_kept > NRows:
    NumNP_kept = NRows
  print("truncation level:", trunc_level, "Number of NPs:", NumNP_kept)
  # small eigenvalues
  hist_smallerror=hist_nominal.Clone(corr_label_map[0][1]+'_'+name_prefix+'_uncorr') # as long as the prefix contains the label of systematic type, corr. map doesn't matter
  hist_smallerror.Reset()
  for i_bin in range(0, NBins):
    temp_content=0
    for k_NP in range(NumNP_kept+1, NRows):
      temp_content+=M_gamma(k_NP, i_bin)*M_gamma(k_NP, i_bin)
    hist_smallerror.SetBinContent(i_bin+1, 0)
    hist_smallerror.SetBinError(i_bin+1, ROOT.TMath.Sqrt(temp_content))

  # translation: matrix -> up/down variations
  for k_NP in range(0,NumNP_kept):
    hist_newdown=hist_nominal.Clone(corr_label_map[0][1]+'_'+name_prefix+'_NP'+str(k_NP)+'_DOWN') # as long as the prefix contains the label of systematic type, corr. map doesn't matter
    hist_newup=hist_nominal.Clone(corr_label_map[0][1]+'_'+name_prefix+'_NP'+str(k_NP)+'_UP') # as long as the prefix contains the label of systematic type, corr. map doesn't matter
    hist_newdown.Reset()
    hist_newup.Reset()
    for i_bin in range(0,NBins):
      #content_down=hist_nominal.GetBinContent(i_bin+1)-M_gamma(k_NP,i_bin)
      #content_up=hist_nominal.GetBinContent(i_bin+1)+M_gamma(k_NP,i_bin)
      content_down=0-M_gamma(k_NP,i_bin)
      content_up=0+M_gamma(k_NP,i_bin)
      hist_newdown.SetBinContent(i_bin+1,content_down)
      hist_newup.SetBinContent(i_bin+1,content_up)
    arr_vars_output.append(hist_newdown)
    arr_vars_output.append(hist_newup)
  # save the matrices for the study of eigenvalues
  saveMatrices=TFile.Open(output_path + '/MatricesFile_'+label_NP+"_W"+str_process+str(this_cme)+"TeV"+f'_{observable}.root','RECREATE')
  CovM_in.Write("CovM")
  M_diag.Write("Diag")
  SigmaM_in.Write("Coef") # the output of coefficient matrix needs validation !!!
  M_gamma.Write("Gamma")
  vec_varnames = ROOT.std.vector("TString")(len(list_systname_in))
  for i_source in range(len(list_systname_in)):
    vec_varnames[i_source] = list_systname_in[i_source]
  saveMatrices.WriteObject(vec_varnames,"systnames")
  saveMatrices.Close()
  #saveVarName= open('SourceName_'+label_NP+'.txt', 'w')
  #for this_source in list_systname_in:
  #  saveVarName.write(this_source+'\n')
  #saveVarName.close()
  return arr_vars_output, hist_smallerror

# split the long variations into individual channels
def SplitGroupVars(i_group, AllSystHist, arr_hist_input, arr_Nbins, arr_index_CH, arr_correlation):
  bin_offset=0
  for i_ch in range(len(arr_index_CH)): # loop over the channels
    if arr_index_CH[i_ch] in arr_correlation[i_group]: # the channel is involved in a certain group of systematics
      arr_channel_vars=[]
      for i_var in range(len(arr_hist_input)):
        var_temp=ROOT.TH1D('flag'+str(arr_index_CH[i_ch])+'flag'+arr_hist_input[i_var].GetName(),'',arr_Nbins[i_ch],0,arr_Nbins[i_ch]) # temp variation for a given channel
        var_temp.SetDirectory(0)
	#print(arr_hist_input[i_var].GetNbinsX(), var_temp.GetNbinsX())
        for i_bin in range(var_temp.GetNbinsX()):
          var_temp.SetBinContent(i_bin+1, arr_hist_input[i_var].GetBinContent(bin_offset+1+i_bin))
          var_temp.SetBinError(i_bin+1, 0)
        arr_channel_vars.append(var_temp)
      bin_offset+=arr_Nbins[i_ch]
      # overwrite the variations per channel
      AllSystHist[i_ch][i_group]=arr_channel_vars

# Check if the histogram belongs to the relevant correlation set
def SearchCorrName(channel_index, histname_input):
  for i_map in corr_label_map:
    for i_ch in i_map[0]:
      if channel_index == i_ch and histname_input.startswith(i_map[1]):
        return True
  return False

# remove empty syst variations
def RemoveEmptySystVars(list_index_CH, AllNominalHist, AllSystHist, isHessian):
  new_AllSystHist = []
  
  for i_ch in range(len(list_index_CH)):
    new_CH = []
    
    for i_group in range(len(AllSystHist[i_ch])):
      new_CH_SystHist = []
      group_len = len(AllSystHist[i_ch][i_group])
      
      #print("before to start", len(AllSystHist[i_ch][i_group]), " : ", i_group, group_len)

      if len(AllSystHist[i_ch][i_group])!=0 and re.search(r"MUR\d+_MUF\d+", AllSystHist[i_ch][i_group][0].GetName()) and isHessian==False:
        group_len = int(group_len)#int(group_len/2)
        #print("     --->", AllSystHist[i_ch][i_group][0].GetName(), "chaning len", group_len)
      
      for i_var in range(0, group_len, 2):
        #if re.search(r"MUR\d+_MUF\d+", AllSystHist[i_ch][i_group][0].GetName()):
        #print("checking PDF :", AllSystHist[i_ch][i_group][i_var].GetName(), " : ",  AllSystHist[i_ch][i_group][i_var+1].GetName())
        GoodVar = False # a non-zero variation?
        for i_bin in range(AllSystHist[i_ch][i_group][i_var].GetNbinsX()):
          if ROOT.TMath.Abs(AllSystHist[i_ch][i_group][i_var].GetBinContent(i_bin+1))>1e-6 or ROOT.TMath.Abs(AllSystHist[i_ch][i_group][i_var+1].GetBinContent(i_bin+1))>1e-6:
            GoodVar = True
            break
        if GoodVar:
          #print("append :", AllSystHist[i_ch][i_group][i_var].GetName(), " : ",  AllSystHist[i_ch][i_group][i_var+1].GetName())
          new_CH_SystHist.append(AllSystHist[i_ch][i_group][i_var])
          new_CH_SystHist.append(AllSystHist[i_ch][i_group][i_var+1])
        #else:
        #print("Bad Var --->:", AllSystHist[i_ch][i_group][i_var].GetName(), " : ",  AllSystHist[i_ch][i_group][i_var+1].GetName())
        #for i_bin in range(AllSystHist[i_ch][i_group][i_var].GetNbinsX()):
        #  print('       ------>',i_bin, AllSystHist[i_ch][i_group][i_var].GetBinContent(i_bin+1))
      new_CH.append(new_CH_SystHist)
    new_AllSystHist.append(new_CH)
  return new_AllSystHist

# split the long histogram into separate channels
#1. Signal part
def SortSignalByChannel(list_index_CH, AllNominalHist, AllDataHist, AllSystHist):
  out_ch_sublist=[]
  for i_ch in range(len(list_index_CH)):
    # loop over channels
    this_sublist=[]
    sublist_syst=[]
    # nominal + mW templates
    for i_hist in range(len(AllNominalHist[i_ch])):
      AllNominalHist[i_ch][i_hist].SetName('flag'+str(list_index_CH[i_ch])+'flag'+AllNominalHist[i_ch][i_hist].GetName())
    this_sublist.append(AllNominalHist[i_ch])
    # data
    AllDataHist[i_ch].SetName('flag'+str(list_index_CH[i_ch])+'flag'+AllDataHist[i_ch].GetName())
    this_sublist.append(AllDataHist[i_ch])
    # systematic variations
    for i_group in range(len(AllSystHist[i_ch])):
      for i_var in range(len(AllSystHist[i_ch][i_group])):
        #if SearchCorrName(list_index_CH[i_ch], AllSystHist[i_ch][i_group].GetName()):
        if AllSystHist[i_ch][i_group][i_var].GetName().startswith('flag')==False:
          AllSystHist[i_ch][i_group][i_var].SetName('flag'+str(list_index_CH[i_ch])+'flag'+AllSystHist[i_ch][i_group][i_var].GetName())
      sublist_syst.extend(AllSystHist[i_ch][i_group])
    this_sublist.append(sublist_syst)
    
    # add one channel to the output
    out_ch_sublist.append(this_sublist)
  return out_ch_sublist

#2. BKG part, can be reused by MJ part as well
def SortBKGByChannel(list_index_CH, AllNominalHist_BKG, AllSystHist_BKG):
  out_ch_sublist=[]
  for i_ch in range(len(list_index_CH)):
    this_sublist=[]
    sublist_syst=[]
    AllNominalHist_BKG[i_ch].SetName('flag'+str(list_index_CH[i_ch])+'flag'+AllNominalHist_BKG[i_ch].GetName())
    this_sublist.append(AllNominalHist_BKG[i_ch])
    for i_group in range(len(AllSystHist_BKG[i_ch])):
      for i_var in range(len(AllSystHist_BKG[i_ch][i_group])):
        #if SearchCorrName(list_index_CH[i_ch], AllSystHist[i_ch][i_group].GetName()):
        if AllSystHist_BKG[i_ch][i_group][i_var].GetName().startswith('flag')==False:
          AllSystHist_BKG[i_ch][i_group][i_var].SetName('flag'+str(list_index_CH[i_ch])+'flag'+AllSystHist_BKG[i_ch][i_group][i_var].GetName())
      sublist_syst.extend(AllSystHist_BKG[i_ch][i_group])
    this_sublist.append(sublist_syst)
    out_ch_sublist.append(this_sublist)
  return out_ch_sublist

# Apply Poisson scaling to all the histograms
def ApplyPoissonScaling(list_index_CH, list_channel_hist, list_channel_hist_BKG, list_channel_hist_MJ, list_BStoys, list_channel_UncorrErr):
  print("Applying Poisson scaling to the HistFactory Input. Bin errors of all the histograms will be set to 0 to avoid confusion.")
  for i_ch in range(len(list_index_CH)): # loop over channels
    
    # derive the scaling for a given channel
    for i_bin in range(1, list_channel_UncorrErr[i_ch].GetNbinsX()+1):
      scale_bin=list_channel_hist[i_ch][1].GetBinContent(i_bin)/(list_channel_hist[i_ch][1].GetBinContent(i_bin)+list_channel_UncorrErr[i_ch].GetBinError(i_bin)*list_channel_UncorrErr[i_ch].GetBinError(i_bin))
      list_channel_UncorrErr[i_ch].SetBinContent(i_bin, scale_bin)
    
    # nominal + templates
    for i_hist in range(len(list_channel_hist[i_ch][0])):
      for i_bin in range(1, list_channel_hist[i_ch][0][i_hist].GetNbinsX()+1):
        list_channel_hist[i_ch][0][i_hist].SetBinContent(i_bin, list_channel_hist[i_ch][0][i_hist].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
        list_channel_hist[i_ch][0][i_hist].SetBinError(i_bin, 0)
    
    # data
    for i_bin in range(1, list_channel_hist[i_ch][1].GetNbinsX()+1):
      list_channel_hist[i_ch][1].SetBinContent(i_bin, list_channel_hist[i_ch][1].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
      list_channel_hist[i_ch][1].SetBinError(i_bin, 0)
    
    # BS toys of data
    for i_toy in range(len(list_BStoys)):
      #print("toy data scaling", i_ch, i_toy)
      for i_bin in range(1, list_BStoys[i_toy][i_ch].GetNbinsX()+1):
        list_BStoys[i_toy][i_ch].SetBinContent(i_bin, list_BStoys[i_toy][i_ch].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
        list_BStoys[i_toy][i_ch].SetBinError(i_bin, 0)
    
    # systematic variations of the signal part
    for i_hist in range(len(list_channel_hist[i_ch][2])):
      for i_bin in range(1, list_channel_hist[i_ch][2][i_hist].GetNbinsX()+1):
        list_channel_hist[i_ch][2][i_hist].SetBinContent(i_bin, list_channel_hist[i_ch][2][i_hist].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
        list_channel_hist[i_ch][2][i_hist].SetBinError(i_bin, 0)

    # nominal BKG
    if len(list_channel_hist_BKG):
      for i_bin in range(1, list_channel_hist_BKG[i_ch][0].GetNbinsX()+1):
        list_channel_hist_BKG[i_ch][0].SetBinContent(i_bin, list_channel_hist_BKG[i_ch][0].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
        list_channel_hist_BKG[i_ch][0].SetBinError(i_bin, 0)
      # BKG variations
      for i_hist in range(len(list_channel_hist_BKG[i_ch][1])):
        for i_bin in range(1, list_channel_hist_BKG[i_ch][1][i_hist].GetNbinsX()+1):
          list_channel_hist_BKG[i_ch][1][i_hist].SetBinContent(i_bin, list_channel_hist_BKG[i_ch][1][i_hist].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
          list_channel_hist_BKG[i_ch][1][i_hist].SetBinError(i_bin, 0)

    # MJ central value
    if len(list_channel_hist_MJ):
      for i_bin in range(1, list_channel_hist_MJ[i_ch][0].GetNbinsX()+1):
        list_channel_hist_MJ[i_ch][0].SetBinContent(i_bin, list_channel_hist_MJ[i_ch][0].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
        list_channel_hist_MJ[i_ch][0].SetBinError(i_bin, 0)
      # MJ variations
      for i_hist in range(len(list_channel_hist_MJ[i_ch][1])):
        for i_bin in range(1, list_channel_hist_MJ[i_ch][1][i_hist].GetNbinsX()+1):
          list_channel_hist_MJ[i_ch][1][i_hist].SetBinContent(i_bin, list_channel_hist_MJ[i_ch][1][i_hist].GetBinContent(i_bin)*list_channel_UncorrErr[i_ch].GetBinContent(i_bin))
          list_channel_hist_MJ[i_ch][1][i_hist].SetBinError(i_bin, 0)

# Modify signal MC statistical uncertainty to account for small systematics
def AddSyst2MCStat(list_index_CH, list_channel_hist, list_channel_UncorrErr):
  for i_ch in range(len(list_index_CH)): # loop over channels
    for i_bin in range(1, list_channel_hist[i_ch][0][0].GetNbinsX()+1):
      list_channel_hist[i_ch][0][0].SetBinError(i_bin, list_channel_UncorrErr[i_ch].GetBinError(i_bin))

# save all the histograms
def SaveAsRoot(list_index_CH, list_channel_hist, list_channel_hist_BKG, list_channel_hist_MJ, list_BStoys, path, label, observable):
  for i_ch in range(len(list_channel_hist)):
    save_path=path+"/save_CH"+str(list_index_CH[i_ch])+f"_{observable}.root"
    #if path!='':
    #  save_path="/sps/atlas/z/zwu/PL_temp/dirBS/toy"+path+"/save_CH"+str(list_index_CH[i_ch])+".root"
    f_save=ROOT.TFile(save_path, "RECREATE")
    # nominal + mW templates
    for i_hist in range(len(list_channel_hist[i_ch][0])):
      list_channel_hist[i_ch][0][i_hist].Write(list_channel_hist[i_ch][0][i_hist].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
    # Asimov data
    hist_Asimov=list_channel_hist[i_ch][0][0].Clone(list_channel_hist[i_ch][1].GetName()+"Asimov")
    if list_channel_hist_BKG:
      hist_Asimov.Add(list_channel_hist_BKG[i_ch][0])
    if list_channel_hist_MJ:
      hist_Asimov.Add(list_channel_hist_MJ[i_ch][0])
    hist_Asimov.Write(hist_Asimov.GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
    # data
    list_channel_hist[i_ch][1].Write(list_channel_hist[i_ch][1].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
    # BS toys of data
    for i_toy in range(len(list_BStoys)):
      list_BStoys[i_toy][i_ch].Write(list_BStoys[i_toy][i_ch].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
    # systematic variations
    for i_hist in range(len(list_channel_hist[i_ch][2])):
      #print('check Nbins: ', list_channel_hist[i_ch][2][i_hist].GetNbinsX(), list_channel_hist[i_ch][0][0].GetNbinsX(), list_channel_hist[i_ch][2][i_hist].GetBinLowEdge(5), list_channel_hist[i_ch][0][0].GetBinLowEdge(5))

      #list_channel_hist[i_ch][2][i_hist].Scale(10.) # enlarge the systematic deviations by 10 times
      #print("10X syst!!!")
      
      list_channel_hist[i_ch][2][i_hist].Add(list_channel_hist[i_ch][0][0]) # add nominal to up & down variations
      list_channel_hist[i_ch][2][i_hist].Write(list_channel_hist[i_ch][2][i_hist].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
      #print("SAVING final : ", list_channel_hist[i_ch][2][i_hist].GetName())
    # nominal BKG
    if len(list_channel_hist_BKG):
      list_channel_hist_BKG[i_ch][0].Write(list_channel_hist_BKG[i_ch][0].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
      # BKG variations
      for i_hist in range(len(list_channel_hist_BKG[i_ch][1])):
        list_channel_hist_BKG[i_ch][1][i_hist].Add(list_channel_hist_BKG[i_ch][0]) # add nominal to up & down variations
        list_channel_hist_BKG[i_ch][1][i_hist].Write(list_channel_hist_BKG[i_ch][1][i_hist].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
    
    # MJ central value
    if len(list_channel_hist_MJ):
      list_channel_hist_MJ[i_ch][0].Write(list_channel_hist_MJ[i_ch][0].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
      # MJ variations
      for i_hist in range(len(list_channel_hist_MJ[i_ch][1])):
        list_channel_hist_MJ[i_ch][1][i_hist].Add(list_channel_hist_MJ[i_ch][0]) # add central value to up & down variations
        list_channel_hist_MJ[i_ch][1][i_hist].Write(list_channel_hist_MJ[i_ch][1][i_hist].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",''))
    
    # save the root file for each channel
    f_save.Close()
    print ('Save ROOT file:  ', save_path)

# XML output
def SaveAsXML(list_index_CH, list_channel_hist, list_channel_hist_BKG, list_channel_hist_MJ, path, label, suffix_TemplateUp, suffix_TemplateDown, includeLumi, LumiUnc_5TeV, LumiUnc_13TeV, doBBL, observable):
  histname_core_part="SmT_cut7" # hard-coded!!!
  for i_ch in range(len(list_channel_hist)):
    fname_xml=path+"/config_CH"+str(list_index_CH[i_ch])+f"_{observable}.xml"
    #if path!='':
    #  fname_xml="/sps/atlas/z/zwu/PL_temp/dirBS/toy"+path+"/config_CH"+str(list_index_CH[i_ch])+".xml"
    f_xml=open(fname_xml, "w")
    #dtd
    doctype_dtd =  '<!DOCTYPE Channel  SYSTEM \'HistFactorySchema.dtd\'>' + '\n' +'\n'
    f_xml.write(doctype_dtd)

    #channel & root files
    channel_name = 'ATLAS_wmass_all_systematics_Channel'+str(list_index_CH[i_ch])+'_binned'
    rootfile_path_name = path+"/save_CH"+str(list_index_CH[i_ch])+f"_{observable}.root"
    #if path!='':
    #  rootfile_path_name = "/sps/atlas/z/zwu/PL_temp/dirBS/toy"+path+"/save_CH"+str(list_index_CH[i_ch])+".root"
    
    string_for_channel_rootfile = '<Channel Name=\"' + channel_name + '\" InputFile=\"' + rootfile_path_name + '\">' + '\n' + '\n'
    f_xml.write(string_for_channel_rootfile)

    #data
    nominal_hist_name = list_channel_hist[i_ch][0][0].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
    data_hist_name = list_channel_hist[i_ch][1].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
    
    #data_hist_name+="_toy1"
    #print("***** use toy1 *****")
    
    set_StatErrorConfig = '0.0'
    set_ConstraintType = 'Poisson'#Poisson
    string_for_data = '<Data HistoName=\"' + data_hist_name + '\"/>' + '\n' + '<StatErrorConfig RelErrorThreshold=\"' + set_StatErrorConfig + '\"   ConstraintType=\"' + set_ConstraintType + '\"/>' + '\n'
    f_xml.write(string_for_data)

    ####    Signal Part    ####
    # nominal
    #nominal_hist_name = hist_nominal.GetName()
    string_for_nominal_hist = '<Sample Name=\"Channel'+str(list_index_CH[i_ch])+'Signal\" HistoName=\"' + nominal_hist_name + '\" NormalizeByTheory=\"True\">' + '\n'
    f_xml.write(string_for_nominal_hist)

    #stat error
    set_StatError = 'False'
    if doBBL:
      set_StatError = 'True'
    string_for_StatError = '<StatError Activate=\"' + set_StatError + '\" />' + '\n' + '\n'
    f_xml.write(string_for_StatError)
    
    #lumi. uncertainty
    set_LumiFactor_name= 'Lumi' # default
    set_LumiFactor_Val='1' # default
    set_LumiFactor_Low='0.99' # default
    set_LumiFactor_High='1.01' # default
    if list_index_CH[i_ch]<5:
      set_LumiFactor_name= 'Lumi_5TeV'
      set_LumiFactor_Val='1'
      set_LumiFactor_Low=str(1.0-LumiUnc_5TeV)
      #set_LumiFactor_Low='0.984' # -0.016
      set_LumiFactor_High=str(1.0+LumiUnc_5TeV)
      #set_LumiFactor_High='1.016' # +0.016
    else:
      set_LumiFactor_name= 'Lumi_13TeV'
      set_LumiFactor_Val='1'
      set_LumiFactor_Low=str(1.0-LumiUnc_13TeV)
      #set_LumiFactor_Low='0.985' # -0.015
      set_LumiFactor_High=str(1.0+LumiUnc_13TeV)
      #set_LumiFactor_High='1.015' # +0.015
    
    #####set_LumiFactor_Const='False'#False
    #####string_for_LumiFactor= '<NormFactor Name=\"'+set_LumiFactor_name+'\" Val=\"'+set_LumiFactor_Val+'\"    Low=\"'+set_LumiFactor_Low+'\"  High=\"'+set_LumiFactor_High+'\"        Const=\"'+set_LumiFactor_Const+'\"/>'+'\n'
    #####string_for_LumiFactor= '<OverallSys Name=\"'+set_LumiFactor_name+'\"    Low=\"'+set_LumiFactor_Low+'\"  High=\"'+set_LumiFactor_High+'\"/>'+'\n'

    #norm factor
    set_NormFactor_name = 'SignalScale_13TeV'
    if list_index_CH[i_ch]<5:
      set_NormFactor_name = 'SignalScale_5TeV'
    set_NormFactor_Val = '1.'
    set_NormFactor_Low = '0.'
    set_NormFactor_High = '3.'
    set_NormFactor_Const = 'False'
    #string_for_NormFactor= '<NormFactor Name=\"'+set_NormFactor_name+'\" Val=\"'+set_NormFactor_Val+'\"    Low=\"'+set_NormFactor_Low+'\"  High=\"'+set_NormFactor_High+'\"        Const=\"'+set_NormFactor_Const+'\"/>'+'\n'
    string_for_NormFactor= '<NormFactor Name=\"'+set_NormFactor_name+'\" Val=\"'+set_NormFactor_Val+'\"    Low=\"'+set_NormFactor_Low+'\"  High=\"'+set_NormFactor_High+'\"/>'+'\n'
    f_xml.write(string_for_NormFactor)

    # mass variation
    name_up_mass_shift = suffix_TemplateUp # +100 MeV W mass template by default
    name_down_mass_shift= suffix_TemplateDown # -100 MeV W mass template by default
    hist_name_up_mass_shift   = ''
    hist_name_down_mass_shift = ''
    for i_hist in list_channel_hist[i_ch][0]:
      curr_histname = i_hist.GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
      if name_up_mass_shift in curr_histname:
        hist_name_up_mass_shift = curr_histname
      elif name_down_mass_shift in curr_histname:
        hist_name_down_mass_shift = curr_histname
    string_for_mass_shifts_hists = '<HistoSys Name=\"mW\"  HistoNameLow="' + hist_name_down_mass_shift + '\"  HistoNameHigh=\"' + hist_name_up_mass_shift + '\"/>' + '\n' +'\n'
    f_xml.write(string_for_mass_shifts_hists)

#list_channel_hist[i_ch][0][i_hist].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')

    # sys variations ???
    hist_name_up_sys_shift   = ''
    hist_name_down_sys_shift = ''
    histname_core_part_local = histname_core_part + '_'
    for i in range(len(list_channel_hist[i_ch][2])):
      curr_sys_hist_name = list_channel_hist[i_ch][2][i].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
      '''
      # down variations
      if 'DOWN' in curr_sys_hist_name: # work only for recoil
        hist_name_down_sys_shift = curr_sys_hist_name
        pure_var_name = curr_sys_hist_name.replace(histname_core_part_local,'')
        pure_var_name = pure_var_name.replace('_DOWN', '')
      # up variations
      elif 'UP' in curr_sys_hist_name: # work only for recoil
        hist_name_up_sys_shift = curr_sys_hist_name
      #for PDF
      '''
      if i%2==0:
        pure_var_name=curr_sys_hist_name.replace(histname_core_part_local,'')
        pure_var_name=pure_var_name.replace(f"_{observable}_",'_') #to remove the observable in the systematics and propagate correlations in joint fit
        hist_name_down_sys_shift=curr_sys_hist_name
      elif i%2==1:
        hist_name_up_sys_shift=curr_sys_hist_name
      #end: for PDF
      if i%2 == 1:
        string_for_sys_shifts_hists = '<HistoSys Name=\"' + pure_var_name + '\"  HistoNameLow=\"' + hist_name_down_sys_shift + '\"  HistoNameHigh=\"' + hist_name_up_sys_shift + '\"/>' + '\n'
        f_xml.write(string_for_sys_shifts_hists)#comment this line to study the statistical error only
        #print("no syst")
    string_xml_seg='\n'+'</Sample>'+'\n\n'
    f_xml.write(string_xml_seg)
    
    ####    BKG Part    ####
    if len(list_channel_hist_BKG):
      nominal_BKG_name = list_channel_hist_BKG[i_ch][0].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
      string_for_nominal_BKG = '<Sample Name=\"Channel'+str(list_index_CH[i_ch])+'BKG\" HistoName=\"' + nominal_BKG_name + '\" NormalizeByTheory=\"True\">' + '\n'
      string_for_LumiFactor= '<OverallSys Name=\"'+set_LumiFactor_name+'\"  Low=\"'+set_LumiFactor_Low+'\"  High=\"'+set_LumiFactor_High+'\"  />\n'
      f_xml.write(string_for_nominal_BKG)
      f_xml.write(string_for_StatError) # stat
      if includeLumi:
        f_xml.write(string_for_LumiFactor) # comment this line to exclude luminosity from the modelling
      #print("No Lumi!!!")

      # sys variations ???
      hist_name_up_sys_shift   = ''
      hist_name_down_sys_shift = ''
      histname_core_part_local = histname_core_part + '_'
      for i in range(len(list_channel_hist_BKG[i_ch][1])):
        curr_sys_hist_name = list_channel_hist_BKG[i_ch][1][i].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
        '''
	# down variations
        if 'DOWN' in curr_sys_hist_name: # work only for recoil
          hist_name_down_sys_shift = curr_sys_hist_name
          pure_var_name = curr_sys_hist_name.replace(histname_core_part_local,'')
          pure_var_name = pure_var_name.replace('_DOWN', '')
        # up variations
        elif 'UP' in curr_sys_hist_name: # work only for recoil
          hist_name_up_sys_shift = curr_sys_hist_name
	'''
        #for PDF
        if i%2==0:
          pure_var_name=curr_sys_hist_name.replace(histname_core_part_local,'')
          pure_var_name=pure_var_name.replace(f"_{observable}_",'_') #to remove the observable in the systematics and propagate correlations in joint fit
          hist_name_down_sys_shift=curr_sys_hist_name
        elif i%2==1:
          hist_name_up_sys_shift=curr_sys_hist_name
        #end: for PDF
        if i%2 == 1:
          string_for_sys_shifts_hists = '<HistoSys Name=\"' + pure_var_name + '\"  HistoNameLow=\"' + hist_name_down_sys_shift + '\"  HistoNameHigh=\"' + hist_name_up_sys_shift + '\"/>' + '\n'
          f_xml.write(string_for_sys_shifts_hists) # comment this line to ignore the BKG uncertainties
        #print("no BKG syst")
      f_xml.write('\n'+'\n'+'</Sample>'+'\n'+'\n')
    
    ####    MJ Part    ####
    if len(list_channel_hist_MJ):
      nominal_MJ_name = list_channel_hist_MJ[i_ch][0].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
      string_for_nominal_MJ = '<Sample Name=\"Channel'+str(list_index_CH[i_ch])+'MJ\" HistoName=\"' + nominal_MJ_name + '\" NormalizeByTheory=\"True\">' + '\n'
      f_xml.write(string_for_nominal_MJ)
      f_xml.write(string_for_StatError) # stat

      # sys variations ???
      hist_name_up_sys_shift   = ''
      hist_name_down_sys_shift = ''
      histname_core_part_local = histname_core_part + '_'
      for i in range(len(list_channel_hist_MJ[i_ch][1])):
        curr_sys_hist_name = list_channel_hist_MJ[i_ch][1][i].GetName().replace("flag"+str(list_index_CH[i_ch])+"flag",'')
        '''
	# down variations
        if 'down' in curr_sys_hist_name: # work only for recoil
          hist_name_down_sys_shift = curr_sys_hist_name
          pure_var_name = curr_sys_hist_name.replace(histname_core_part_local,'')
          pure_var_name = pure_var_name.replace('down', '')
        # up variations
        elif 'up' in curr_sys_hist_name: # work only for recoil
          hist_name_up_sys_shift = curr_sys_hist_name
	'''
        #for PDF
        if i%2==0:
          pure_var_name=curr_sys_hist_name.replace(histname_core_part_local,'')
          pure_var_name=pure_var_name.replace(f"_{observable}_",'_') #to remove the observable in the systematics and propagate correlations in joint fit
          hist_name_down_sys_shift=curr_sys_hist_name
        elif i%2==1:
          hist_name_up_sys_shift=curr_sys_hist_name
        #end: for PDF
        if i%2 == 1:
          string_for_sys_shifts_hists = '<HistoSys Name=\"' + pure_var_name + '\"  HistoNameLow=\"' + hist_name_down_sys_shift + '\"  HistoNameHigh=\"' + hist_name_up_sys_shift + '\"/>' + '\n'
          f_xml.write(string_for_sys_shifts_hists) # comment this line to hide the MJ uncertainties
      f_xml.write('\n'+'\n'+'</Sample>'+'\n'+'\n')
    
    #end xml writing
    string_xml_end='</Channel>'
    f_xml.write(string_xml_end)
    f_xml.close()
    print ('Save XML file:  ', fname_xml)

########### plotting ###########
def SavePlot(hist_central, c_name, list_varname,  list_hist_var):
  c_save=ROOT.TCanvas("c_"+c_name, "", 1920, 1080)
  hist_central.SetStats(0)
  hist_central.SetTitle(c_name)
  pad1=ROOT.TPad ("pad1"+c_name, "", 0, 0.5, 1, 1)
  pad1.SetBottomMargin(0)
  pad1.Draw()
  pad1.cd()
  leg=ROOT.TLegend(0.5, 0.5, 0.88, 0.88)
  leg.SetBorderSize(0)
  if len(list_varname)==1: # data/MC
    hist_central.SetLineColor(2)
    list_hist_var[0].SetLineColor(1)
    leg.AddEntry(hist_central, "Data", "pl")
    leg.AddEntry(list_hist_var[0], "Pred.", "l")
    hist_central.GetYaxis().SetLabelSize(0.05)
    hist_central.Draw("pe")
    list_hist_var[0].Draw("hist,same")
  elif len(list_varname)==2: # +/- variations
    hist_central.SetLineColor(1)
    list_hist_var[0].SetLineColor(2)
    list_hist_var[1].SetLineColor(4)
    leg.AddEntry(hist_central, "Nominal", "l")
    leg.AddEntry(list_hist_var[0], list_varname[0], "l")
    leg.AddEntry(list_hist_var[1], list_varname[1], "l")
    hist_central.GetYaxis().SetLabelSize(0.05)
    hist_central.Draw("hist")
    list_hist_var[0].Draw("hist,same")
    list_hist_var[1].Draw("hist,same")
  leg.Draw()
  c_save.cd()
  pad2=ROOT.TPad ("pad2"+c_name, "", 0, 0.05, 1, 0.5)
  pad2.SetTopMargin(0)
  pad2.SetBottomMargin(0.15)
  pad2.Draw()
  pad2.cd()
  if len(list_varname)==1: # data/MC
    hist_central_copy=hist_central.Clone(hist_central.GetName()+"_ratio")
    hist_pred_copy=list_hist_var[0].Clone(list_hist_var[0].GetName()+"_ratio")
    for ibin in range(hist_pred_copy.GetNbinsX()):
      hist_pred_copy.SetBinError(ibin+1, 0)
    hist_central_copy.Divide(hist_pred_copy)
    hist_central_copy.SetStats(0)
    hist_central_copy.SetTitle("")
    hist_central_copy.GetXaxis().SetLabelSize(0.08)
    hist_central_copy.GetYaxis().SetLabelSize(0.08)
    hist_central_copy.Draw("pe")
  elif len(list_varname)==2: # +/- variations
    hist_central_copy=hist_central.Clone(hist_central.GetName()+"_ratio")
    var0_copy=list_hist_var[0].Clone(list_hist_var[0].GetName()+"_ratio")
    var1_copy=list_hist_var[1].Clone(list_hist_var[1].GetName()+"_ratio")
    hist_central_copy.SetStats(0)
    hist_central_copy.SetTitle("")
    hist_central_copy.GetXaxis().SetLabelSize(0.08)
    hist_central_copy.GetYaxis().SetLabelSize(0.08)
    hist_central_copy.Divide(hist_central)
    var0_copy.Divide(hist_central)
    var1_copy.Divide(hist_central)
    # adjust the Y-range
    Max0=var0_copy.GetBinContent(var0_copy.GetMaximumBin())
    Min0=var0_copy.GetBinContent(var0_copy.GetMinimumBin())
    Max1=var1_copy.GetBinContent(var1_copy.GetMaximumBin())
    Min1=var1_copy.GetBinContent(var1_copy.GetMinimumBin())
    if Max0 < Max1:
      Max0=Max1
    if Min0 > Min1:
      Min0=Min1
    if ROOT.TMath.Abs(Max0-1) > ROOT.TMath.Abs(1-Min0):
      RatioRange = 1.1 * ROOT.TMath.Abs(Max0-1)
    else:
      RatioRange = 1.1 * ROOT.TMath.Abs(1-Min0)
    hist_central_copy.GetYaxis().SetRangeUser(1-RatioRange, 1+RatioRange)
    hist_central_copy.Draw("hist")
    var0_copy.Draw("hist,same")
    var1_copy.Draw("hist,same")
  pad2.SetGridy()
  c_save.cd()
  c_save.Write()
  return c_save
