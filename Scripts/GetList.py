import os, glob, sys


def JobSplitter(filename, outfd, nbjob, finalflag, lpath):

    Lines = open(filename).readlines()
    aline = Lines[0][:-1]
    BaseName = os.path.basename(filename).replace(".list", "")
    length = len(Lines)
    filepj = length / nbjob
    if length % nbjob != 0: filepj += 1
    i = 0
    outputfile = open(os.path.join(outfd, BaseName + "_" + finalflag + "_SubJob0.list"), "w")
    for aLine in Lines:
        if Lines.index(aLine) == (i + 1) * filepj:
            outputfile.close()
            i += 1
            outputfile = open(os.path.join(outfd, BaseName + "_" + finalflag + "_SubJob" + str(i) + ".list"), "w")
            pass
        outputfile.write(aLine[:-1].replace("dcap://ccdcapatlas.in2p3.fr/", "dcap://ccdcapatlas.in2p3.fr/") + "\n")
        pass
    outputfile.close()
    return
