import os, sys, glob

try:
    Check = sys.argv[1]
except:
    print "Give me submetter file"
    sys.exit(1)
    pass

check = os.path.abspath(Check)

## Read the submetter script.
TheSubmetter = open(check, "r")
sublines = TheSubmetter.readlines()
## Get remaining and retried files names
RemainFile = check.replace(".sh", "_remaininglist.txt")

## If there's no remaining file stop and complain about it
if not os.path.isfile(RemainFile):
    print "ERROR: No monitoring file found (looking for " + RemainFile + ")"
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

## Loop over all remaining jobs
for remainjob in TheRemainingLines:
    Remainjob = remainjob[:-1]
    if Remainjob.split()[0] not in RunningJobs:
        if Remainjob.split()[1] in glob.glob(tuplefd + "/*.root"):
            JobsDone.append(Remainjob.split()[0])
            pass
        pass
    pass

##Remove line in remaining file for finished jobs
for job in JobsDone:
    os.popen("sed -i '/" + os.path.basename(job) + " /d' " + RemainFile)
    pass

RemainingFiles = os.popen("cat " + RemainFile + " | wc -l").readline()[:-1]
print "REMAINING: " + RemainingFiles
