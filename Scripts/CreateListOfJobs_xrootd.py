import os, sys, glob, datetime, fileinput, random
from periodconf import periodMap
from MyMailer import sendmail
from GetList import JobSplitter
from ROOT import PyConfig

PyConfig.IgnoreCommandLineOptions = True

MaxRetry = 3


def DumpTheSubmetters():

    print "hi"

    ## Set few variable depending on the year/d3pdtag/lepton type
    lepton = "el"
    flagcmp = ""
    if "data" in dataset:  # and dflag=="WZ" or dflag=="WZ" :
        flagcmp = "_physics_Egamma"
    if chan == "Wmunu" or chan == "Zmumu" or chan == "JPsimumu":
        lepton = "mu"
        if flagcmp != "":
            flagcmp = "_physics_Muons"
            pass
        pass

    #print  ano
    datafile = ""
    mcfile = ""
    if "2011" in ano:
        if "1248" in dpdtag:
            datafile = "data11_7TeV"
            mcfile = "mc11_p1248"
            pass
        elif "1731" in dpdtag:
            datafile = "data11_7TeV"
            mcfile = "mc11_p1731"
            pass
        pass
    elif "2012" in ano:
        datafile = "data12_8TeV"
        mcfile = "mc12_p1248"
        pass

    ## Create the final flag by concatenate date and specific flag (define as TheTag in the other functions)
    day = os.popen("date +%d").read()[:2]
    month = os.popen("date +%m").read()[:2]
    year = os.popen("date +%Y").read()[:4]
    exactdate = datetime.date(int(year), int(month), int(day))
    strdate = exactdate.strftime("%d%m%Y")
    FinalFlag = strdate + flag

    ## Define all subpath wrt to outfd
    cmpopt = ""
    if "sps" in outfd:
        cmpopt = "-l sps=1"
        pass
    configfd = os.path.join(outfd, "config")
    logfd = os.path.join(outfd, "log")
    jobfd = os.path.join(outfd, "job")
    tuplefd = os.path.join(outfd, "tuple")
    thisconfigfd = os.path.join(configfd, FinalFlag)
    subfd = os.path.join(outfd, "sublist")
    ## Create Output Folder containing job, log, config and tuples
    if not os.path.isdir(outfd):
        os.mkdir(outfd)
        os.mkdir(configfd)  # Create folder that'll contains config files
        os.mkdir(thisconfigfd)  # Create folder that'll contain config file for this flag
        os.mkdir(jobfd)  # Create folder that'll contains job submetter files
        os.mkdir(logfd)  # Create folder that'll contains log files
        os.mkdir(tuplefd)  # Create folder that'll contains output tuple files
        if subjb != 1: os.mkdir(subfd)  # Create folder that'll contains sublist files
        pass
    else:
        if not os.path.isdir(configfd):
            os.mkdir(configfd)  # Create folder that'll contains config files
            os.mkdir(thisconfigfd)  # Create folder that'll contain config file for this flag
        elif not os.path.isdir(thisconfigfd):
            os.mkdir(thisconfigfd)  # Create folder that'll contain config file for this flag
        if not os.path.isdir(jobfd): os.mkdir(jobfd)  # Create folder that'll contains job submetter files
        if not os.path.isdir(logfd): os.mkdir(logfd)  # Create folder that'll contains log files
        if not os.path.isdir(tuplefd): os.mkdir(tuplefd)  # Create folder that'll contains output tuple files
        if not os.path.isdir(subfd) and subjb != 1: os.mkdir(subfd)  # Create folder that'll contains sublist files
        pass

    ## Copying the files in config
    neededfiles = []
    neededfiles.append(TheYamlFile)
    if not os.path.isfile(TheYamlFile):
        print " ERROR: Sorry but the yaml file has not been found (" + TheYamlFile + ")"
        sys.exit()
        pass

    ## Read the yaml file to get all needed files (histos, cuts, and so on...)
    readyaml = open(TheYamlFile, "r")
    for line in readyaml.readlines():
        if ".histos" in line or ".cuts" in line or ".dat" in line:
            File = line[:-1]
            ## Get the line with all files (in case of several histo file separated by comma)
            if ".histos" in line or ".cuts" in line: FileLine = File.split()[1]
            else: FileLine = File.split()[2]
            FileList = FileLine.split(",")
            AllFileList = [afile.replace("$WZDIR/", os.popen("echo $WZDIR/").read()[:-1]) for afile in FileList]
            for aFile in AllFileList:
                if aFile not in neededfiles:
                    neededfiles.append(aFile)
                    pass
                pass
            pass
        pass
    readyaml.close()

    for aFile in neededfiles:
        os.system("cp " + aFile + " " + thisconfigfd)
        pass

    TheUsedYamlFile = os.path.join(thisconfigfd, os.path.basename(TheYamlFile))
    ## Modify the yaml file so that it is the one used (to be able to run several babysitter at the same time)
    for aLine in fileinput.input(TheUsedYamlFile, inplace=1):
        aline = aLine[:-1]
        printed = False
        if "$WZDIR/" in aline and "outfile" not in aline:  #and not printed :
            oldpath = ""
            for apart in aline.split():
                if "$WZDIR/" in apart and "," not in apart:
                    oldpath += apart.replace("[", "").replace("]", "").replace("\"", "")  #.replace(",","")
                    print aline.replace(oldpath, os.path.join(thisconfigfd, os.path.basename(oldpath)))
                    pass
                elif "$WZDIR/" in apart and "," in apart:
                    complete = ""
                    for onefile in apart.split(","):
                        if "$WZDIR" in onefile:
                            complete += onefile.replace(
                                os.path.dirname(onefile).replace("[", "").replace("]", "").replace("\"", ""), thisconfigfd)
                        else:
                            complete += onefile
                        if apart.split(",").index(onefile) != len(apart.split(",")) - 1: complete += ","
                        pass
                    print aline.replace(apart, complete)
                    pass
                pass
            printed = True
            pass
        elif "$WZDIR/" in aline and "outfile" in aline:  #and not printed :
            oldpath = ""
            for apart in aline.split():
                if "$WZDIR/" in apart: oldpath += apart.replace("[", "").replace("]", "").replace("\"", "").replace(",", "")
                pass
            print aline.replace(oldpath, os.path.join("", os.path.basename(oldpath)))
            printed = True
            pass
        elif not printed:
            print aline
            pass
        pass

    FilesToBeRead = []
    b_list = "false"  ##boolean for list

    if mylist != "NO":
        MyList = mylist.split(",")
        for alist in MyList:
            if os.path.isfile(os.path.join(lpath, alist)):
                FilesToBeRead.append(os.path.join(lpath, alist))
                pass
            else:
                print " ERROR: problem with unexisting precised files " + os.path.join(lpath, alist)
                sys.exit()
                pass
            pass
        pass
    else:  ## Not mylist option
        arefiles = "yes"
        thedatafile = os.path.join(lpath, datafile + flagcmp + "_NTUP_SM" + dflag + "_" + dpdtag + ".list")
        if "data" in dataset and os.path.isfile(thedatafile):
            FilesToBeRead.append(thedatafile)
            pass
        elif "data" in dataset and not (os.path.isfile(thedatafile)):
            print " ERROR: problem with unexisting data files " + thedatafile
            sys.exit()
            pass

        if "mc" in dataset:
            if mctype == "all":
                for mcsample in mctypePoss[:-1]:
                    if os.path.isfile(os.path.join(lpath, mcfile + "_" + lepton + "_NTUP_SM" + mcflag + "_" + mcsample + ".list")):
                        FilesToBeRead.append(os.path.join(lpath, mcfile + "_" + lepton + "_NTUP_SM" + mcflag + "_" + mcsample + ".list"))
                        pass
                    else:
                        print " ERROR: " + os.path.join(
                            lpath, mcfile + "_" + lepton + "_NTUP_SM" + mcflag + "_" + mcsample + ".list") + " not found"
                        sys.exit()
                        pass
                    pass
                pass
            else:
                themcfile = os.path.join(lpath, mcfile + "_" + lepton + "_NTUP_SM" + mcflag + "_" + mctype + ".list")
                if mctype == "powheg_d" and lepton == "el": themcfile = os.path.join(lpath, "mc11_p1486_el_NTUP_SMLIGHT_powheg_d.list")
                if os.path.isfile(themcfile):
                    themc = open(themcfile, "r")
                    for TheLines in themc.readlines():
                        FilesToBeRead.append(os.path.join(lpath, TheLines[:-1]))
                        pass
                    themc.close()
                    pass
                else:
                    print " ERROR: " + themcfile + " not found"
                    sys.exit()
                    pass
                pass

            topfile = os.path.join(lpath, mcfile + "_" + lepton + "_topdibosonsjets_NTUP_SM" + mcflag + ".list")
            if os.path.isfile(topfile):
                thetop = open(topfile, "r")
                for TheLines in thetop.readlines():
                    FilesToBeRead.append(os.path.join(lpath, TheLines[:-1]))
                    pass
                thetop.close()
                pass
            else:
                print "^[[31mWARNING: topdibosonjets file is not found : " + topfile + "^[[0m"
                pass
            pass
        pass

    #File that will contains submission command
    TheSubmetterFile = os.path.join(outfd, chan + "_" + dataset + "_SM" + dflag + "-" + mcflag + "_" + FinalFlag + ".sh")
    thesub = open(TheSubmetterFile, "w")
    #File that will contains list of output tuples name remove one by one when they're done
    TheListFile = os.path.join(outfd, chan + "_" + dataset + "_SM" + dflag + "-" + mcflag + "_" + FinalFlag + "_remaininglist.txt")
    thelist = open(TheListFile, "w")

    #b_list="false" ##boolean for list
    if subjb != 1:
        if lepton == "el":
            ListToBeSubListed = [
                "data",
                "105200",
                "147418",
                "107650",
                "107651",
                "107652",
                "107653",
                "107654",
                "107655",
                "106087",
                "108303",
                "106046",
                "147806",
                "147406",
                "ExactlyOne",
                "listmc12NS",
                "129680",
                "129685"  ##Zee
                "107680",
                "107681",
                "107682",
                "107683",
                "107684",
                "107685",
                "106080",
                "106081",
                "108297",
                "108300",
                "106043",
                "147800",
                "147803",
                "147400",
                "147403",
                "147412",
                "147415",  ##Wenu...; Add Wtauntu for template processing
                "147491",
                "147494",
                "147497",
                "101010"
            ]
            pass
        else:
            ListToBeSubListed = [
                "data",
                "108599",
                "208205",
                "147412",
                "147415",
                "147418",
                "105200",
                "108304",
                "106088",
                "106047",
                "107660",
                "107661",
                "107662",
                "107663",
                "107664",
                "107665",
                "147406",
                "147407",  ##Zmumu
                "106083",
                "106084",
                "108298",
                "108301",
                "107690",
                "107691",
                "107692",
                "107693",
                "107694",
                "107695",
                "106044",
                "147801",
                "147401",
                "147404",  ##Wmunu
                "147491",
                "147494",
                "147497",
                "101010"
            ]
            pass

        ToBeRemoved = []
        for aline in FilesToBeRead:
            for MainOrData in ListToBeSubListed:

                ##print aline, MainOrData, ListToBeSubListed

                if MainOrData in aline:
                    if (MainOrData == "147412"):
                        JobSplitter(aline, subfd, 5, FinalFlag, lpath)
                    elif (MainOrData == "147415"):
                        JobSplitter(aline, subfd, 5, FinalFlag, lpath)
                    elif (MainOrData == "147418"):
                        JobSplitter(aline, subfd, 5, FinalFlag, lpath)
                    elif (MainOrData == "105200"):
                        JobSplitter(aline, subfd, 5, FinalFlag, lpath)
                    else:
                        JobSplitter(aline, subfd, subjb, FinalFlag, lpath)
                    ToBeRemoved.append(aline)
                    pass
                pass
            pass
        TestList = glob.glob(os.path.join(subfd, "*" + FinalFlag + "_" + "SubJob*.list"))
        for afile in ToBeRemoved:
            FilesToBeRead.remove(afile)
        FilesToBeRead += TestList  #[ ]for afile in os.path.join(subfd,"AllList.list") ]
        pass

    jobnb = 0
    for File in FilesToBeRead:

        thefile = open(File)
        if "sps" in thefile.readlines()[0]:
            if "-l sps=1" not in cmpopt:
                cmpopt += " -l sps=1"
                pass
            pass

        thefile.close()
        TheTid = File
        Tid = os.path.basename(File.replace(".list", ""))
        if "SubJob" in Tid: Tid = Tid.replace(FinalFlag + "_SubJob", "SubJob")
        TidSubmetter = os.path.join(jobfd, chan + "_" + dataset + "_SM" + dflag + "-" + mcflag + "_" + FinalFlag + "_" + Tid + ".sh")
        tidsub = open(TidSubmetter, "w")
        tidsub.write("#! /usr/local/bin/zsh -l\n\n")
        tidsub.write(
            os.path.join(code, "bin/main") + " -path " + TheTid + " -yaml " + TheUsedYamlFile + " -tree " + tree + " -list true  \n")
        for afile in files:
            OutName = Tid + "_" + FinalFlag + "_" + afile.split(".")[0] + ".root"  ## output root name
            tidsub.write("  mv " + afile + " " + os.path.join(tuplefd, OutName) + "\n")
            pass
        tidsub.close()
        jobname = chan + "_" + dataset + "_SM" + dflag + "-" + mcflag + "_" + FinalFlag + "_" + str(jobnb)
        os.chmod(TidSubmetter, 0755)
        thelist.write(jobname + "  " + os.path.join(tuplefd, OutName) + "\n")
        thesub.write("qsub -P P_atlas -l ct=" + ctlim + " -l vmem=" + vmem + "M -l fsize=4096M -l xrootd=1 " + cmpopt + " -e " + logfd +
                     "  -o " + logfd + " -N " + jobname + " " + TidSubmetter + "\n")
        jobnb += 1
        pass

    thelist.close()
    thesub.close()
    os.chmod(TheSubmetterFile, 0755)
    print " KEYSandTAG: " + TheSubmetterFile + " " + FinalFlag + " is the file to be used."
    pass


## Check the config before redo the jobs (if needed/asked)
def CheckTheConfigFiles():
    ## Looking for specific tag.
    TheTag = ""
    outfd = os.path.dirname(check)
    taglist = os.path.basename(check).split(".")[0].split("_")
    for part in taglist:
        if part.isdigit():
            TheTag = "_".join(taglist[taglist.index(part):])
            pass
        pass

    ## Get the list of job submetters in job with this tag
    JobSubmetters = glob.glob(os.path.join(os.path.dirname(check), "job/*" + TheTag + "*.sh"))
    TheSubmetter = open(check, "r")
    thejobs = TheSubmetter.readlines()

    ## Get the Yaml file from the first job submetters
    onejob = open(JobSubmetters[0], "r")
    UsedYamlFile = ""
    parsesub = onejob.read().split()
    if "-yaml" in parsesub:
        UsedYamlFile = parsesub[parsesub.index("-yaml") + 1]
        pass
    onejob.close()
    if UsedYamlFile == "":
        print "INFO: The original Yaml files is not found"
        sys.exit()

    print " TAG: " + TheTag

    pass


## Check if the jobs are or have been running well
def CheckTheTuples():

    ## Read the submetter script.
    TheSubmetter = open(check, "r")
    sublines = TheSubmetter.readlines()
    ## Get remaining and retried files names
    RemainFile = check.replace(".sh", "_remaininglist.txt")
    RetriedFile = check.replace(".sh", "_retriedlist.txt")

    ## If there's no remaining file stop and complain about it
    if not os.path.isfile(RemainFile):
        sendmail(check, "ERROR", "No monitoring file found (looking for " + RemainFile + ")")
        print " ERROR: No monitoring file found (looking for " + RemainFile + ")"
        pass

    ## Open remaining file
    Remain = open(RemainFile, "r")
    TheRemainingLines = Remain.readlines()
    ## Get job Name
    BaseName = "_".join(TheRemainingLines[0].split()[0].split("_")[:-1]) + "_"
    ## Get List of jobs running/queueing
    RunningJobs = os.popen("qstat -r | awk '/" + BaseName + "/{print $3 }'").read().split()

    tuplefd = os.path.join(os.path.dirname(check), "tuple")
    outputfiles = glob.glob(tuplefd + "/*.root")

    JobsDone = []  ## List of jobs finished
    ToBeRetried = []  ## List of jobs to retry
    OverRetried = []  ## List of jobs that have been retried more than XX times

    AllOutputFiles = glob.glob(os.path.join(tuplefd, "*.root"))
    ## Loop over all remaining jobs
    for remainjob in TheRemainingLines:
        Remainjob = remainjob[:-1]
        if Remainjob.split()[0] not in RunningJobs:
            if Remainjob.split()[1] not in AllOutputFiles:
                print "job " + Remainjob.split()[0] + " has no output " + Remainjob.split()[1]
                ReSubProcedure(sublines, Remainjob, RetriedFile, ToBeRetried, OverRetried)
                pass
            else:
                if CheckNumbersOfEvents(Remainjob.split()[1]):  ## Job has runned over the correct number of events
                    JobsDone.append(Remainjob.split()[0])
                    pass
                else:
                    ReSubProcedure(sublines, Remainjob, RetriedFile, ToBeRetried, OverRetried)
                    pass
                pass
            pass
        pass

    ##Remove line in remaining file for finished jobs
    for job in JobsDone:
        os.popen("sed -i '/" + os.path.basename(job) + " /d' " + RemainFile)
        pass

    ##Retried job
    for job in ToBeRetried:
        os.system(job[1])
        #print job[1]
        Retry = open(RetriedFile, "a")
        Retry.write(job[0] + "\n")
        Retry.close()
        pass

    RemainingFiles = os.popen("cat " + RemainFile + " | wc -l").readline()[:-1]
    print " REMAINING: " + RemainingFiles

    ERRORMessage = ""
    if len(OverRetried) != 0: ERRORMessage += " ERROR: jobs already retried twice. List =  "
    for job in OverRetried:
        ERRORMessage += job + "  "
        pass

    print ERRORMessage
    if len(OverRetried) != 0:
        sendmail(check, ERRORMessage.split(":")[0], ERRORMessage.split(":")[1])
        sys.exit()
        pass

    pass


def CheckNumbersOfEvents(FileName):

    return True


def ReSubProcedure(sublines, Remainjob, RetriedFile, ToBeRetried, OverRetried):

    ## Loop over submetter lines to get the command line corresponding to this job
    for submit in sublines:
        if Remainjob.split()[0] in submit.split():
            if os.path.isfile(RetriedFile):  ## check that RetriedFile exists and then read it
                Retry = open(RetriedFile, "r")
                retrylines = Retry.readlines()
                jobalreadyretried = 0  ## count how many times this job has been retried
                for retryline in retrylines:
                    if Remainjob.split()[0] in retryline.split():
                        jobalreadyretried += 1
                        pass
                    pass
                if jobalreadyretried < MaxRetry:  ## retry only if not retried more than MaxRetry
                    ToBeRetried.append([Remainjob.split()[0], submit])
                    pass
                else:
                    OverRetried.append(Remainjob.split()[0])
                    pass
                Retry.close()
                pass
            else:
                ToBeRetried.append([Remainjob.split()[0], submit])
                pass
            pass
        pass
    pass


def CheckList(files):
    C = []
    for j in range(len(files) - 1, 0, -1):
        afile = files[j]
        newlist = [Afile for Afile in files[:files.index(afile)]]
        for file2 in newlist:
            if file2 in afile:
                C.append([files.index(afile), files.index(file2)])
                pass
            pass
        pass

    for c in C:
        files[c[0]], files[c[1]] = files[c[1]], files[c[0]]
        pass
    return


def ConcatenateRuns(TuplePath=""):

    SendTheMail = False
    if (TuplePath == ""):
        SendTheMail = True
        TuplePath = os.path.join(outfd, "tuple")
        pass

    Duplicatefd = os.path.join(TuplePath, "OriginalFiles")

    ERRORMessage = ""

    ## Dealing with MC samples
    RunNumbers = []
    RunAlreadyFound = []  #list of run that has several tid
    FileNames = []
    AllTheFiles = glob.glob(os.path.join(TuplePath, "mc*" + finalflag + "*.root"))
    if AllTheFiles == []: AllTheFiles = glob.glob(os.path.join(TuplePath, "group*" + finalflag + "*.root"))
    for thefile in AllTheFiles:
        afilename = "_".join(
            thefile.split("_")[len(thefile.split("_")) - 1 - thefile.split("_")[::-1].index(finalflag.split("_")[-1]) + 1:])
        #afilename="_".join(thefile.split("_")[ thefile.split("_").index(finalflag.split("_")[-1])+1 :])
        if afilename not in FileNames: FileNames.append(afilename)
        for part in os.path.basename(thefile).split("."):
            if part.isdigit():
                if part not in RunNumbers:
                    RunNumbers.append(part)
                elif part not in RunAlreadyFound:
                    RunAlreadyFound.append(part)
                    break
                pass
            pass
        pass

    print RunNumbers
    print RunAlreadyFound
    print FileNames
    CheckList(FileNames)

    if not os.path.isdir(Duplicatefd):
        os.mkdir(Duplicatefd)
        pass

    for RunD in RunAlreadyFound:
        for afilename in FileNames:
            filenb = 0
            concatfile = open("InputForMerger.list", "w")
            mvcmd = "mv "
            AllTheFiles = glob.glob(os.path.join(TuplePath, "mc*" + str(RunD) + "*" + finalflag + "*" + afilename))
            if AllTheFiles == []: AllTheFiles = glob.glob(os.path.join(TuplePath, "group*" + str(RunD) + "*" + finalflag + "*" + afilename))
            for thefile in AllTheFiles:
                if filenb == 0:
                    concatfile.write(".".join(thefile.split(".")[:-2]) + "." + finalflag + "_Concat_" + afilename + "\n")
                    pass
                concatfile.write(thefile + "\n")
                mvcmd += " " + thefile
                filenb += 1
                pass

            mvcmd += "  " + Duplicatefd
            concatfile.close()
            os.system("root -l $WZDIR/Scripts/merger.C -q")
            #print mvcmd
            os.system(mvcmd + " > /dev/null")
            pass
        pass

    ##Data files list
    datalist = glob.glob(os.path.join(TuplePath, "data*" + finalflag + "*.root"))
    BeginName = "data11_7TeV."
    if len(datalist) != 0:
        if "data11" not in datalist[0] and "data12" in datalist[0]:
            BeginName = "data12_8TeV."
            pass
        pass

    if percon == "true":
        #Dealing with data samples
        RunFound = {}  # dictionnary of periods with many runs

        #create an empty list for every periods to store tuple and merge them at then end
        for period in periodMap:
            RunFound[period] = []
            pass

        ## looping over files
        FileNames = []
        for thefile in datalist:
            afilename = "_".join(thefile.split("_")[thefile.split("_").index(finalflag.split("_")[-1]) + 1:])
            if afilename not in FileNames: FileNames.append(afilename)
            for part in os.path.basename(thefile).split("."):
                if not part.isdigit():
                    continue
                for period in periodMap:
                    if part in periodMap[period]:
                        RunFound[period].append(thefile)
                        break
                    pass
                break
                pass
            pass

        CheckList(FileNames)

        #check that all files are used
        lenfound = 0
        for period in RunFound:
            lenfound += len(RunFound[period])
            pass

        ##    print "len datalist "+str(len(datalist))+"   and lenfound  "+str(lenfound)
        if len(datalist) != lenfound:
            ERRORMessage = "number of data files used in concatenation is not equal to the one in output folder (" + str(
                lenfound) + " vs " + str(len(datalist)) + ")"
            for period in RunFound:
                for thefile in RunFound[period]:
                    if thefile in datalist:
                        datalist.remove(thefile)
                        pass
                    pass
                pass
            for data in datalist:
                print os.path.basename(data).split(".")[1]
                sys.exit()
                pass
            pass

        for period in RunFound:
            for afilename in FileNames:
                filenb = 0
                concatfile = open("InputForMerger.list", "w")
                for Runs in RunFound[period]:
                    if filenb == 0:
                        concatfile.write(".".join(Runs.split(".")[:2]) + "." + period + "." + ".".join(Runs.split(".")[3:-2]) + "." +
                                         finalflag + "_Concat_" + afilename + "\n")
                        pass
                    concatfile.write(Runs + "\n")
                    mvcmd += " " + Runs
                    filenb += 1
                    pass
                mvcmd += "  " + Duplicatefd
                concatfile.close()
                os.system("root -l merger.C -q")
                #print mvcmd
                os.system(mvcmd + " > /dev/null")
                pass
            pass
        pass
    else:
        ##Data files list
        datalist = glob.glob(os.path.join(TuplePath, "data*" + finalflag + "*.root"))
        FileNames = []
        for thefile in datalist:
            afilename = "_".join(thefile.split("_")[thefile.split("_").index(finalflag.split("_")[-1]) + 1:])
            if afilename not in FileNames: FileNames.append(afilename)
            pass
        print FileNames
        CheckList(FileNames)
        print FileNames
        for afilename in FileNames:
            concatfile = open("InputForMerger.list", "w")
            mvcmd = "mv "
            filenb = 0
            datalist = glob.glob(os.path.join(TuplePath, "data*" + finalflag + "*" + afilename))
            for datafile in datalist:
                if filenb == 0:
                    concatfile.write(os.path.join(TuplePath, BeginName + finalflag + "_Concat_" + afilename) + "\n")
                    pass
                concatfile.write(datafile + "\n")
                mvcmd += " " + datafile
                filenb += 1
                pass

            mvcmd += "  " + Duplicatefd
            concatfile.close()
            os.system("root -l merger.C -q")
            #print mvcmd
            os.system(mvcmd + " > /dev/null")
            pass
        pass

    if len(ERRORMessage) != 0:
        print ERRORMessage
        if SendTheMail:
            sendmail(TuplePath, ERRORMessage.split(":")[0], ERRORMessage.split(":")[1])
            pass
        pass
    else:
        if SendTheMail:
            sendmail(TuplePath, "OK", "Everything should be concatenated and available")
            pass
        pass

    if os.path.isfile("InputForMerger.list"): os.system("rm InputForMerger.list")

    pass


def DumpHelperLines():
    print """       File to create one-by-one batch job for a precise configuration. Here is the list of options
          --ano : year of datset&mc (possibilities are 2011,2012) default = """ + ano + """]^[[0m
          --dpdtag : dpd tag used (possibilities are p833 (only for 2011), p1035 (only for mc11 WZ), p1248 ) default = """ + dpdtag + """]^[[0m
          --chan :  Channel to be studied (possibilities are Wenu, Zee, Wmunu, Zmumu, JPsimumu, JPsiee). It defines the Yaml file used. [1m[default = """ + chan + """][0m
          --dataflag : Kind of files to be read for data (possibilities are WMUNU, WENU, ZEE, ZMUMU, DYEE, DYMUMU)[1m[default = """ + dflag + """][0m
          --mcflag : Kind of files to be read for mc (possibilities are WENU, WZ)[1m[default = """ + mcflag + """][0m
          --listpath : Path where to find the list [1m[default = """ + lpath + """][0m
          --dataset : Datasets to be used (possibilities are data, mc, datamc) [1m[default = """ + dataset + """][0m
          --mctype : Generator to be used for Monte Carlo (possibilities are pythia, alpgen, mcatnlo, powheg or all) [1m[default = """ + mctype + """][0m
          --outfd : Folder where files will be stored (config, job, log and tuples) [1m[default = """ + outfd + """][0m
          --mylist : Run on your list, w/o generating from official set, this will omit top_diboson_jet etc...
          --arefiles : Says if your list is a list of files (e.g. on sps) or list of path (e.g. dcap path)
          --tree : Name of the tree to be passed to the command line  [1m[default = """ + tree + """][0m
          --code : Folder where the code is stored [1m[default = """ + code + """][0m
          --yaml : Yaml file used to configure jobs (defined as """ + os.path.join(code,
                                                                                   " +yaml") + """) [1m[default = """ + yaml + """][0m
          --flag : additional flag for files naming [1m[default = """ + flag + """][0m
          --files : Files to be copied from worker to output folder [1m[default = """ + " ".join(files) + """][0m
          --check : Check a job previously created/sent. always precise the absolute path of the submetter file
          --ctlim : Set the cputime limit in second per jobs [1m[default = """ + ctlim + """][0m
          --vmem : Set the memory limit in Mo per jobs [1m[default = """ + vmem + """][0m
          --subjb : Set the number of subjob per tid folder [1m[default = """ + str(subjb) + """][0m
          --percon : Concatenate data by period [1m[default = """ + str(percon) + """][0m

       Can be used standalonly on the CreateListOfJobs.py macro (or with Babysitter):
          --standconcat : Concatenate files in a precised folder different from the original one (Needed info: tuplepath and finalflag)

       To be used only by the Babysitter:
          --finalflag : flag (with date of creation) for files naming (should only be used by babysitter) [1m[default = """ + finalflag + """][0m
          --babysit : flag to check ouptut tuples and remove them from the remaining list if they're good
          --concatenate : flag to start concatenate output jobs, can be used standalony if path to ntuple is set
          --nosub : flag to avoid the BabySitterTest to submit the job (only the folders and files are created) """
    pass


ano = ""
anoPoss = ["2011", "2012"]
if "--ano" in sys.argv:
    ano = sys.argv[sys.argv.index("--ano") + 1]
    if ano not in anoPoss:
        print " ERROR: Unknow year " + ano + " is not in " + " ".join(anoPoss)
        sys.exit()
        pass
    pass

dpdtag = ""
dpdtagPoss = ["p833", "p1035", "p1248", "p1731"]
if "--dpdtag" in sys.argv:
    dpdtag = sys.argv[sys.argv.index("--dpdtag") + 1]
    if dpdtag not in dpdtagPoss:
        print " ERROR: Unknow D3PD tag " + dpdtag + " is not in " + " ".join(dpdtagPoss)
        sys.exit()
        pass
    pass

chan = ""
chanPoss = ["Wenu", "Zee", "Wmunu", "Zmumu", "JPsimumu", "JPsiee"]
if "--chan" in sys.argv:
    chan = sys.argv[sys.argv.index("--chan") + 1]
    if chan not in chanPoss:
        print " ERROR: Unknow channel flag. " + chan + " is not in " + " ".join(chanPoss)
        sys.exit()
        pass
    pass

flag = ""
if "--flag" in sys.argv:
    flag = sys.argv[sys.argv.index("--flag") + 1]
    pass

arefiles = ""
if "--arefiles" in sys.argv:
    arefiles = sys.argv[sys.argv.index("--arefiles") + 1]
    pass

percon = ""
if "--percon" in sys.argv:
    percon = sys.argv[sys.argv.index("--percon") + 1]
    pass

ctlim = ""
if "--ctlim" in sys.argv:
    ctlim = sys.argv[sys.argv.index("--ctlim") + 1]
    pass

vmem = ""
if "--vmem" in sys.argv:
    vmem = sys.argv[sys.argv.index("--vmem") + 1]
    pass

subjb = 1
if "--subjb" in sys.argv:
    subjb = int(sys.argv[sys.argv.index("--subjb") + 1])
    pass

tree = ""
if "--tree" in sys.argv:
    tree = sys.argv[sys.argv.index("--tree") + 1]
    pass

files = []
if "--files" in sys.argv:
    thefilestr = sys.argv[sys.argv.index("--files") + 1]
    files = thefilestr.split(',')
    pass

finalflag = ""
if "--finalflag" in sys.argv:
    finalflag = sys.argv[sys.argv.index("--finalflag") + 1]
    pass

dflag = ""
dflagPoss = ["WENU", "WZ", "ZEE", "ZMUMU", "DYEE", "DYMUMU", "WMUNU"]
if "--dataflag" in sys.argv:
    dflag = sys.argv[sys.argv.index("--dataflag") + 1]
    if dflag not in dflagPoss:
        print " ERROR: Unknow dataflag flag. " + dflag + " is not in " + " ".join(dflagPoss)
        sys.exit()
        pass
    pass

mcflag = ""
mcflagPoss = ["WENU", "WZ", "LIGHT"]
if "--mcflag" in sys.argv:
    mcflag = sys.argv[sys.argv.index("--mcflag") + 1]
    if mcflag not in mcflagPoss:
        print " ERROR: Unknow mcflag flag. " + mcflag + " is not in " + " ".join(mcflagPoss)
        sys.exit()
        pass
    pass

mctype = ""
mctypePoss = ["pythia", "alpgen", "mcatnlo", "powheg", "sherpa", "all",
              "powheg_d"]  ###Powheg_d is temporary to be deleted once all samples are there
if "--mctype" in sys.argv:
    mctype = sys.argv[sys.argv.index("--mctype") + 1]
    if mctype not in mctypePoss:
        print " ERROR: Unknow mctype flag. " + mctype + " is not in " + " ".join(mctypePoss)
        sys.exit()
        pass
    pass

lpath = ""
if "--listpath" in sys.argv:
    lpath = sys.argv[sys.argv.index("--listpath") + 1]
    if not os.path.isdir(lpath):
        print " ERROR: in listpath, " + lpath + " is not a folder "
        sys.exit()
        pass
    if len(glob.glob(os.path.join(lpath, "*.list"))) == 0 and len(glob.glob(os.path.join(lpath, "*.txt"))) == 0:
        print " ERROR: there are no list in this folder " + lpath
        sys.exit()
        pass
    pass

dataset = ""
datasetPoss = ["data", "mc", "datamc"]
if "--dataset" in sys.argv:
    dataset = sys.argv[sys.argv.index("--dataset") + 1]
    if dataset not in datasetPoss:
        print " ERROR: Unknow dataset flag. " + dataset + " is not in " + " ".join(datasetPoss)
        sys.exit()
        pass
    pass

outfd = ""
if "--outfd" in sys.argv:
    outfd = sys.argv[sys.argv.index("--outfd") + 1]
    if outfd[-1] == "/": outfd = outfd[:-1]
    if not os.path.isdir(outfd):
        if not os.path.isdir(os.path.dirname(outfd)):
            print " ERROR: Unknown outfd option. " + outfd + " is not a folder "
            sys.exit()
            pass
        else:
            print "INFO: " + os.path.basename(outfd) + " folder will be created in " + os.path.dirname(outfd)
            pass
        pass

code = ""
if "--code" in sys.argv:
    code = sys.argv[sys.argv.index("--code") + 1]
    if not os.path.isdir(code):
        if not os.path.isdir(os.path.dirname(code)):
            print " ERROR: in code. " + code + " is not a folder "
            sys.exit()
            pass
        elif not os.path.isfile(os.path.join(code, "bin/main")):
            print " ERROR: in code. " + os.path.join(code, "bin/main") + " does not exist"
            sys.exit()
            pass
        pass
    pass

yaml = ""
TheYamlFile = ""
if "--yaml" in sys.argv:
    yaml = sys.argv[sys.argv.index("--yaml") + 1]
    TheYamlFile = os.path.join(code, yaml)
    if not os.path.isfile(TheYamlFile):
        print " ERROR: in yaml option. " + TheYamlFile + " is not existing"
        sys.exit()
        pass
    pass

tuplepath = ""
if "--standconcat" in sys.argv:
    tuplepath = sys.argv[sys.argv.index("--standconcat") + 1]
    finalflag = sys.argv[sys.argv.index("--standconcat") + 2]
    ConcatenateRuns(TuplePath=tuplepath)
    sys.exit()
    pass

if "--concatenate" in sys.argv:
    check = sys.argv[sys.argv.index("--concatenate") + 1]
    ConcatenateRuns()
    sys.exit()
    pass

mylist = ""
mylist1 = ""
if "--mylist" in sys.argv:
    mylist = sys.argv[sys.argv.index("--mylist") + 1]
    if mylist != "NO":
        MyList = mylist.split(",")
        for alist in MyList:
            alist1 = os.path.join(lpath, alist)
            if not os.path.isfile(alist1):
                print " ERROR: in mylist option. " + alist1 + " is not existing"
                sys.exit()
                pass
            pass
    pass

check = ""
if "--check" in sys.argv:
    check = os.path.realpath(sys.argv[sys.argv.index("--check") + 1])
    CheckTheConfigFiles()
    #CheckTheTuples()
    sys.exit()
    pass

if "--babysit" in sys.argv:
    check = os.path.realpath(sys.argv[sys.argv.index("--babysit") + 1])
    finalflag = sys.argv[sys.argv.index("--babysit") + 2]
    CheckTheTuples()
    sys.exit()
    pass

if "-h" in sys.argv or "--help" in sys.argv:
    DumpHelperLines()
    sys.exit()
    pass

DumpTheSubmetters()
