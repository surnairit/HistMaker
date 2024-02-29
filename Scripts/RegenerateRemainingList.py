import os, sys

try:
    FileName = sys.argv[1]
except:
    print "Must give Submition name to be read"
    sys.exit(1)

jobfd = os.path.dirname(FileName)
OutPutFileName = FileName.replace(".sh", "_remaininglist.txt")
Lines = open(FileName, "r").readlines()
Outfile = open(OutPutFileName, "w")

for Line in Lines:
    aline = Line[:-1]
    asplitline = aline.split()
    jobID = ""
    jobfile = ""
    for part in asplitline:
        if part == "-N":
            jobID = asplitline[asplitline.index(part) + 1]
            jobfile = asplitline[asplitline.index(part) + 2]
            pass
        pass
    TheJob = open(jobfile, "r")
    joblines = TheJob.read()
    Outfile.write(jobID + "  " + joblines.split()[-1] + "\n")
    TheJob.close()
    pass

Outfile.close()
