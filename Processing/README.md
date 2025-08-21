 HistMaker Processing

## Basic usage

- Compile:  
```
source setup.sh  
cd Processing  
source compile.sh
```

- Run (example) :
```
cd run  
HistMaker --config $WZDIR/Config/SigmaZanalysis/zee_DATA_5TeV.config --inputs ../Inputs/Samples_cern_eos/April2019/data17_WZ_lowMu_repro_5TeV.txt --outfile dataZ_5TeV.root
```  

- Available options:  
```
--config :	main configuration file
--confpath :	path to auxiliary configuration files (.cuts, .histos) (Default : $WZDIR/Config)
--inputs :  	txt file containing list of minitree input files  
--outfile : 	name of root file containing outputs  
--first :  	first event (Default : 0)  
--last :    	last event  (Default : -1)
--isMC :    	1/0 for MC/data
--sqrts : 	c.o.m energy, in TeV (default 5)
```
**New:** if either of `--isMC` and `--sqrts` options are not given, the data/MC and sqrt(s) settings are now automatically detected from the name of the dataset
* Files containing "mc16_XTeV" are assumed to be MC at X TeV
* Files containing "data" and "5/13TeV" are assumed to be data at 5/13 TeV
* If `--isMC` and `--sqrts` are given, these setting take precedence over automatic detection

- Available config files:

    Config files are split according to different analyses and to data and MC samples (5 and 13 TeV, seperatelly)
```
    - standard W analysis/selection:     use configs from Config/SigmaWanalysis/
    - standard Z analysis/selection:     use configs from Config/SigmaZanalysis/
    - MicroTree:                         use from Config/MicroTree (create micro ntuples)
    - WpTanalysis:                       use from Config/pTWanalysis/
```

- **NEW** "includes" in configurations:

  To avoid proliferation of similar, but not quite identical
  configuration files and ease updates, several of the configuration
  files now "include" other snippets. The syntax looks like:
```
include: ../Setup_Isolation_FixedCutLoose_elec_mu.config
```
or
```
include: WenuEvent.cuts 1
```

   The "include:" statement will lead to the file stated in the first
   argument being read in in place of the corresponding line.  *The
   path is relative to the path of the main configuration file.* Many
   "default" configurations are now provided as include-able snippets.
   In principle, included files may include other files, although we
   typically try to avoid this to keep configuration files clearer.

   Sometimes, it is needed to "skip" the first few lines of a file
   being included, the number of such lines can be specified in the
   second argument.

- Example config file : parametrizing selectors, cuts and histograms
```
Selections:
  - name: ElecID
      type: Electron
      cuts: Electron.cuts
      hist: Electron.histos
      levels: 0
  - name: WenuSelection
      type: Event
      cuts: WenuEvent.cuts
      hist: Wenu.histos
      levels: 1
```
  - name/type specify the selector (internal use)
  - *.cuts sets the file from where the selections are described (mandatory)
  - *.histos sets the file where the histograms to be stored are described (optional)
  - "levels: N" implies that the histograms are stored for the last N selections (optional; if absent, histograms are stored for all selections).

- Example cuts files

```
ElecID:
- [ "el_pt>20000.",                                         "$p_T > 20$ GeV" ]
- [ "(fabs(el_delta_z0)<0.5) && (fabs(el_d0sig)<5.)",	    "Vertexing cut" ]
- [ "(abs(el_eta) <= 1.37 || abs(el_eta) >= 1.52)",         "Crack cut" ]
- [ "abs(el_eta)<2.4",                                      "|#eta|<2.4" ]
- [ "el_isMedium==1",                                       "Medium ID" ]
```
Object selections use the variables stored in the minitree (see Common/include/MiniTreeMakerCommon.h).
Objects passing all selections are used in the Transient tree (see EventLoop/TransientTree.h).
The second field is used to set the corresponding lavel in the cutflow histogram.

```
WenuSelection: 
- [ "elcut_n==1",								"One electron"]
- [ "elcut_tlv[0].Pt() > 25000",				"p_{T}^{e}>25 GeV"]
- [ "met_tlv.Pt() > 25000",					    "E_{T}^{miss}>25 GeV"]
- [ "recoW_mT > 50000.",        	       		"m_{T}>50 GeV"]
```

- Configurable isolation for leptons. You need to 1) define the isolation WP in your .config file AND 2) add the isolation requirement to the event-level .cuts file.
Options with their default values are given below. For muons replace in the configs below ELEC->MUON.
You define the iso WP by choosing the cone type to cut on, a lower and an upper bound and whether to divide by pt (with their default values):

```
ELECISO_TOPOETCONE_TYPE           : ""    (possible: topoetcone20/30/40; additionally, only for electrons: topoetcone20/30/40ptCorrection )
ELECISO_TOPOETCONE_MAXVAL         : 99999999.
ELECISO_TOPOETCONE_MINVAL         : -99999999.
ELECISO_TOPOETCONE_DIVIDEBYPT     : true

ELECISO_PTCONE_TYPE            : "" (possible : ptcone20, ptvarcone20/30/40)
ELECISO_PTCONE_MAXVAL          : 99999999.
ELECISO_PTCONE_MINVAL          : -99999999.
ELECISO_PTCONE_DIVIDEBYPT      : true
ELECISO_PTCONE_APPLY_PT_CAP    : false
ELECISO_PTCONE_PT_CAP_VALUE    : 50000 # MeV
```
  The current "default isolation" is specified in the include file
  [Setup_Isolation_FixedCutLoose_elec_mu.config](Processing/Config/Setup_Isolation_FixedCutLoose_elec_mu.config).

The result of the selection will be written to the output transient tree (elcut_isIsolated[0] below), so you need to apply it at event level. 

```
WenuSelection: 
- [ "elcut_n==1",					"One electron"]
- [ "elcut_tlv[0].Pt() > 25000",			"p_{T}^{e}>25 GeV"]
- [ "elcut_isIsolated[0]",				"Isolation"]
- [ "met_tlv.Pt() > 25000",			        "E_{T}^{miss}>25 GeV"]
- [ "recoW_mT > 50000.",        	       		"m_{T}>50 GeV"]
```


Event selections use the variables stored in the transient tree. As the input and transient trees are synchronized, it is also possible to apply cuts on variables in the former.

- Example histos file

```
Event:
- ["nel;       n_{cand}",                      "1>0",               "elcut_n", 5, 0, 5 ]
- ["elIndex;   index",                         "1>0",               "elcut_index", 10, 0, 10 ]
- ["elEta;     #eta_{l}",                      "1>0",               "elcut_tlv.Eta()", 100, -3, 3 ]
- ["elPt;      p_{T}^{e}",                     "1>0",               "elcut_tlv.Pt()", 100, 0, 100000 ]
- ["uT;        u_{T} [GeV]",                   "1>0",               "ut_tlv.Pt()",  100, 0, 100000 ]
- ["uTplus;    u_{T} [GeV]",                   "elcut_charge[0]>0", "ut_tlv.Pt()",  100, 0, 100000 ]
- ["uTminus;   u_{T} [GeV]",                   "elcut_charge[0]<0", "ut_tlv.Pt()",  100, 0, 100000 ]
- ["met;       E_{T}^{miss}",                  "1>0",               "met_tlv.Pt()", 100, 0, 100000 ]
- ["mT;        m_{T}^{W}",                     "1>0",               "recoW_mT", 100, 0, 200000 ]
- ["mTplus;    m_{T}^{W+}",                    "elcut_charge[0]>0", "recoW_mT", 100, 0, 200000 ]
- ["mTminus;   m_{T}^{W-}",                    "elcut_charge[0]<0", "recoW_mT", 100, 0, 200000 ]
```
Meaning of the fields:
  - 1: histograms name (as stored in the output file) and axis title
  - 2: additional cut applied before filling
  - 3: variable to plot
  - 4-6 : binning

## User analyses

### Generate analysis skeleton

```
cd UserAnalysis  
python NewAnalysis.py MyAnalysis
```
This generates a class named MyAnalysis, with the proper calling structure.  

### Edit

Modify code in MyAnalysis to suit your needs:
  - histograms defined in header file
  - initialized in Initialize()
  - filled in ExecuteBeforeSelection and/or Exectute AfterSelection
  - written out in Finalize()  
See Example.h/.cxx.

### Configure  

The .config file should have two lines like:  
```
USERANA_LIST    :       [Example,MyAnalysis] # comma-separated list, between brackets. This will schedule Example and MyAnalysis
USERANA_SEL     :       WenuSelection # name of selector which should pass, to trigger "ExecuteAfterSelection".
```  

  "ExecuteBeforeSelection" is called for all events (see e.g. wenuanalysis.config).  
  Outputs are found in a separate directory in the output file.

## Reweightings

- Declaration in /config file:  
```
REWEIGHTERS	:	[A,B,C]
REWEIGHTERS_SEL	:	Truth
```  
schedules reweightings A, B and C. REWEIGHTERS_SEL sets the selector
for which reweighted histograms are stored (should be Event or Truth).
Weight variations are only stored at the final selection level.  The
available reweighters are located under Processing/Reweighters.
(Note the "default" includes cannot be combined with others easily at this stage.)

- W/Z boson mass and width  
```
REWEIGHTERS	:	[BosonMass]  
BOSONTYPE    		 :	W  
MASSSTEPS		 :	[-100, -50, -25, 0, 25, 50, 100]  
WIDTHSTEPS		 :	[-100, -50, 0, 50, 100]
```
The mass and width steps are given in MeV, with respect to the nominal mass in the MC.
A default setup is provided in [Config/Setup_BosonMass_Reweight.config](Processing/Config/Setup_BosonMass_Reweight.config)

- PDFs  
```
REWEIGHTERS	:	[PDF]  
```  
Applies PDF weights according to the Powheg internal weights stored in the input trees. 

- spin correlations: **TODO**

## Calibration files

To setup the path for calibration files : efficiency SFs, recoil calibration, lepton calibration
The path will be CALIBCORRPATH/CALIBCORRTAG
```  
CALIBCORRPATH		:	/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/
CALIBCORRTAG		:	2018_v00/
```
The default files will now simply include [Config/Correction_PathTag.config](Processing/Config/Correction_PathTag.config).

### Efficiencies

- Default muon corrections are provided in [Config/Correction_mu_5TeV.config](Processing/Config/Correction_mu_5TeV.config) and [Config/Correction_mu_13TeV.config](Processing/Config/Correction_mu_13TeV.config). They will look similar to the following:
```
MUONSF_USR         : 1

MUONSF_USR_TRIG    : MuonSF_Trig_13TeV.root
MUONSF_USR_TRIG_WP : Trig_SF_HLT_mu14_LooseProbes

MUONSF_USR_RECO    : MuonSF_Reco_13TeV.root
MUONSF_USR_RECO_WP : RecoMedium
``` 
- Similarly, default electron corrections are provided in [Config/Correction_elec_5TeV.config](Processing/Config/Correction_elec_5TeV.config) and [Config/Correction_elec_13TeV.config](Processing/Config/Correction_elec_13TeV.config).

### Hadronic recoil calibration

To activate recoil calibration, use flags like:
```
RECOILCALIB_USR		:	1
RECOILCALIBDATA		:	HRcalib_Z_5TeV_ROOT610.root
RECOILCALIB_Channel	:	wm
```  
A default setup is provided in [Config/Correction_HR_5TeV.config](Processing/Config/Correction_HR_5TeV.config) and [Config/Correction_HR_13TeV.config](Processing/Config/Correction_HR_13TeV.config), but currently the RECOILCALIB_Channel has to be user-selected to wp/wm/z matching the reco-selection.

### Z vertex reweighting

To activate Z vertex reweighting use the following flag
``` 
VTXWEIGHT_USR: 1
```
This is only to be used for 13 TeV and the corresponding include file
is
[Config/Correction_Vtx.config](Processing/Config/Correction_Vtx.config)

### Histogram normalization

The following flags normaliza the output histograms to the expected number of events : 
```
DATAINTLUMI             :       258.4       # Integrated luminosity in pb-1
LUMISYST                :       0.05        # fractional uncertainty
APPLY_LUMINORM          :       1	
```

To produce histograms with normalization varied within uncertainties (process cross section and luminosity):
```
APPLY_NORMSYST          :       1
```
