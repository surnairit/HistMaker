from global_pythonlibs import *
from global_rootlibs import *

from os import listdir

templates_mass_shifts = [
    			'dM-25_dG000',
			'dM025_dG000',
			'dM-50_dG000',
			'dM050_dG000',
			'dM-100_dG000',
			'dM100_dG000',
			'dM-150_dG000',
			'dM150_dG000',
			'dM-200_dG000',
			'dM200_dG000',
    			]

# get the nominal histogram without pre-processing
def GetNominalHist(input_file_nominal, tdir_central, histname_core_part):
  str_hist_nominal_name = tdir_central + '/' + histname_core_part # nominal hist name
  hist_nominal = input_file_nominal.Get( str_hist_nominal_name )
  hist_nominal.SetDirectory(0)
  hist_nominal.SetName(histname_core_part + '_nominal')
  return hist_nominal

# get the data histogram without pre-processing
def GetDataHist(input_file_data, tdir_central, histname_core_part, cme, process):
  str_hist_data_name = tdir_central + '/' + histname_core_part
  hist_data = input_file_data.Get( str_hist_data_name )
  hist_data.SetDirectory(0)
  hist_data.SetName(histname_core_part+'_'+str(cme)+'TeV_W'+process + '_data')
  return hist_data

# get W mass templates
def Arr_GetMassTemplates(input_file_nominal, input_hist_nominal, tdir_vars, input_mass_shifts, histname_core_part):
  out_arr_hist_MassTemplates = []
  for i_template in input_mass_shifts:
    this_histname_template = tdir_vars + '/' + histname_core_part + '_' + i_template
    this_hist_template = input_file_nominal.Get( this_histname_template )
    this_hist_template.SetDirectory(0)
    this_hist_template.SetName(histname_core_part + '_' + i_template)
    this_hist_template.Add(input_hist_nominal) # add a nominal to recover the absolute variation
    out_arr_hist_MassTemplates.append(this_hist_template)
  return out_arr_hist_MassTemplates

# Get X-axis bins as an array
def get_arr_bin_edges(input_hist):
  NBinsX = input_hist.GetNbinsX()
  arr_binedges = [] 
  for ibin in range(NBinsX):
    if ibin == 0:
      arr_binedges.append(input_hist.GetXaxis().GetBinLowEdge(ibin+1))
    arr_binedges.append(input_hist.GetXaxis().GetBinUpEdge(ibin+1))
  
  return arr_binedges

# Get array of bin contents of TH1 histogram
def get_arr_bin_contents(input_hist):
  NBinsX = input_hist.GetNbinsX()
  arr_bincontents = [] 
  for ibin in range(NBinsX):
    arr_bincontents.append(input_hist.GetBinContent(ibin+1))

  return arr_bincontents

# Get array of bin errors of TH1 histogram
def get_arr_bin_errors(input_hist):
  NBinsX = input_hist.GetNbinsX()
  arr_binerrors = []
  for ibin in range(NBinsX):
    arr_binerrors.append(input_hist.GetBinError(ibin+1))
  
  return arr_binerrors

#set the fit range
def ResetHistRangeX(input_hist, min_xRange, max_xRange, N_rebin, isData):
  arr_binedges = get_arr_bin_edges(input_hist)
  arr_binedges_new = []
  arr_bin_contents=get_arr_bin_contents(input_hist)
  arr_bin_contents_new=[]
  arr_bin_errors=get_arr_bin_errors(input_hist)
  arr_bin_errors_new=[]
  for i in range(len(arr_bin_contents)):
    if arr_binedges[i] >= min_xRange and arr_binedges[i+1] <= max_xRange:
      if not arr_binedges_new:
            arr_binedges_new.append(arr_binedges[i])
      arr_binedges_new.append( arr_binedges[i+1] )
      arr_bin_contents_new.append( arr_bin_contents[i] )
      arr_bin_errors_new.append( arr_bin_errors[i] )
  arr_binedges_new = np.array(arr_binedges_new)
  nbins_new = arr_binedges_new.size - 1
  hist_new = ROOT.TH1D(input_hist.GetName(), '', nbins_new, arr_binedges_new)
  hist_new.GetXaxis().SetName( input_hist.GetXaxis().GetName() )
  hist_new.GetYaxis().SetName( input_hist.GetYaxis().GetName() )
  for i in range(nbins_new):
    hist_new.SetBinContent(i+1, arr_bin_contents_new[i])
    if isData==0: # recover the MC weight
      hist_new.SetBinError(i+1, arr_bin_errors_new[i])
  if N_rebin:
    hist_new.Rebin(N_rebin)#rebin histogram
  return hist_new

def arrResetHistRangeX(arr_input_hist, min_xRange, max_xRange, N_rebin):
  arr_out=[]
  for i in range(len(arr_input_hist)):
    hist_out=ResetHistRangeX(arr_input_hist[i], min_xRange, max_xRange, N_rebin, 0) # isData==0:  definitely not data
    arr_out.append(hist_out)
  return arr_out

#concatenation of categories
def LinkCats(cats_input_hist, linkcode, uTinclusive = False):
  #print("LinkCats function...")
  if linkcode==0: # joint fit
    #==========================================================================================
    count_uT_lEta = 0
    count_lEta_only = 0
    #print("uT inclusive?", uTinclusive)
    for h in cats_input_hist:
        name = h.GetName()
        if re.search(r"_uT\d+_lEta\d+", name):
            count_uT_lEta += 1
        elif re.search(r"_lEta\d+", name) and not re.search(r"_uT\d+", name):
            count_lEta_only += 1
    #print("2D categories (eta, uT) histograms: ", count_uT_lEta)
    #print("1D categories (eta) histograms uT inclusive: ", count_lEta_only)
    #==========================================================================================
    Nbins1Cat=cats_input_hist[0].GetNbinsX()
    #NbinsAllCats=len(cats_input_hist)*Nbins1Cat
    if uTinclusive == False:
      NbinsAllCats = count_uT_lEta * Nbins1Cat
    else:
      NbinsAllCats = count_lEta_only * Nbins1Cat

    hist_out=ROOT.TH1D("hout","",NbinsAllCats,0,NbinsAllCats)
    
    if uTinclusive == False:
      histname=cats_input_hist[0].GetName()
      for i_cat in range(count_uT_lEta):
        name = cats_input_hist[i_cat].GetName()
        # Check if the name contains uT<number>_lEta<number>
        if re.search(r"_uT\d+_lEta\d+", name):

          for i_bin in range(Nbins1Cat):
            hist_out.SetBinContent(i_cat*Nbins1Cat+i_bin+1, cats_input_hist[i_cat].GetBinContent(i_bin+1))
            hist_out.SetBinError(i_cat*Nbins1Cat+i_bin+1, cats_input_hist[i_cat].GetBinError(i_bin+1))

    if uTinclusive == True:
      histname=cats_input_hist[count_uT_lEta].GetName() #inclusive name

      for i_cat in range(count_lEta_only):
        name = cats_input_hist[i_cat + count_uT_lEta].GetName()
        if re.search(r"_lEta\d+", name) and not re.search(r"_uT\d+", name):
          
          for i_bin in range(Nbins1Cat):
            hist_out.SetBinContent(i_cat*Nbins1Cat+i_bin+1, cats_input_hist[i_cat + count_uT_lEta].GetBinContent(i_bin+1))
            hist_out.SetBinError(i_cat*Nbins1Cat+i_bin+1, cats_input_hist[i_cat + count_uT_lEta].GetBinError(i_bin+1))
        
    cats_input_hist[0].SetName(histname+'_0')
    histname=re.sub(r'\SmT.*cut7', r'SmT_cut7', histname) # the name is still hard-coded (It seems that nothing is affected by this hard-coding?)
    hist_out.SetName(histname)
  
  elif linkcode==-1: # inclusive fit
    histname=cats_input_hist[0].GetName()
    hist_out=ROOT.TH1D("hout","",cats_input_hist[0].GetNbinsX(),0,cats_input_hist[0].GetNbinsX())
    #hist_out=cats_input_hist[0].Clone()
    #cats_input_hist[0].SetName(histname+'_0')
    for i_cat in range(len(cats_input_hist)):
      for i_bin in range(hist_out.GetNbinsX()):
        hist_out.SetBinContent(i_bin+1, hist_out.GetBinContent(i_bin+1)+cats_input_hist[i_cat].GetBinContent(i_bin+1))
        hist_out.SetBinError(i_bin+1, ROOT.TMath.Sqrt(hist_out.GetBinError(i_bin+1)*hist_out.GetBinError(i_bin+1)+cats_input_hist[i_cat].GetBinError(i_bin+1)*cats_input_hist[i_cat].GetBinError(i_bin+1)))
        #hist_out.Add(cats_input_hist[i_cat])
    histname=re.sub(r'\SmT.*cut7', r'SmT_cut7', histname) # the name is still hard-coded
    hist_out.SetName(histname)
  
  return hist_out

def ArrLinkCats(cats_arr_input_hist, linkcode, uTinclusive = False):
  #print("ArrLinkCats function...")
  #cats_arr_input_hist is an array of number of templates variations x histograms up/down, i.e. 4 variations = 8 histograms 
  arr_hist_out=[]
  
  if linkcode==0: # joint fit
    Nbins1Cat=cats_arr_input_hist[0][0].GetNbinsX() #number of bins of the histograms

    ####len of cats_arr_input_hist is the number of categories
    #print("cats_arr_input_hist len ", len(cats_arr_input_hist))
    #================================================================================================
    count_uT_lEta = 0
    count_lEta_only = 0
    #print("uT inclusive?", uTinclusive)
    cats_input_hist = [row[0] for row in cats_arr_input_hist]
    for h in cats_input_hist:
        name = h.GetName()
        if re.search(r"_uT\d+_lEta\d+", name):
            count_uT_lEta += 1
        elif re.search(r"_lEta\d+", name) and not re.search(r"_uT\d+", name):
            count_lEta_only += 1
    #print("2D categories (eta, uT) histograms: ", count_uT_lEta)
    #print("1D categories (eta) histograms uT inclusive: ", count_lEta_only)
    #================================================================================================

    #NbinsAllCats=len(cats_arr_input_hist)*Nbins1Cat
    if uTinclusive == False:
      NbinsAllCats = count_uT_lEta * Nbins1Cat
    else:
      NbinsAllCats = count_lEta_only * Nbins1Cat

    #print("TOTAL NUMBER OF BINS (JOINT HISTOGRAM) = ", NbinsAllCats, " : NUMBER OF INPUT HISTOS", len(cats_arr_input_hist[0]))

    if uTinclusive == False:
      for i_var in range(len(cats_arr_input_hist[0])): #loop over the variations +-25, +-50, +-100, +-150, +-200
        hist_out=ROOT.TH1D("hout","",NbinsAllCats,0,NbinsAllCats)

        histname=cats_arr_input_hist[0][i_var].GetName()
        
        #for i_cat in range(len(cats_arr_input_hist)):
        for i_cat in range(count_uT_lEta):
          for i_bin in range(Nbins1Cat):
            hist_out.SetBinContent(i_cat*Nbins1Cat+i_bin+1, cats_arr_input_hist[i_cat][i_var].GetBinContent(i_bin+1))
            hist_out.SetBinError(i_cat*Nbins1Cat+i_bin+1, cats_arr_input_hist[i_cat][i_var].GetBinError(i_bin+1))

        cats_arr_input_hist[0][i_var].SetName(histname+'_0')
        histname=re.sub(r'SmT.*cut7', r'SmT_cut7', histname) # the name is still hard-coded
        hist_out.SetName(histname)
        arr_hist_out.append(hist_out)
        
    elif uTinclusive == True:
      for i_var in range(len(cats_arr_input_hist[0])): #loop over the variations +-25, +-50, +-75, +-100, +-200
        hist_out=ROOT.TH1D("hout","",NbinsAllCats,0,NbinsAllCats)
        
        histname=cats_arr_input_hist[count_uT_lEta][i_var].GetName()
        
        #for i_cat in range(len(cats_arr_input_hist)):
        for i_cat in range(count_lEta_only):
          for i_bin in range(Nbins1Cat):
            hist_out.SetBinContent(i_cat*Nbins1Cat+i_bin+1, cats_arr_input_hist[i_cat + count_uT_lEta][i_var].GetBinContent(i_bin+1))
            hist_out.SetBinError(i_cat*Nbins1Cat+i_bin+1, cats_arr_input_hist[i_cat + count_uT_lEta][i_var].GetBinError(i_bin+1))

        cats_arr_input_hist[0][i_var].SetName(histname+'_0')
        histname=re.sub(r'SmT.*cut7', r'SmT_cut7', histname) # the name is still hard-coded
        hist_out.SetName(histname)
        arr_hist_out.append(hist_out)

  elif linkcode==-1: # inclusive fit
    for i_var in range(len(cats_arr_input_hist[0])):
      histname=cats_arr_input_hist[0][i_var].GetName()
      cats_arr_input_hist[0][i_var].SetName(histname+'_0')
      hist_out=ROOT.TH1D("hout","",cats_arr_input_hist[0][i_var].GetNbinsX(),0,cats_arr_input_hist[0][i_var].GetNbinsX())
      for i_cat in range(len(cats_arr_input_hist)):
        for i_bin in range(hist_out.GetNbinsX()):
          hist_out.SetBinContent(i_bin+1, hist_out.GetBinContent(i_bin+1)+cats_arr_input_hist[i_cat][i_var].GetBinContent(i_bin+1))
          hist_out.SetBinError(i_bin+1, ROOT.TMath.Sqrt(hist_out.GetBinError(i_bin+1)*hist_out.GetBinError(i_bin+1)+cats_arr_input_hist[i_cat][i_var].GetBinError(i_bin+1)*cats_arr_input_hist[i_cat][i_var].GetBinError(i_bin+1)))
      histname=re.sub(r'SmT.*cut7', r'SmT_cut7', histname) # the name is still hard-coded
      hist_out.SetName(histname)
      arr_hist_out.append(hist_out)
  
  return arr_hist_out

# systematics and correlations
def ReadSources( index_CH, array_correlation, array_sources):
  for i_ch in range(len(array_correlation)):
    if index_CH == array_correlation[i_ch]:
      return array_correlation, array_sources
  print("Incorrect correlation of systematics!")
  return [],[]

# get the information of simulated background
def ReadSourcesBKG( index_CH, array_correlation, array_filenames, array_sources, array_uncertainties):
  for i_ch in range(len(array_correlation)):
    if index_CH == array_correlation[i_ch]:
      return array_correlation, array_filenames, array_sources, array_uncertainties
  print("Incorrect correlation of systematics!")
  return [],[],[],[]

def GetArrFilesSystVars(vars_sources, dir_syst, fname_nominal):
  arr_files_vars = []
  for i_varname in vars_sources: # loop over variations
    this_input_file = TFile.Open(dir_syst + fname_nominal + '_' + i_varname + '.root')
    arr_files_vars.append( this_input_file )
  return arr_files_vars

def GetArrHistSystVars(arr_files_vars, vars_sources, tdir_central, histname_core_part):
  arr_hist_syst_vars = []
  for i in range(len(vars_sources)): # loop over syst variations
    this_histname_var = tdir_central + '/' + histname_core_part
    this_hist_var = arr_files_vars[i].Get( this_histname_var )
    this_hist_var.SetDirectory(0)
    this_hist_var.SetName(histname_core_part + '_' + vars_sources[i])
    #check the validity of bin content
    for ibin in range(this_hist_var.GetNbinsX()):
      temp_content=this_hist_var.GetBinContent(ibin+1)
      if np.isnan(temp_content):
        print(i, vars_sources[i], ibin+1)
        this_hist_var.SetBinContent(ibin+1, 0)
    arr_hist_syst_vars.append(this_hist_var)

  return arr_hist_syst_vars

def DoNormalization(DataIntegral, hist_input):
  hist_input.Scale(DataIntegral/hist_input.Integral())

def arrDoNormalization(DataIntegral, arr_hist_input):
  for hist in arr_hist_input:
    DoNormalization(DataIntegral, hist)

def arrSymmetrization(hist_nominal, arr_hist_syst_vars, isHessian=True):
  Nvariations=len(arr_hist_syst_vars)
  if isHessian == False:
    #Nvariations = int(Nvariations/2)
    factor = 1
  else:
    factor = 2

  for i in range(0, Nvariations, 2):
    for j in range(1,(hist_nominal.GetNbinsX())+1):
      value_nominal=hist_nominal.GetBinContent(j)
      if value_nominal > 0:
        diff_down=arr_hist_syst_vars[i].GetBinContent(j)-value_nominal
        diff_up=arr_hist_syst_vars[i+1].GetBinContent(j)-value_nominal
        diff_sym=(diff_up-diff_down)/factor
        arr_hist_syst_vars[i].SetBinContent(j,value_nominal-diff_sym)
        arr_hist_syst_vars[i+1].SetBinContent(j,value_nominal+diff_sym)
      else: # empty bin
        arr_hist_syst_vars[i].SetBinContent(j,0)
        arr_hist_syst_vars[i+1].SetBinContent(j,0)

def ScaleDownVars(hist_nominal, arr_hist_syst_vars):
  for i in range(0, len(arr_hist_syst_vars)):
    for j in range(1, (hist_nominal.GetNbinsX()+1)):
      arr_hist_syst_vars[i].SetBinContent(j, hist_nominal.GetBinContent(j)+0.25*(arr_hist_syst_vars[i].GetBinContent(j)-hist_nominal.GetBinContent(j)))

def Fix_SingleVar(arr_hist_syst_vars, hist_nominal, histname_core_part, varname_to_fix0, varname_fixed_down0, varname_fixed_up0):
  # We fix Correct_varSET_SYS here. Create oppotite sign variation and then symmetryze it
  varname_to_fix=histname_core_part+'_'+varname_to_fix0
  varname_fixed_down=histname_core_part+'_'+varname_fixed_down0
  varname_fixed_up=histname_core_part+'_'+varname_fixed_up0

  #test_multiply=1 # enlarge the SET variation, just for fun
  #if test_multiply==1:
  #  print("Enlarge SET syst")

  for i in range(len(arr_hist_syst_vars)):
    this_histname = arr_hist_syst_vars[i].GetName()
    # Work with the variation which we are interested in:
    if this_histname == varname_to_fix:
      # Get binning
      nbins = arr_hist_syst_vars[i].GetNbinsX()
      arr_bin_edges = np.array(get_arr_bin_edges(arr_hist_syst_vars[i]))
      XaxisName = arr_hist_syst_vars[i].GetXaxis().GetName()
      YaxisName = arr_hist_syst_vars[i].GetYaxis().GetName()
      # Create two new histogrms:
      new_histogram_down = ROOT.TH1D(varname_fixed_down, '', nbins, arr_bin_edges)
      new_histogram_up   = ROOT.TH1D(varname_fixed_up,   '', nbins, arr_bin_edges)
      new_histogram_down.SetDirectory(0)
      new_histogram_up.SetDirectory(0)
      new_histogram_down.GetXaxis().SetName(XaxisName)
      new_histogram_down.GetYaxis().SetName(YaxisName)                        
      new_histogram_up.GetXaxis().SetName(XaxisName)                  
      new_histogram_up.GetYaxis().SetName(YaxisName)
      # Create opposite sign variation and symmetrize
      for j in range(nbins):
        nominal_bin_content  = hist_nominal.GetBinContent(j+1) # nominal
        up_var_bin_content   = arr_hist_syst_vars[i].GetBinContent(j+1) - nominal_bin_content # up (not absolute)
        down_var_bin_content = - up_var_bin_content
        symmetrised_bin_content = (up_var_bin_content - down_var_bin_content) / 2.
        # Fill histrograms
        ### just for fun
        #if test_multiply==1:
        #  symmetrised_bin_content*=50

        new_histogram_down.SetBinContent(j+1, nominal_bin_content - symmetrised_bin_content)
        new_histogram_up.SetBinContent(j+1,   nominal_bin_content + symmetrised_bin_content)
      # Replace existing historgram with fixed two (down and up)
      arr_hist_syst_vars[i] = new_histogram_down
      #arr_hist_syst_vars.append(new_histogram_up)
      arr_hist_syst_vars.insert(i+1, new_histogram_up)

# Get SF/PDF variations
def arr_GetInputVarsNames(dir_input, fname_nominal, tdir_vars, histname_core_part, input_sources):
  if len(input_sources)>0: # for PDF
    histnames_list=input_sources
  else: # for SF
    file_open=ROOT.TFile(dir_input+fname_nominal+'.root')
    file_open.cd(tdir_vars)
    histnames_list=ROOT.gDirectory.GetListOfKeys()
  
  arr_output_names_list = []
  for i_cat in range(len(histname_core_part)):
    output_names_list=[]
    output_names_up = [] # hold SF up vars
    output_names_down = [] # hold SF down vars
    output_names_others = [] # hold special SF vars
    for i_hist in histnames_list:
      if len(input_sources)>0: # for PDF
        this_histname = histname_core_part[i_cat] + "_" + i_hist # i_hist is the appendix provided by the list
        output_names_list.append(this_histname)
      else: # for SF
        this_histname = i_hist.GetName() # i_hist is the histogram
        if this_histname.startswith(histname_core_part[i_cat]):
          # separate up and down variations to avoid a reading bug of a few muon TTVA SF variations
          if "_up" in this_histname:
            output_names_up.append(this_histname)
            #print("in list: ", this_histname)
          elif "_down" in this_histname:
            output_names_down.append(this_histname)
            #print("in list: ", this_histname)
          else:
            output_names_others.append(this_histname)
            #print("in list: ", this_histname)
          #output_names_list.append(this_histname)
          #print(this_histname)
    for i_source in range(len(output_names_up)):
      output_names_list.append(output_names_up[i_source])
      output_names_list.append(output_names_down[i_source])
      #print(output_names_up[i_source], output_names_down[i_source])
    for i_source in range(len(output_names_others)):
      output_names_list.append(output_names_others[i_source])
      #print(output_names_others[i_source])
    arr_output_names_list.append(output_names_list)
  return arr_output_names_list

def GetCentralPDF(arr_names_list):
  arr_output_name_central=[]
  for i_cat in range(len(arr_names_list)):
    arr_output_name_central.append(arr_names_list[i_cat][0])
    arr_names_list[i_cat].pop(0)
  return arr_output_name_central


def arr_GetArrHistSystVars_SF(dir_input, fname_nominal, arr_names_list, tdir_vars, histname_core_part, arr_hist_nominal):
  arr_list_hist_syst_vars = []
  file_open=TFile.Open(dir_input + fname_nominal + '.root')
  for i_cat in range(len(arr_names_list)):
    #print(len(arr_names_list))
    list_hist_syst_vars = []
    for i in range(len(arr_names_list[i_cat])):
      this_histname_var = tdir_vars + '/' + arr_names_list[i_cat][i]
      this_hist_var = file_open.Get( this_histname_var )
      #print("CHECKING HERE:", this_hist_var.GetName())
      this_hist_var.SetDirectory(0)
      this_hist_var.SetName(arr_names_list[i_cat][i])
      this_hist_var.Add(arr_hist_nominal[i_cat]) # add the nominal
      list_hist_syst_vars.append(this_hist_var)
    arr_list_hist_syst_vars.append(list_hist_syst_vars)
  return arr_list_hist_syst_vars

'''
def arr_GetArrHistSystVars_SF(dir_input, fname_nominal, arr_names_list, tdir_vars, histname_core_part, arr_hist_nominal):
  """
  Read systematic variation histograms from a ROOT file, add nominal, 
  reorder each pair from (up, down) to (down, up), and verify swaps.
  """
  arr_list_hist_syst_vars = []
  file_open = TFile.Open(dir_input + fname_nominal + '.root')
  
  for i_cat in range(len(arr_names_list)):
    list_hist_syst_vars = []
    
    # Read histograms and add nominal
    for i in range(len(arr_names_list[i_cat])):
      this_histname_var = tdir_vars + '/' + arr_names_list[i_cat][i]
      this_hist_var = file_open.Get(this_histname_var)
      print("CHECKING HERE:", this_hist_var.GetName())
      this_hist_var.SetDirectory(0)
      this_hist_var.SetName(arr_names_list[i_cat][i])
      this_hist_var.Add(arr_hist_nominal[i_cat])  # add nominal
      list_hist_syst_vars.append(this_hist_var)
    
    # Reorder pairs: (up, down) -> (down, up)
    reordered = []
    for j in range(0, len(list_hist_syst_vars), 2):
      if j+1 < len(list_hist_syst_vars):
          reordered.append(list_hist_syst_vars[j+1])  # down
          reordered.append(list_hist_syst_vars[j])    # up
      else:
          # handle odd number of histograms safely
          reordered.append(list_hist_syst_vars[j])
  
    # Check swaps
    for k in range(0, len(list_hist_syst_vars)-1, 2):
      old_up = list_hist_syst_vars[k].GetName()
      old_down = list_hist_syst_vars[k+1].GetName()
      new_down = reordered[k].GetName()
      new_up = reordered[k+1].GetName()
      
      if old_up != new_up or old_down != new_down:
          print(f"SWAP CHECK PASSED for pair {k//2}: {old_up} ↔ {old_down}")
      else:
          print(f"WARNING: Swap might not have occurred correctly for pair {k//2}")
  
    # Optional: print reordered names
    for h in reordered:
      print("AFTER SORT:", h.GetName())
    
    arr_list_hist_syst_vars.append(reordered)
  
  return arr_list_hist_syst_vars
'''

def arr_GetArrHistSystVars_PDF(cats_hist_nominal, dir_input, fname_nominal, arr_name_central, arr_names_list, tdir_vars, histname_core_part, DoCLConv):
  arr_list_hist_syst_vars = []
  arr_central_PDF = []
  file_open=TFile.Open(dir_input + fname_nominal + '.root')
  for i_cat in range(len(arr_names_list)):
    #print(len(arr_names_list))
    list_hist_syst_vars = []
    central_histname = tdir_vars + '/' + arr_name_central[i_cat]
    central_hist = file_open.Get( central_histname )
    central_hist.SetDirectory(0)
    central_hist.SetName( arr_name_central[i_cat] );
    central_hist.Add(cats_hist_nominal[i_cat])
    arr_central_PDF.append(central_hist)
    
    #this_histname_central=tdir_central + '/' + histname_core_part[i_cat]
    #this_hist_central = file_open.Get(this_histname_central)
    #this_hist_central.SetName(histname_core_part[i_cat]+'_PDF14200')
    #this_hist_central.SetDirectory(0)
    #list_hist_syst_vars.append(this_hist_central)

    for i in range(len(arr_names_list[i_cat])):
      this_histname_var = tdir_vars + '/' + arr_names_list[i_cat][i]
      this_hist_var = file_open.Get( this_histname_var )
      if DoCLConv:
        this_hist_var.Scale(1./1.645) # 90% -> 68% CL conversion
      this_hist_var.SetDirectory(0)
      this_hist_var.SetName(arr_names_list[i_cat][i])
      #this_hist_var.Add(this_hist_central)
      #print('Adding PDF central value 14000, the 14057 up/down variations will be incorrect!!!')
      this_hist_var.Add(cats_hist_nominal[i_cat]) # make the absolute variation
      list_hist_syst_vars.append(this_hist_var)
    arr_list_hist_syst_vars.append(list_hist_syst_vars)
  return arr_list_hist_syst_vars, arr_central_PDF

# detector-level PDF reweighting (An approximation and temporary solution to the current QCD modelling)
def MultiplyPDFratio(hist_PDFratio, hist_input):
  if hist_PDFratio.GetNbinsX() == hist_input.GetNbinsX():
    for ibin in range(hist_PDFratio.GetNbinsX()):
      this_bincontent=hist_input.GetBinContent(ibin+1)
      this_binerror=hist_input.GetBinError(ibin+1)
      this_binratio=abs(hist_PDFratio.GetBinContent(ibin+1))
      hist_input.SetBinContent(ibin+1, this_bincontent * this_binratio)
      hist_input.SetBinError(ibin+1, this_binerror * ROOT.TMath.Sqrt(this_binratio))
  else:
    print('PDF reweighting: mis-match of NbinsX', hist_input.GetName(), hist_PDFratio.GetName())
    print('     ---> bins:', hist_input.GetNbinsX(), hist_PDFratio.GetNbinsX())
    

# A few muon trigger SF variations are named in an irregular way. Let's fix them here:
def FixSyst_MuonSF_trig(thiscat_arr_hist_SF, thiscat_hist_nominal, thiscat_name):
  list_systname=["MuTrigSys_PtEta_corr_iso_loose_avg", "MuTrigSys_PtEta_corr_dPhi_avg", "MuTrigSys_PtEta_corr_noIP_avg", "MuTrigSys_PtEta_corr_iso_tight_avg" ,"MuTrigSys_PtEta_corr_mlltight_avg"]
  list_nameUP=["MuTrigSys_PtEta_corr_iso_up", "MuTrigSys_PtEta_corr_dPhi_UP", "MuTrigSys_PtEta_corr_noIP_UP", "MuTrigSys_PtEta_corr_mlltight_UP"]
  list_nameDOWN=["MuTrigSys_PtEta_corr_iso_down", "MuTrigSys_PtEta_corr_dPhi_DOWN", "MuTrigSys_PtEta_corr_noIP_DOWN", "MuTrigSys_PtEta_corr_mlltight_DOWN"]
  for i_name in range(len(list_systname)):
    list_systname[i_name]=thiscat_name+"_"+list_systname[i_name]
  for i_name in range(len(list_nameUP)):
    list_nameUP[i_name]=thiscat_name+"_"+list_nameUP[i_name]
  for i_name in range(len(list_nameDOWN)):
    list_nameDOWN[i_name]=thiscat_name+"_"+list_nameDOWN[i_name]
  
  list_hist_process=[]
  list_hist_out=[]
  #print(list_systname)
  #print(list_nameUP)
  #print(list_nameDOWN)
  for hist in thiscat_arr_hist_SF:
    if hist.GetName() in list_systname:
      list_hist_process.append(hist)
  
  for i_name in range(len(list_systname)): 
    for hist in thiscat_arr_hist_SF:
      if hist.GetName() == list_systname[i_name]:
        thiscat_arr_hist_SF.remove(hist)
  
  for hist in list_hist_process:
    if hist.GetName()==list_systname[0]: # MuTrigSys_PtEta_corr_iso_loose_avg
      list_hist_out.append(hist)
  for hist in list_hist_process:
    if hist.GetName()==list_systname[3]: # MuTrigSys_PtEta_corr_iso_tight_avg
      list_hist_out.append(hist)
  for hist in list_hist_process:
    if hist.GetName()==list_systname[1]: # MuTrigSys_PtEta_corr_dPhi_avg
      list_hist_out.append(hist)
  for hist in list_hist_process:
    if hist.GetName()==list_systname[2]: # MuTrigSys_PtEta_corr_noIP_avg
      list_hist_out.append(hist)
  for hist in list_hist_process:
    if hist.GetName()==list_systname[4]: # MuTrigSys_PtEta_corr_mlltight_avg
      list_hist_out.append(hist)
  # 1. iso up/down
  list_hist_out[0].Add(list_hist_out[1],-1)
  list_hist_out[0].Scale(0.5)
  list_hist_out[0].SetName(list_nameDOWN[0])
  list_hist_out[1]=thiscat_hist_nominal.Clone(list_nameUP[0])
  list_hist_out[1].Add(list_hist_out[0],-1)
  list_hist_out[0].Add(thiscat_hist_nominal)
  list_hist_out[0].SetDirectory(0)
  list_hist_out[1].SetDirectory(0)
  # 2. output
  thiscat_arr_hist_SF.extend(list_hist_out)

# for BKG sources
def arrRemoveNegBin(arr_input_hist):
  for i_hist in arr_input_hist:
    for i_bin in range(i_hist.GetNbinsX()):
      if i_hist.GetBinContent(i_bin+1)<0:
        i_hist.SetBinContent(i_bin+1,0)

def SumBKGSources(arr_arr_hist_BKG, hname_sum):
  sum_hist=arr_arr_hist_BKG[0][0].Clone()
  sum_hist.Reset()
  sum_hist.SetName(hname_sum)
  sum_hist.SetDirectory(0)
  for i_arr_hist_BKG in arr_arr_hist_BKG:
    for i_hist_BKG in i_arr_hist_BKG:
      sum_hist.Add(i_hist_BKG)
  return sum_hist

def BuildBKGXsecVars(sum_hist, arr_hist_BKG, arr_uncertainties):
  arr_hist_BKGvars=[]
  for i_hist in range(len(arr_hist_BKG)):
    histname_base=arr_hist_BKG[i_hist].GetName()
    #down var
    hist_down=arr_hist_BKG[i_hist].Clone()
    hist_down.SetName(histname_base + '_DOWN')
    hist_down.SetDirectory(0)
    hist_down.Scale(0.-arr_uncertainties[i_hist])
    hist_down.Add(sum_hist)
    #up var
    hist_up=arr_hist_BKG[i_hist].Clone()
    hist_up.SetName(histname_base + '_UP')
    hist_up.SetDirectory(0)
    hist_up.Scale(arr_uncertainties[i_hist])
    hist_up.Add(sum_hist)
    
    arr_hist_BKGvars.append(hist_down)
    arr_hist_BKGvars.append(hist_up)
  return arr_hist_BKGvars

# get the MJ histograms
def GetAllMJHist(pathMJ, fnameMJ, tdir_central, list_tdir_systname, list_cats):
  fMJ = TFile.Open(pathMJ+fnameMJ, 'READ')
  output_cats_central = []
  output_cats_arr_vars = []
  # MJ central value
  for i_cat in range(len(list_cats)):
    #print(tdir_central+'/'+list_cats[i_cat])
    if re.search(r"_lEta\d+[mp]_cut\d+", list_cats[i_cat]):
      hMJname = re.sub(r"_lEta(\d+)[mp](_cut\d+)", r"_lEta\1\2", list_cats[i_cat])
      thishist = fMJ.Get(tdir_central+'/'+hMJname)
      thishist.Scale(0.5)
    else: 
      thishist = fMJ.Get(tdir_central+'/'+list_cats[i_cat])
    
    thishist.SetName(list_cats[i_cat]+'_MJcentral')
    thishist.SetDirectory(0)
    output_cats_central.append(thishist)

  # MJ variations
  for i_cat in range(len(list_cats)):
    arr_vars = []
    for i_syst in range(len(list_tdir_systname)):
      if re.search(r"_lEta\d+[mp]_cut\d+", list_cats[i_cat]):
        hMJname = re.sub(r"_lEta(\d+)[mp](_cut\d+)", r"_lEta\1\2", list_cats[i_cat])
        thishist = fMJ.Get(list_tdir_systname[i_syst]+'/'+hMJname)
        thishist.Scale(0.5)
      else:
        thishist = fMJ.Get(list_tdir_systname[i_syst]+'/'+list_cats[i_cat])

      thishist.SetName(list_cats[i_cat]+'_'+list_tdir_systname[i_syst])
      thishist.SetDirectory(0)
      for ibin in range(1, thishist.GetNbinsX()+1):
        thishist.SetBinError(ibin,0)
      arr_vars.append(thishist)
    output_cats_arr_vars.append(arr_vars)
  fMJ.Close()
  return output_cats_central, output_cats_arr_vars

#save the systematic variations to a root file

def write_syst_vars(rootfile, name_tdir, arr_hist_syst_vars, doLumiMulti, LumiMulti, isPDF = False, isHessian = True):
  if isPDF == False:
    rootfile.mkdir(name_tdir)
    rootfile.cd(name_tdir)
    for i_var in arr_hist_syst_vars:
      if doLumiMulti:
        i_var.Scale(LumiMulti)
      i_var.Write()
    rootfile.cd()

  elif isPDF and isHessian:
    rootfile.mkdir(name_tdir)
    rootfile.cd(name_tdir)
    for i_var in arr_hist_syst_vars:
      if doLumiMulti:
        i_var.Scale(LumiMulti)
      i_var.Write()
    rootfile.cd()
  elif isPDF and isHessian == False:
    rootfile.mkdir(name_tdir)
    rootfile.cd(name_tdir)
    #N = int(len(arr_hist_syst_vars)/2)
    N = len(arr_hist_syst_vars)
    for idx in range(0, N, 2):
      if doLumiMulti:
        arr_hist_syst_vars[idx].Scale(LumiMulti)
        arr_hist_syst_vars[idx + 1].Scale(LumiMulti)
      
      #print("SAVING BF", arr_hist_syst_vars[idx].GetName(), " : ", arr_hist_syst_vars[idx + 1].GetName())
      
      arr_hist_syst_vars[idx].Write()#arr_hist_syst_vars[idx + 1].GetName() + "_DOWN")
      arr_hist_syst_vars[idx + 1].Write()
      
      #print("SAVING AF", arr_hist_syst_vars[idx].GetName(), " : ", arr_hist_syst_vars[idx + 1].GetName(), "\n")
    rootfile.cd()