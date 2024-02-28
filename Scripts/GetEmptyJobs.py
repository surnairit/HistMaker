import os, sys

submetter = ""
try:
    submetter = sys.argv[1]
except:
    print "Should provide absolute path of the submetter files"
    sys.exit()
    pass

if not os.path.isfile(submetter):
    print "Sorry but " + submetter + " is not a proper file"
    pass

outfd = os.path.dirname(submetter)
logfd = os.path.join(outfd, "log")
jobfd = os.path.join(outfd, "job")

EmptyOutputList = os.popen("grep \"entries: 0\" " + os.path.join(logfd, "*")).readlines()

jobnb = []
for job in EmptyOutputList:
    TheJobNb = os.path.basename(job.split()[0]).split(".")[0]
    if TheJobNb not in jobnb:
        jobnb.append(TheJobNb)
        pass
    pass

jobsub = []
for job in jobnb:
    read = os.popen("grep " + job + " " + submetter).readline()
    jobsub.append(read.split()[-1])
    pass

ds = []
for job in jobsub:
    thefile = open(job, "r")
    thelines = thefile.readlines()
    for line in thelines:
        split = line.split()
        if "-path" in split:
            ds.append(split[split.index("-path") + 1])
            pass
        pass
    pass

for dataset in ds:
    print dataset
