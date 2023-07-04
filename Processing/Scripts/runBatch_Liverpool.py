#! /usr/bin/env python

import os, commands, sys, getopt, math, glob
        
def main():
    try:
        opts, args = getopt.getopt(sys.argv[1:], "l:j:th",\
                                   ["last=", "jobname=", "tarsetup", "help"])
        
    except getopt.GetoptError:
        print "Option parsing error. Try '" + sys.argv[0] + " -h' for usage."
        sys.exit(2)

    last        = -1
    jobname     = "zcheck_v2"
    baseconfigs = [
        #"SigmaWanalysis/wminusenuanalysis",
        # "SigmaWanalysis/wplusenuanalysis",
        # "SigmaWanalysis/wminusmunuanalysis",
        # "SigmaWanalysis/wplusmunuanalysis",
        "SigmaZanalysis/zeeanalysis",
        #"SigmaZanalysis/zmumuanalysis"
    ]

    systematics = [""] # nominal
    # add more sys
    #systematics += ["\nRECOILCALIB_SYSVAR : %s\nRECOILCALIB_SYSBIN : %i\n" %(a,b) for a in ["SET_UP", "FOO_DOWN"] for b in range(1,5)]
    #systematics += ["\nECALIB_SYSVAR : %s\nECALIB_SYSBIN : %i\n" %(a,b) for a in ["SCALE", "RESOL"] for b in range(1,5)]

    tarsetup   = not True

    queue     = "compute"
    #queue     = "desktop"

    for opt, val in opts:
        if opt in ("-l", "--last"):
            last = int(val)
        if opt in ("-j", "--jobname"):
            jobname = val
        if opt in ("-t", "--tarsetup"):
            tarsetup = not tarsetup
        if opt in ("-h", "--help"):
            pass

    # general path
    samplewildcard = "liverpool/April2019/"

    # specify wildcard for samples to be processed
    #samplewildcard += "data*2018*"
    #samplewildcard += "data*"
    #samplewildcard += "*5TeV*"
    samplewildcard += "*361106*"

    binary    = "HistMaker"
    print "*"*40
    print "Running binary %s with label %s" % (binary, jobname)
    print "*"*40

    fulloutdir = os.getenv("HOME")+"/HistMaker/Processing/run/farmjobs/%s" % jobname
    try:
        os.mkdir(fulloutdir)
    except Exception, e:
        print "direcory %s exsists... using it!" % (fulloutdir)
        pass

    if tarsetup:
        print "Tarring and storing program files..."
        rc, out = commands.getstatusoutput("cd ../../..; "\
                                           "tar cfvz %s/pack.tar.gz "\
                                           "HistMaker/setup.sh "\
                                           "HistMaker/Processing/bin "\
                                           "HistMaker/Processing/lib "\
                                           "HistMaker/Processing/Config "\
                                           "HistMaker/Processing/Utils/list_data.txt "\
                                           "HistMaker/Processing/Inputs "\
                                           "; cd -"\
                                           % (fulloutdir))
        #print out

    allconfsyst = []
    for c in baseconfigs:
        isys = 0
        for s in systematics:
            allconfsyst.append([c,s,isys])
            isys += 1
    print allconfsyst

    for sample in glob.glob("../Inputs/"+samplewildcard):
        samplebase = sample.split("/")[-1]

        for confsyst in allconfsyst:
            config = confsyst[0]
            syst = confsyst[1]
            isyst = confsyst[2]
            
            # currently have to help HistMaker to figure out data/MC/sqrt(s)!
            if sample.find("data") >= 0 and sample.find("5TeV") >= 0:
                fullconf = config+"_DATA_5TeV.config"
            elif sample.find("data") >= 0 and sample.find("13TeV") >= 0:
                fullconf = config+"_DATA_13TeV.config"
            elif sample.find("mc16_5TeV") >= 0:
                fullconf = config+"_MC_5TeV.config"
            elif sample.find("mc16_13TeV") >= 0:
                fullconf = config+"_MC_13TeV.config"
            print "Sample %s, config %s"\
                % (sample, fullconf)
        
            outlabel = (samplebase+"_"+config).replace('.txt','').replace('/','_')
            if (isyst > 0): outlabel += "_syst"+str(isyst)
            rootoutput = '%s/%s.root' % (fulloutdir, outlabel)
            logoutput = '%s/%s' % (fulloutdir, outlabel)

            scriptname = '%s/%s_script' % (fulloutdir, outlabel)
            script = open(scriptname, 'w')
            script.write( \
        """\
#!/bin/bash
#SBATCH -p %s
#SBATCH -N 1
#SBATCH -c 1
#SBATCH -J %s
#SBATCH -t 24:00:00
#SBATCH -o %s.out
#SBATCH -e %s.err
echo \"----  Starting SLURM job at `date` on `hostname`  -----\"
mkdir -p ${HEPTMP}/${SLURM_JOB_NAME}_${SLURM_JOBID}
cd ${HEPTMP}/${SLURM_JOB_NAME}_${SLURM_JOBID}
pwd
tar xfvz %s/pack.tar.gz
cd HistMaker
source setup.sh
cd Processing
mkdir run
cd run
# in-place replacement of calibpath - should not be needed
# find ../Config -type f -print0 | xargs -0 sed -i -e "s/eos\/atlas\/atlascerngroupdisk\/phys-sm\/LowMu2017WZ/hepstore\/hlyons/"
echo "%s" >> ../Config/%s
HistMaker --config ../Config/%s --inputs %s --outfile %s --last %i
# full clean
cd ${HEPTMP} && rm -fr ${SLURM_JOB_NAME}_${SLURM_JOBID}
echo \"----  Finished SLURM job at `date` -----\"
        """ % (queue,\
               outlabel, \
               logoutput, \
               logoutput, \
               fulloutdir, \
               syst, fullconf,\
               fullconf, sample, rootoutput, last\
               ) \
            )
            script.close()

            rc, out = commands.getstatusoutput("sbatch %s" % scriptname)
            print out


if __name__ == '__main__':
    main()
