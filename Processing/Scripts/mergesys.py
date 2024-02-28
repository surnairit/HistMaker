import ROOT
import numpy as np
import re
import sys
import glob

print "WORK IN PROGRESS, NO NOT USE!"
exit(1)

# specify regular expression to match distributions to save
histfilter = re.compile('WpT_.*')

# limit systematics to be written out
# drop "down"-variations?
# sysfilter = re.compile('.*Sys_up.*')
# artificial limit of huge muon sys list?
# sysfilter = re.compile('.*_[0-9][0-9]Bin')
# just get all systematics in
sysfilter = re.compile('.*')

# directory of input ROOT files
basedirectory = '/tmp/jkretz/ptwminusenu/'
if len(sys.argv) > 1:
    basedirectory = sys.argv[1]

# output file
outfilename = 'mergetest.root'
if len(sys.argv) > 2:
    outfilename = sys.argv[2]

# for now hard-coded, make configurable later
process = "WminusenuEvent"
sqrts = "5TeV"

# map of MC samples considered signal or background
# can later be read from file
signalsamples = {}
signalsamples["WminusenuEvent"] = re.compile('Wminenu|361103')

filemap = {}
# filemap["data"] = ["Data", False,\
#                    [process+"_passReco",\
#                     process+"_passReco_WeightVariations"]]
filemap["signalmc"] = ["Signal", True,
                       [process+"_passReco",\
                        #process+"_passReco_WeightVariations"






                    ]]
filemap["signalmc_Truth"] = ["Signal", True, ["TruthSelection"]]

filemap["signalmc_failReco_passTruth"] \
    = ["Signal", True, [process+"_failReco_passTruth"]]

filemap["signalmc_passReco_failTruth"]\
    = ["Signal", False, [process+"_passReco_failTruth"]]

filemap["background"] = ["BG", False, [process + "_passReco"]]

filemap["ElIdSys"] = ["_SFid", True, [process + "_passReco_WeightVariations"]]

filemap["ElIdReco"] = ["_SFreco", True, [process + "_passReco_WeightVariations"]]

# open output file
outfile = ROOT.TFile(outfilename, "RECREATE")
sysmap = {}

# loop over directories
for directory in os.listdir(basedirectory):
    fulldir = os.path.join(basedirectory, directory)

    # for safety skip files that are not directories
    if not os.path.isdir(fulldir): continue

    # look at all files
    for infile in os.listdir(fulldir):

        # skip the unmerged files, if any
        if re.search("_[0-9]+\.root", infile) != None: continue

        # select only one sqrt(s)
        if re.search(sqrts, infile) != None: continue

        # now figure out, what sort of sample we have here

        file = ROOT.TFile(infile)
        if not file.IsOpen():
            print 'Problem with file', infile
            continue

    processTruth = filemap[type][1]
    print infile, type, processTruth
    cut = ""

    for dirname in filemap[type][2]:

        dir = file.Get(dirname)
        if dir == None:
            print "Didn't find directory ", dirname, "exit."
            exit(1)

        isWeightVar = dirname.find("WeightVariations") >= 0

        # automatically determine (and later remove) the "final cut"
        if cut == "":
            cfdir = dir
            if isWeightVar:
                dirnamex = dirname.replace("_WeightVariations", "")
                print "Getting cutflow from dir", dirnamex
                cfdir = file.Get(dirnamex)
                if cfdir == None:
                    print "Didn't find directory ", dirname, "exit."
                    exit(1)

            histlist = [key.GetName() for key in cfdir.GetListOfKeys() \
                        if key.GetName().find("CutFlow")>0]
            if len(histlist) != 1:
                print "No or multiple cutflow histos found, exit."
                exit(1)
            cut = "_cut%i" % (cfdir.Get(histlist[0]).GetNbinsX() - 1)

        print dirname, isWeightVar, cut

        histlist = [key.GetName() for key in dir.GetListOfKeys() \
                    if histfilter.match(key.GetName())!=None\
                    and key.GetName().find(cut)>0]

        if not processTruth:
            histlist = [h for h in histlist if not 'Truth' in h]

        outfile.cd()

        if not isWeightVar:
            outfile.mkdir(type)
            outfile.cd(type)

        counter = 0
        hlen = len(histlist)
        for hist in histlist:
            counter += 1
            if (counter % 10 == 0): sys.stdout.write('%i/%i\r' % (counter, hlen))

            h = dir.Get(hist)
            hname = h.GetName().split(cut)[0]

            if not isWeightVar:
                h.SetNameTitle(hname, hname)
                h.Write()
                continue

            sysname = h.GetName().split(cut)[1].strip("_")
            if sysname.find("_") >= 0:
                basesysname = sysname.split("_", 1)[0]
                restsysname = sysname.split("_", 1)[1]
            else:
                num = re.findall(r'\d+', sysname)[0]
                basesysname = sysname.replace(num, "")
                restsysname = sysname
            if type == "data": basesysname = "data_" + basesysname
            #print sysname, basesysname, restsysname

            if not basesysname in sysmap:
                print infile, basesysname
                outfile.mkdir(basesysname)
                sysmap[basesysname] = 1

            outfile.cd(basesysname)
            h.SetNameTitle(hname + "_" + restsysname, hname + "_" + restsysname)
            h.Write()

    file.Close()

outfile.Close()

print
print sysmap
