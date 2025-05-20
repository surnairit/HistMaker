from ROOT import TFile
import mcnorm

class ConfigSection:
   """A section of the TRExFitter config file"""
   def __init__(self, name, title, data={}):
      self.name = name
      self.title = title
      self.data = data

   def dump(self, f, prefix=""):
      """
      Dump section cs to file f.
      Start all lines with prefix.
      """
      f.write(prefix + self.name + ": " + self.title + "\n")

      if isinstance(self.data, dict):
         for key, val in self.data.items():
            f.write(prefix + "  " + key + ": " + str(val) + "\n")
      elif isinstance(self.data, ConfigSection):
         self.data.dump(f, prefix+"  ")
      else:
         print("ERROR wrong data type %s" % type(self.data))


      f.write("\n")

class ConfigFile:
    """A simple class to handle the TRExFitter config file"""

    def __init__(self, histnames, outdir_inputs, mclumi, lumi=dict()):
        """Constructor"""
        self.sections = []
        self.histnames = histnames  # This is now a dictionary
        self.outdir_inputs = outdir_inputs
        self.mclumi = mclumi
        self.lumi = lumi
        self.totallumi = 0
        for l in self.lumi.values():
            self.totallumi += l

    def setlumi(self, lumi):
        self.lumi = lumi
        self.totallumi = 0
        for l in self.lumi.values():
            self.totallumi += l


    def buildJobSection(self):
      """Write the Job section"""
      vals = {
            "CmeLabel": "\"13 TeV\"",
            "LumiLabel": "\"%.1f fb^{-1}\"" % (self.totallumi*1e-3),
            "POI": "\"mz\"",
            "ReadFrom": "HIST",
            "HistoPath": "\"Inputs\"",
            "DebugLevel": "2",
            "SystControlPlots": "TRUE",
            "UseGammaPulls": "TRUE",
            "MCstatThreshold": "0.05",
            "SystPruningShape": "0.0001",
            "SystPruningNorm": "0.0001",
            # "PropagateSystsForMorphing": "TRUE"
            }
      cslabel = ConfigSection("Label", "\"Z mass\"", vals)
      self.sections.append(ConfigSection("Job", "\"Zmass\"", cslabel))

    def buildFitSection(self):
      """Write the Fit section"""
      vals = {
         "FitType": "SPLUSB",
         "FitRegion": "CRSR",
         "doLHscan": "mz",
         "UseMinos": "mz",
         "LHscanMin": "91.185",
         "LHscanMax": "91.189",
            }
      self.sections.append(ConfigSection("Fit", "\"myFit\"", vals))

    def buildMorphingSection(self):
      """Write the Morphing section"""
      vals = {
            "FitFunction": "QUADRATIC"
            }
      self.sections.append(ConfigSection("Morphing", "morphing", vals))

    def buildRegionSection(self, histname):
      """Write the Region section"""
      vals = {
           "Type": "SIGNAL",
           "HistoName": "\""+histname+"\"",
           "VariableTitle": "\"m_{#mu#mu} [GeV]\"",
           "Label": "\"Signal Region\"",
           "ShortLabel": "\"SR\"",
           "Regions": "\"SR\""
            }
      self.sections.append(ConfigSection("Region", "\"SR\"", vals))
      

    def buildBkgSection(self, histname):
      vals = {
           "Type": "CONTROL",
           "HistoName": "\""+histname+"\"",
           "VariableTitle": "\"m_{e#mu} [GeV]\"",
           "Label": "\"Control Region\"",
           "ShortLabel": "\"CR_emu\"",
           "Regions":"\"CR_emu\""
            }
      self.sections.append(ConfigSection("Region", "\"CR_emu\"", vals))

    def buildNormFactorSectionMass(self):
      """Write the NormFactor section for mass"""
      vals = {
         "Nominal": "91.1876",
         "Min": "90",
         "Max": "92",
         "Samples": "none"
            }
      self.sections.append(ConfigSection("NormFactor", "\"mz\"", vals))
   
    def buildNormFactorSectionWidth(self):
      vals = {
         "Nominal": "2.5",
         "Min": 2.49,
         "Max": 2.51,
         "Samples": "none"
        }
      self.sections.append(ConfigSection("NormFactor", "\"wz\"", vals))

   
    def buildNormFactorSectionXsec(self, samples):
      """Write the NormFactor section for cross section"""
      samplestr = ""
      for s in samples[:-1]:
         samplestr = samplestr + s + ","
      samplestr = samplestr + samples[-1]
      vals = {
         "Nominal": "1.",
         "Min": "0.9",
         "Max": "1.9",
         "Samples": samplestr
            }
      self.sections.append(ConfigSection("NormFactor", "\"SigXsecOverSM\"", vals))

    def addGenericSection(self, sectiontype, sectionname, **kwargs):
      """
      Add generic section.
      
      Mandatory arguments:
      - sectiontype: e.g. Job, Fit, Sample, NormFactor, Region, ...
      - sectionname: the name of the section, which will appear just after sectiontype

      Keyword generic arguments:
      The function will parse all additional arguments.

      Example
      cf.addGenericSection("NormFactor", "\"SigXsecOverSM\"", Nominal=1., Min=0.5, Max=1.5, Samples="zmumu")
      """
      self.sections.append(ConfigSection(sectiontype, sectionname, kwargs))

    def dump(self, filename):
      """Dump configfile to filename"""
      with open(filename, 'w') as f:
         print("Printing to "+filename+"...")
         for cs in self.sections:
            cs.dump(f)
         print("Done!")

    def addBkg(self, name, bkgfilename,**kwargs):
        tf = TFile(bkgfilename)
        #histnom = tf.Get(self.histname)
        #histnom = tf.Get(kwargs.get("HistoName")
        histnom = tf.Get(self.histnames.get(kwargs["HistoName"]))
        #histnom = tf.Get(self.histname.get("HistoName")
        if histnom:  # Check if the histogram was found
           if histnom.Integral() > 0:  # only proceed if there are some events...
              HistoFile = kwargs["HistoFile"]
              tfnom = TFile(self.outdir_inputs + '/' + HistoFile + '.root', "RECREATE")
              for d, l in self.lumi.items():
                  histnomtmp = histnom.Clone(d)
                  histnomtmp.Write()
              tfnom.Close()
              self.addGenericSection("Sample", "\"" + name + "\"",**kwargs)
              return True
           else:
              print("No events in %s: skipping" % bkgfilename)
              return False
        else:
            print(f"Histogram '{kwargs['HistoName']}' not found in {bkgfilename}.")
            return False
