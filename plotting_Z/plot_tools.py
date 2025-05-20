import ROOT as r
import os
import inspect
import numpy as np
import subprocess

r.gInterpreter.AddIncludePath(subprocess.run(['lhapdf-config', '--incdir'], stdout=subprocess.PIPE).stdout.decode('utf-8'))
#r.gROOT.SetMacroPath(os.environ["WZDIR"] + "/../Plotting_Z")
#/afs/cern.ch/user/m/mbiyabi/ANA_ZMASS/HistMaker/plotting_Z
r.gROOT.SetMacroPath("/afs/cern.ch/user/m/mbiyabi/ANA_ZMASS/HistMaker/plotting_Z")
r.gROOT.LoadMacro("MyCanvas.C")
r.gROOT.LoadMacro("lhapdf_utils.h")

def findcolor(label):
   """Return the color for this label"""
   colors = {
         "Data": r.kBlack,
         "WW": r.kOrange,
         "WZ": r.kOrange+1,
         "ZZ": r.kOrange+2,
         "tt": r.kGreen+1,
         "Z #rightarrow #tau#tau": r.kViolet,
         "Z #rightarrow #mu#mu": r.kWhite
         }
   for c in colors.keys():
      if c in label:
         return colors[c]
   return r.kGray

def PrintFrame():
   callerframerecord = inspect.stack()[1]    # 0 represents this line
                                            # 1 represents line at caller
   frame = callerframerecord[0]
   info = inspect.getframeinfo(frame)
   print(info.filename, info.function, info.lineno)

def fixgraph(tg):
   """
   hadd does not work on TGraphs. This function receives a TGraph obtained from hadd, and fixes it.
   """
   xs, ys, dxs, dys = [], [], [], []
   gn = tg.GetN()
   for i in range(gn):
      xs.append(tg.GetPointX(i))
      ys.append(tg.GetPointY(i))
      dxs.append(tg.GetErrorX(i))
      dys.append(tg.GetErrorY(i))

   xx, yy, dxx, dyy = [], [], [], []
   for x in xs:
      if x in xx:
         continue
      y_tocombine = [ys[i] for i in range(gn) if xs[i]==x]
      dy_tocombine = [dys[i] for i in range(gn) if xs[i]==x]
      dx_tocombine = [dxs[i] for i in range(gn) if xs[i]==x]

      # BLUE
      w = [1/dy**2 if dy>0 else 1 for dy in dy_tocombine]
      sumw = sum(w)
      w = [wi/sumw for wi in w]
      y = sum([y_tocombine[i]*w[i] for i in range(len(w))])
      dy = np.sqrt(1/sumw)
      dx = dx_tocombine[0]

      xx.append(x)
      yy.append(y)
      dxx.append(dx)
      dyy.append(dy)

   ans = r.TGraphErrors(len(xx))
   for i in range(len(xx)):
      ans.SetPoint(i, xx[i], yy[i])
      ans.SetPointError(i, dxx[i], dyy[i])
   ans.SetName("graph_tmp_"+str(int(np.random.uniform(1e7))))
   return ans



def datamc(histos, outputdir, fullpath):
   if len(histos)==0 or histos[0] is None:
      return None
   c = r.MyCanvas(outputdir+'/'+fullpath+'/'+histos[0].GetName(), histos[0].GetXaxis().GetTitle(), "Entries")
   # c.SetLogy()
   os.makedirs(outputdir+'/'+fullpath, exist_ok=True)
   hs = r.THStack("mcstack","")
   hs.Add(histos[1])
   totmc = histos[1].Clone("totmc")
   if len(histos)>2:
      for h in histos[2:]:
         if not np.isnan(h.Integral()):
            hs.Add(h)
            totmc.Add(h)
   c.CanvasWithHistogramsStackRatioPlot(histos[0],hs,totmc,"data/MC", "EP", "HISTSAME")
   c.PrintCanvas()

def crawl(tdir, tfiles, labels,normfactor ,outputdir, fullpath=""):
   for o in tdir.GetListOfKeys():
      cl = r.gROOT.GetClass(o.GetClassName())
      if cl.InheritsFrom("TH1D"):
         histname = o.GetName()
         h = o.ReadObj()
         h.SetTitle(labels[0])
         histos = [h]
         for i in range(1,len(tfiles)):
            tfm = tfiles[i]
            l = labels[i]
            col = findcolor(l)
            h = tfm.Get(fullpath+histname)
            if not h:
               print("ERROR, could not find %s in %s" % (histname, f))
            else:
               h.SetTitle(l)
               # h.SetLineColor(col)
               h.SetLineColor(r.kBlack)
               # h.SetMarkerColor(col)
               h.SetFillColor(col)
               # h.SetFillStyle(1001)
               h.Scale(normfactor)
               histos.append(h)
         datamc(histos,outputdir,fullpath)
      elif cl.InheritsFrom("TDirectoryFile"):
         crawl(o.ReadObj(), tfiles, labels, normfactor,outputdir, fullpath+o.GetName()+'/')

def plotTemplates(inputfile, outputdir, dirname="", histname="", normvars=False):
   """
   Compare templates found in inputfile.

   If dirname and histname are provided, only plot those.
   Otherwise, scan the files to find everything we have to plot.
   """
   tfile = r.TFile(inputfile)

   if dirname=="" and histname=="":
      # find the WeightVariations directories
      for o in tfile.GetListOfKeys():
         cl = r.gROOT.GetClass(o.GetClassName())
         if cl.InheritsFrom("TDirectoryFile") and "WeightVariations" in o.GetName():
            for o2 in o.ReadObj().GetListOfKeys():
               cl2 = r.gROOT.GetClass(o2.GetClassName())
               if cl2.InheritsFrom("TH1") and "dM000_dG000" in o2.GetName():
                  plotTemplates(inputfile, outputdir, 
                        dirname=o.GetName().replace("_WeightVariations",""), 
                        histname=o2.GetName().replace("_dM000_dG000",""), normvars=normvars)
      return

   hnom = tfile.Get(dirname+'/'+histname)
   nomint = hnom.Integral()
   histos_dM, histos_dG = [hnom], [hnom]
   names_dM, names_dG = ["nominal"], ["nominal"]

   tdir = tfile.Get(dirname+'_WeightVariations')
   for o in tdir.GetListOfKeys():
         cl = r.gROOT.GetClass(o.GetClassName())
         oname = o.GetName()
         if cl.InheritsFrom("TH1") and histname in oname:
            if "dM000" in oname and not "dG000" in oname:
               h = o.ReadObj()
               h.Add(hnom)
               if (normvars): h.Scale(nomint/h.Integral())
               histos_dG.append(h)
               n = oname.replace(histname,"").replace("dM000","").replace("_","")
               n = n + " (#Delta RMS = %.1f MeV)" % (1000*(h.GetRMS() - hnom.GetRMS()))
               names_dG.append(n)
            elif "dG000" in oname and not "dM000" in oname:
               h = o.ReadObj()
               h.Add(hnom)
               if (normvars): h.Scale(nomint/h.Integral())
               histos_dM.append(h)
               n = oname.replace(histname,"").replace("dG000","").replace("_","")
               n = n + " (#Delta m = %.1f MeV)" % (1000*(h.GetMean() - hnom.GetMean()))
               names_dM.append(n)

   os.makedirs(outputdir+'/'+dirname, exist_ok=True)

   if len(histos_dM)>1:
      c_dM = r.MyCanvas(outputdir+'/'+dirname+'/'+histname+'_dM', hnom.GetXaxis().GetTitle(), "Entries")
      c_dM.SetRatioRange(0.9,1.1)
      c_dM.SetLegendPosition(0.63, 0.7, 0.95, 0.9)
      c_dM.CanvasWithMultipleHistogramsRatioPlot(histos_dM, names_dM)
      c_dM.PrintCanvas()
   if len(histos_dG)>1:
      c_dG = r.MyCanvas(outputdir+'/'+dirname+'/'+histname+'_dG', hnom.GetXaxis().GetTitle(), "Entries")
      c_dG.SetRatioRange(0.9,1.1)
      c_dG.SetLegendPosition(0.63, 0.7, 0.95, 0.9)
      c_dG.CanvasWithMultipleHistogramsRatioPlot(histos_dG, names_dG)
      c_dG.PrintCanvas()

def plotThVariations(inputfile, outputdir, dirname="", histname="", pdfname="", normvars=False):
   """
   Plot theory variations found in inputfile.

   If dirname and histname are provided, only plot those.
   Otherwise, scan the files to find everything we have to plot.
   Optional: if pdfname is provided, then LHAPDF is called to plot the uncertainty.
   """
   tfile = r.TFile(inputfile)
   nomtag = "MUR1_MUF1_PDF14000"
   nompdf = "CT18NNLO"
   searchtag = "MUR1_MUF1_PDF14001"

   if dirname=="" and histname=="":
      # find the WeightVariations directories
      for o in tfile.GetListOfKeys():
         cl = r.gROOT.GetClass(o.GetClassName())
         if cl.InheritsFrom("TDirectoryFile") and "WeightVariations" in o.GetName():
            for o2 in o.ReadObj().GetListOfKeys():
               cl2 = r.gROOT.GetClass(o2.GetClassName())
               if (cl2.InheritsFrom("TH1") or cl2.InheritsFrom("TGraph")) and searchtag in o2.GetName():
                  plotThVariations(inputfile, outputdir, 
                        dirname=o.GetName().replace("_WeightVariations",""), 
                        histname=o2.GetName().replace("_"+searchtag,""), normvars=normvars)
      return

   # if not "fb" in histname:
   #    return
   # if not "Cos" in dirname:
   #    return
   print(dirname, histname)
   hnom = tfile.Get(dirname+'/'+histname)
   nomint = hnom.Integral()
   # if we have a TGraph, convert it to TH1
   isgraph = r.gROOT.GetClass(hnom.ClassName()).InheritsFrom("TGraph")
   if isgraph:
      hnom = r.graph2hist(fixgraph(hnom))
   histos_scales, histos_pdf, histos_nominal = [], {}, []
   names_scales, names_nominal = [], []
   dir_weightvars = tfile.Get(dirname+'_WeightVariations')
   # dir_weightvars.__class__ = r.TDirectoryFile

   from allTheoryVariations import allTheoryVariations
   for key, val in allTheoryVariations.items():
      if key=="scales":
         for tag in val:
            if tag == nomtag:
               h = hnom
            else:
               h = dir_weightvars.Get(histname+'_'+tag)
               if not h:
                  print("ERROR while reading histos for "+key)
                  print("could not find "+dirname+'_Weightvariations/'+histname+'_'+tag)
                  continue
               # in case of CosThetaStar, no need to add nominal
               if dirname != "CosThetaStar":
                  h.Add(hnom)
               if normvars: h.Scale(nomint/h.Integral())
            # if we have a TGraph, convert it to TH1
            if isgraph and not h == hnom:
               h = r.graph2hist(fixgraph(h))
            histos_scales.append(h)
            mur = tag.split('_')[0].replace("MUR","")
            muf = tag.split('_')[1].replace("MUF","")
            names_scales.append("#mu_{R}=%s #mu_{F}=%s" % (mur, muf))

      else:
         if type(val)==str:
            tag = val
            if tag == nomtag:
               h = hnom
            else:
               h = dir_weightvars.Get(histname+'_'+tag)
               if not h:
                  print("ERROR while reading histos for "+key)
                  print("could not find "+dirname+'_Weightvariations/'+histname+'_'+tag)
                  continue
               # in case of CosThetaStar, no need to add nominal
               if dirname != "CosThetaStar":
                  h.Add(hnom)
               if normvars: h.Scale(nomint/h.Integral())
            # if we have a TGraph, convert it to TH1
            if isgraph:
               h = r.graph2hist(fixgraph(h))
            histos_nominal.append(h)
            names_nominal.append(key)
         
         else: # type(val) == list
            histos_pdf[key] = []
            isFirst = True
            for tag in val:
               if tag == nomtag:
                  h = hnom
               else:
                  h = dir_weightvars.Get(histname+'_'+tag)
                  if not h:
                     print("ERROR while reading histos for "+key)
                     print("could not find "+dirname+'_Weightvariations/'+histname+'_'+tag)
                     continue
                  # in case of CosThetaStar, no need to add nominal
                  if dirname != "CosThetaStar":
                     h.Add(hnom)
                  if normvars: h.Scale(nomint/h.Integral())
               # if we have a TGraph, convert it to TH1
               if isgraph and not h == hnom:
                  h = r.graph2hist(fixgraph(h))
               histos_pdf[key].append(h)

               # add the first set to the list of nominals
               if isFirst:
                  histos_nominal.append(h)
                  names_nominal.append(key)
                  isFirst = False


   os.makedirs(outputdir+'/'+dirname, exist_ok=True)

   # scales
   if len(histos_scales)!=9:
      print("ERROR! I expected 9 histos for scales, but got %d" % len(histos_scales))
   else:
      c_scales = r.MyCanvas(outputdir+'/'+dirname+'/'+histname+'_scales', hnom.GetXaxis().GetTitle(), "Entries")
      c_scales.SetLegendPosition(0.63, 0.7, 0.95, 0.9)
      if not isgraph:
         c_scales.SetRatioRange(0.9,1.1)
         c_scales.CanvasWithMultipleHistogramsRatioPlot(histos_scales, names_scales)
      else:
         c_scales.SetRatioRange(-0.01,0.01)
         c_scales.SetYRange(-0.2,0.4)
         c_scales.CanvasWithMultipleHistogramsRatioPlot(histos_scales, names_scales, "diff.",
               r.kBlack, r.kRed,
               False, False,
               "E", "HISTSAME", True)
      c_scales.PrintCanvas()

   # comparison of PDFs
   if len(histos_nominal)>1:
      # re-organise the list so that nominal is first
      histos_nominal_sorted = [hnom]
      names_nominal_sorted = [nompdf]
      for i in range(len(names_nominal)):
         if names_nominal[i] != nompdf:
            histos_nominal_sorted.append(histos_nominal[i])
            names_nominal_sorted.append(names_nominal[i])

      c_nominal = r.MyCanvas(outputdir+'/'+dirname+'/'+histname+'_nominal', hnom.GetXaxis().GetTitle(), "Entries")
      c_nominal.SetLegendPosition(0.63, 0.7, 0.95, 0.9)
      if not isgraph:
         c_nominal.SetRatioRange(0.9,1.1)
         c_nominal.CanvasWithMultipleHistogramsRatioPlot(histos_nominal_sorted, names_nominal_sorted)
      else:
         c_nominal.SetRatioRange(-0.01,0.01)
         c_nominal.SetYRange(-0.2,0.4)
         c_nominal.CanvasWithMultipleHistogramsRatioPlot(histos_nominal_sorted, names_nominal_sorted, "diff.",
               r.kBlack, r.kRed,
               False, False,
               "E", "HISTSAME", True)
      c_nominal.PrintCanvas()

   # individual PDF errors
   for pdfname in histos_pdf.keys():
      if len(histos_pdf[pdfname])<1:
         continue
      pdfset = r.PDFSet(pdfname)
      size_check = len(histos_pdf[pdfname]) == pdfset.size()
      if not size_check:
         print("size mismatch for %s... expected %d, got %d" % (pdfname, pdfset.size(), len(histos_pdf[pdfname])))
         if len(histos_pdf[pdfname]) == pdfset.size() - 1:
            print("symmetrising the last eigen vector")
            histos_PDF_allsets = histos_pdf[pdfname]
            h_pdflast = histos_PDF_allsets[0].Clone("pdflast_"+pdfname)
            h_pdflast.Scale(2)
            h_pdflast.Add(histos_PDF_allsets[-1], -1)
            histos_PDF_allsets.append(h_pdflast)
            names_PDF_allsets = [str(i) for i in range(len(histos_PDF_allsets))]
            names_PDF_allsets[0] = pdfname
         else: 
            continue
      else:
         histos_PDF_allsets = histos_pdf[pdfname]
         names_PDF_allsets = [str(i) for i in range(len(histos_PDF_allsets))]
         names_PDF_allsets[0] = pdfname

      # do the plotting
      c_PDF_allsets = r.MyCanvas(outputdir+'/'+dirname+'/'+histname+'_'+pdfname+'_allsets', hnom.GetXaxis().GetTitle(), "Entries")
      c_PDF_allsets.SetLegendPosition(0.63, 0.7, 0.95, 0.9)
      if not isgraph:
         c_PDF_allsets.SetRatioRange(0.9,1.1)
         c_PDF_allsets.CanvasWithMultipleHistogramsRatioPlot(histos_PDF_allsets, names_PDF_allsets)
      else:
         c_PDF_allsets.SetRatioRange(-0.005,0.005)
         c_PDF_allsets.SetYRange(-0.1,0.2)
         c_PDF_allsets.CanvasWithMultipleHistogramsRatioPlot(histos_PDF_allsets, names_PDF_allsets, "diff.",
               r.kBlack, r.kRed,
               False, False,
               "E", "HISTSAME", True)
      c_PDF_allsets.PrintCanvas()
      # c_PDF_allsets.PrintCanvas_C()

      # also draw the PDF uncertainty as computed by LHAPDF
      tg_pdf = r.pdfuncert(histos_PDF_allsets, pdfname)
      tg_nom = r.hist2graph(histos_PDF_allsets[0])
      c_PDF_uncert = r.MyCanvas(outputdir+'/'+dirname+'/'+histname+'_'+pdfname, hnom.GetXaxis().GetTitle(), "Entries")
      c_PDF_uncert.SetLegendPosition(0.63, 0.7, 0.95, 0.9)
      if not isgraph:
         c_PDF_uncert.SetRatioRange(0.9,1.1)
         c_PDF_uncert.CanvasWithGraphRatioPlot(tg_nom, tg_pdf, pdfname, "PDF uncert", "relative uncert", 
               r.kBlack, r.kRed, "P", "2")
      else:
         c_PDF_uncert.SetRatioRange(-0.01,0.01)
         c_PDF_uncert.SetYRange(-0.2,0.4)
         c_PDF_uncert.CanvasWithGraphRatioPlot(tg_nom, tg_pdf, pdfname, "PDF uncert", "relative uncert", 
               r.kBlack, r.kRed, "P", "2", True)
      c_PDF_uncert.PrintCanvas()
      # c_PDF_uncert.PrintCanvas_C()

      # also draw the correlation matrix
      hcor = r.pdfcorr(histos_PDF_allsets, pdfname)
      hcor.SetTitle(histos_PDF_allsets[0].GetTitle() + " (" + pdfname + ")")
      ccor = r.MyCanvas(outputdir+'/'+dirname+'/'+histname+'_'+pdfname+'_cor', hnom.GetXaxis().GetTitle(), hnom.GetXaxis().GetTitle()) 
      # better for the correlation matrix
      r.MyCanvas.CreateGradientColorTable()
      ccor.SetZRange(-1,1)
      ccor.CanvasWith2DHistogram(hcor,"COLZ")
      ccor.PrintCanvas()

def compareVariations(files, tags, outputdir, normvars=False, scale=1., ratiomax=1.04):
   """
   Compare all histograms in files (a list of strings, all files assumed to have the same structure).
   """
   if len(files) != len(tags):
      print("ERROR inconsistent number of files and tags")
      return None

   tfiles = []
   for i in range(len(files)):
      f = files[i]
      t = tags[i]
      if os.path.isfile(f):
         tfile = r.TFile(f)
         if not tfile.IsOpen(): continue
         tfiles.append(tfile)

   tfile_nom = r.TFile(files[0])
   filesysts = tfiles[1:]

   # make a list of the histos to draw
   histnames = []
   tfsyst_first = filesysts[0]
   for o in tfsyst_first.GetListOfKeys():
      if "Truth" in o.GetName(): continue # skip truth
      cl = r.gROOT.GetClass(o.GetClassName())
      if cl.InheritsFrom("TDirectoryFile"):
         for o2 in o.ReadObj().GetListOfKeys():
            cl2 = r.gROOT.GetClass(o2.GetClassName())
            if cl2.InheritsFrom("TH1D"):
               histnames.append(o.GetName()+'/'+o2.GetName())

   # loop over histo names
   for hn in histnames:
      # print(hn)
      dirname, histname = hn.split('/')
      hnom = tfile_nom.Get(hn)
      if not hnom: continue
      nomint = hnom.Integral()
      hnom.Scale(scale)
      histos = {tags[0]: hnom}

      for i in range(1,len(files)):
         s = tags[i]
         tf = tfiles[i]
         h = tf.Get(hn)
         if not h: break
         if normvars and h.Integral()!=0: h.Scale(nomint/h.Integral())
         histos[s] = h

      if len(histos) != len(files): continue

      os.makedirs(outputdir+'/'+dirname, exist_ok=True)

      c = r.MyCanvas(outputdir+'/'+dirname+'/'+histname, hnom.GetXaxis().GetTitle(), "Entries")
      c.SetRatioRange(2-ratiomax,ratiomax)
      c.SetLegendPosition(0.63, 0.7, 0.95, 0.9)
      c.CanvasWithMultipleHistogramsRatioPlot(list(histos.values()), list(histos.keys()))
      c.PrintCanvas()


def plotMuCalibSys(nomfile, systdir, outputdir, normvars=False):
   """
   Compare template variations for files in systdir, compared to the nominal in nomfile.

   Scan the files to find everything we have to plot.
   """
   musysts = [
         "MUON_ID__1down",
         "MUON_ID__1up",
         "MUON_MS__1down",
         "MUON_MS__1up",
         # "MUON_SAGITTA_RESBIAS__1down",
         # "MUON_SAGITTA_RESBIAS__1up",
         # "MUON_SAGITTA_RHO__1down",
         # "MUON_SAGITTA_RHO__1up",
         "MUON_SCALE__1down",
         "MUON_SCALE__1up",
         ]

   basename = nomfile.split('/')[-1]

   files = [nomfile]
   tags = ["nominal"]
   scale = 1./7. # FIXME temporary dirty hack
   for syst in musysts:
      systfile = systdir+'/'+basename.replace('.root', '_var'+syst+'.root')
      files.append(systfile)
      tags.append(syst)

   compareVariations(files, tags, outputdir, normvars, scale)
