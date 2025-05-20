import ROOT as r

class MCsample:
   def __init__(self, dataset_number, physics_short, crossSection, genFiltEff, kFactor, relUncert, generator_name):
      self.dataset_number = dataset_number
      self.physics_short = physics_short
      self.crossSection = crossSection
      self.genFiltEff = genFiltEff
      self.kFactor = kFactor
      self.relUncert = relUncert
      self.generator_name = generator_name

class MCNorm:
   def __init__(self, xsecfile="../Scripts/PMGxsecDB_mc16.txt"):
      self.data = []
      with open(xsecfile) as f:
         lines = f.readlines()
         for l in lines:
            fields = l.split('\t')
            fields = [f.strip() for f in fields if len(f)>0]
            if len(fields) != 7:
               continue
            self.data.append(MCsample(int(fields[0]),fields[1],float(fields[2]),float(fields[3]),float(fields[4]),float(fields[5]),fields[6]))



   def findsample(self, filename):
      for sample in self.data:
         if "."+str(sample.dataset_number)+"." in filename or sample.physics_short in filename:
            return sample
      return None

   def normfactor(self, f, lumi):
      if type(f)==str:
         filename = f
         tf = r.TFile.Open(filename)
      else:
         filename = f.GetName()
         tf = f
      s = self.findsample(filename)
      if s==None:
         print("Warning, could not find sample "+filename)
         return 1.
      genhist = tf.Get("TruthSelection/truthm_cut0")
      if not genhist:
         print("Warning, could not find truth histo in "+filename)
         return 1.
      sumweights = genhist.Integral(-1,genhist.GetNbinsX()+2)
      target = lumi*s.crossSection*s.kFactor*s.genFiltEff
      print("norm for "+s.physics_short+" (%d): %.2f*%.2f*%.2f*%.2f/%d=%.3f" % (s.dataset_number, lumi, s.crossSection,s.kFactor,s.genFiltEff,sumweights,target/sumweights))
      return target/sumweights
