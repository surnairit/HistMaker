#!/bin/env python3

import argparse, os, subprocess, secrets

date = subprocess.check_output(['date', r'+%Y%m%d']).decode('utf-8').strip()
user = subprocess.check_output('whoami').decode('utf-8').strip()
output_default = os.getenv('HISTDIR') + '/histograms/v' + date + '_' + user
defaulttime = '0-08:00'
# current date and time
thedate = subprocess.run(["date", "+%Y%m%d_%H%M%S"], stdout=subprocess.PIPE).stdout.decode('utf-8')[:-1]
# unique string
thestring = secrets.token_hex(5)

# the default system depends on where we are
batch_default = "HTCondor"
if os.getenv('HMSITE') == "LYON":
    batch_default = "SLURM"

parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter)
args_genconfig = parser.add_argument_group("Job definition", "Arguments for defining the contents of the jobs")
args_genconfig.add_argument("-a",
                            "--analysis",
                            type=str,
                            default="pTWanalysis/ptwminusenu_DATA_5TeV.config",
                            help="config file (relative to $WZDIR/Config)",
                            required=True)
args_genconfig.add_argument("-s",
                            "--samples",
                            type=str,
                            default="nevt_signal_samples.txt",
                            help="TXT list file containing samples (need to provide the full path)",
                            nargs='+',
                            required=True)
args_genconfig.add_argument("-r", "--reconf", type=str, default="", help="reconf string to be passed to the executable")
args_genconfig.add_argument("-t", "--vartag", type=str, default="Nominal", help="Vartiation tag (typically Nominal or some systematics)")
args_genconfig.add_argument("-o", "--output", type=str, default=output_default, help="place where to write files")
args_genconfig.add_argument("-v", "--versiontag", type=str, default="", help="Version tag")
args_genconfig.add_argument("-n", "--nEvtPerJob", type=int, default=2500000, help="Number of events processed per job")
args_genconfig.add_argument("-l", "--eventfraction", type=float, default=1.0, help="Fraction of total events to be processed")
args_genconfig.add_argument("-f", "--outsuff", type=str, default="", help="Suffix to be added to output files")
args_genconfig.add_argument("-m", "--hmopts", type=str, default="", help="Additional arguments for HistMaker")
args_genconfig.add_argument("-c",
                            "--commandfile",
                            "--jobdb",
                            dest="jobdb",
                            type=str,
                            help="CSV used for job management",
                            default="job_db_" + thedate + "_" + thestring + ".csv")
args_launchconfig = parser.add_argument_group("Job submission", "Arguments related to job submission")
args_launchconfig.add_argument("-q", "--queue", type=str, default="testmatch", help="HTCondor queue")
args_launchconfig.add_argument("--flavour", type=str, default="", help='job flavour (if "huge", request 10 GB memory)')
args_launchconfig.add_argument("--jobtime", type=str, default=defaulttime, help="Requested job time")
args_launchconfig.add_argument("--memory", type=str, default="4GB", help="Requested memory")
args_launchconfig.add_argument("--nCPU", type=int, default=1, help="Requested number of CPUs per job")
args_launchconfig.add_argument("--maxretries", type=int, default=0, help="Automatic job resubmission")
args_launchconfig.add_argument("-d", "--dryrun", default=False, action='store_true', help="only create files, do not actually submit jobs")
args_launchconfig.add_argument("--batch", type=str, default=batch_default, help="Batch system")
args_launchconfig.add_argument(
    "--archive",
    type=str,
    default="latest",
    help="Re-use existing archive and all submission scripts therein. Special cases: \"latest\" to re-use the latest archive.")
args_launchconfig.add_argument("--script", type=str, default="", help="Use this script instead of trying to create a new one")
args = parser.parse_args()
print(args)

import sys, re
from tempfile import mkdtemp
from shutil import rmtree


def submit_job(cmd, batch_system):
    # Run the sbatch command
    cmdargs = cmd.split(' ')
    result = subprocess.run(cmdargs, capture_output=True, text=True)

    # Check if the command was successful
    if result.returncode != 0:
        print("Error submitting job:", result.stderr)
        return None

    # Extract the job ID from the output
    output = result.stdout.strip()
    if batch_system == 'SLURM':
        match = re.search(r'Submitted batch job (\d+)', output)
        if match:
            job_id = match.group(1)
            return job_id
        else:
            print("Job ID not found in output:", output)
            return None
    elif batch_system == 'HTCondor':
        match = re.search(r'submitted to cluster (\d+).', output)
        if match:
            job_id = match.group(1)
            return job_id
        else:
            print("Job ID not found in output:", output)
            return None
    else:
        print("ERROR unknown batch system: " + batch_system)
        return None


WZDIR = os.getenv('WZDIR')
if len(WZDIR) == 0:
    print("WZDIR not defined; please set up!")
    sys.exit(10)
hmpath = WZDIR + '/..'

out = args.output
if args.versiontag != "":
    out = out + '_' + args.versiontag

# sanity checks
for s in args.samples:
    if not os.path.exists(s):
        print("File " + s + " not found!! Exiting")
        sys.exit(10)

if args.batch == "HTCondor":
    os.makedirs("./condor", exist_ok=True)

# output directory
anadir = args.analysis.replace('/', '_').replace('.config', '')
OUTDIR = out + '/' + anadir + '/' + args.vartag
print("Output directory: " + OUTDIR)
os.makedirs(OUTDIR, exist_ok=True)

# commands file
jobdbfile_exists = os.path.isfile(args.jobdb)
jobdbfile = open(args.jobdb, 'a')
if not jobdbfile_exists:  # write CSV header
    jobdbfile.write('jobID,Njobs,outfile,script,archive,submit_args,status\n')

###################################
## S U B M I S S I O N   F I L E ##
###################################

NJOBS = 0

# build submission script name from there
scriptdir = os.getcwd() + "/scripts"
os.makedirs(scriptdir, exist_ok=True)
scriptname = scriptdir + "/submission_script_" + args.vartag + "_" + thedate + "_" + thestring + ".sh"
newscript = True
if len(args.script) > 0:
    scriptname = args.script
    newscript = False

# if archive was provided: just use it
tarfilename = ""
if len(args.archive) > 0 and os.path.exists(args.archive):
    tarfilename = args.archive
    print("INFO: you provided an archive (" + args.archive + "), so I will use it.")
elif args.archive == "latest":  # look for the latest archive in the output directory
    print("Looking for the latest archive in " + out)
    cmd = 'ls -tr ' + out + '/archive_*.tgz | tail -n1'
    ps = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    tarfilename = ps.communicate()[0].decode('utf-8').strip()

allcmd = []
if newscript:
    # list files
    for f in args.samples:
        lines = []
        with open(f) as file:
            lines = file.readlines()
        for line in lines:
            line = line.strip().split(' ')
            input = line[0]
            output = input.split('/')[-1].replace('.txt', '')

            # slice jobs
            nevt = int(int(line[1]) * args.eventfraction)
            first = 0
            idx = 0
            while first < nevt:
                last = first + args.nEvtPerJob - 1
                if last > nevt:
                    last = nevt - 1

                OUTFILE = output + '_' + str(idx) + '.root'
                if args.outsuff != "":
                    OUTFILE = output + '_' + args.outsuff + '_' + str(idx) + '.root'

                d = {"input": "Inputs/" + input, "first": first, "last": last, "OUTFILE": OUTFILE}
                allcmd.append(d)

                first = first + args.nEvtPerJob
                idx = idx + 1

        NJOBS = NJOBS + len(allcmd)

    thescript_top = """#!/bin/bash
# Script created on %s
# with the following command: %s

# NJOBS=%d

uname -a
date

# Make sure TMPDIR is sane
# Check for TMPDIR first
if [ -n "$TMPDIR" ]; then
    echo "Using TMPDIR: $TMPDIR"
elif [ -n "$_CONDOR_SCRATCH_DIR" ]; then
    TMPDIR="$_CONDOR_SCRATCH_DIR"
    echo "Using _CONDOR_SCRATCH_DIR: $TMPDIR"
elif [ -n "$TMP" ]; then
    TMPDIR="$TMP"
    echo "Using TMP: $TMP"
else
    TMPDIR="/tmp"
    echo "Falling back to /tmp"
fi

# Now TMPDIR is set according to the specified preferences
echo "TMPDIR is set to: $TMPDIR"

# go to tmp directory
echo "PWD="$PWD
cd $TMPDIR
echo "PWD="$PWD

# Check the number of arguments
if [ "$#" -eq 1 ]; then
    # this is the case of SLURM (e.g. Lyon)
    echo "One argument was passed: $1"
    archive=$1
    job_index=$SLURM_ARRAY_TASK_ID
    echo "This is job $job_index (from $SLURM_ARRAY_TASK_MIN .. $SLURM_ARRAY_TASK_MAX)"
elif [ "$#" -eq 2 ]; then
    # this is the case of HTCondor (e.g. CERN)
    echo "Two arguments were passed: $1 and $2"
    archive=$2
    job_index=$1
elif [ "$#" -eq 0 ]; then
    # this is the case of HTCondor at Heidelberg
    echo "Heidelberg: Two arguments were passed: INPUT1 and INPUT2"
    archive=INPUT2
    job_index=INPUT1
else
    echo "The script requires one or two arguments..."
    return
fi

# extract archive
tar -xf $archive

# prepare working directory
ln -s $PWD Processing

source setup.sh

# X509 stuff
export X509_USER_PROXY=%s
echo "X509_USER_PROXY="$X509_USER_PROXY

echo "pwd: " $PWD
echo "ls pwd:"
ls $PWD
""" % (os.getcwd(), " ".join(sys.argv), NJOBS, os.getenv("X509_USER_PROXY"))
    # remove confpath from user additional arguments
    userargs = args.hmopts
    if "--confpath" in userargs:
        configpath = args.args.split("--confpath ")[1].split(" ")[0]
        userargs = userargs.replace(configpath, "")
        userargs = userargs.replace("--confpath", "")
    # extract main config name
    mainconfig_nopath = args.analysis
    mainconfig_nopath = mainconfig_nopath.split('/')[-1]

    # define main command
    cmd = "./HistMaker"
    cmd = cmd + " --config Config/" + args.analysis
    cmd = cmd + " --inputs ${input}"
    cmd = cmd + " --outfile ${OUTFILE}"
    cmd = cmd + " --confpath Config"
    cmd = cmd + ' --reconf "' + args.reconf + '"'
    cmd = cmd + " --first ${first} --last ${last}"
    cmd = cmd + " " + userargs

    # define cp command at the end
    if OUTDIR.strip().startswith('root://'):
        cpcmd = "xrdcp ${OUTFILE} " + OUTDIR + "/${OUTFILE}"
    else:
        cpcmd = "cp ${OUTFILE} " + OUTDIR + "/${OUTFILE}"

    thescript_bottom = """
# Run HistMaker
%s

# exit if the code did not succeed
if [ $? -ne 0 ]; then
  echo "Something went wrong! The exit code was $?"
  exit $?
fi

# move file to the correct place
%s

echo "DONE!"
echo "pwd: " $PWD
echo "ls pwd:"
ls $PWD

echo "TMPDIR: " $TMPDIR
cd $TMPDIR
if [ $PWD == $TMPDIR ]; then
    echo "Cleaning up TMPDIR now..."
    echo "pwd (should be $TMPDIR): " $PWD
    rm -rf *
    echo "Done!"
fi
   """ % (cmd, cpcmd)
    thescript_bottom += "\nexit 0"

    with open(scriptname, 'w') as f:
        f.write(thescript_top)
        for i in range(len(allcmd)):
            d = allcmd[i]
            cmd = ""
            for v, x in d.items():
                cmd = cmd + v + "=" + str(x) + "; "
            f.write("if [ $job_index -eq %d ]; then %s fi\n" % (i, cmd))
        f.write(thescript_bottom)

# create archive
cwd = os.getcwd()
if not (len(tarfilename) > 0 and os.path.exists(tarfilename)):
    print("Creating archive...")
    tmpdir = mkdtemp()
    print("We will work in this temporary directory: " + tmpdir)
    os.system('cd ' + tmpdir)

    # config path: $WZDIR/Config by default but check if the user requested something else
    configpath = WZDIR + "/Config"
    if "--confpath" in args.hmopts:
        configpath = args.args.split("--confpath ")[1].split(" ")[0]
        if not configpath[0] == "/":
            configpath = cwd + "/" + configpath
    # also copy main config
    mainconfig = args.analysis
    if not mainconfig[0] == "/":
        mainconfig = configpath + "/" + mainconfig
    os.system("cp -r " + hmpath + "/setup.sh " + WZDIR + "/bin/HistMaker " + WZDIR + "/bin/libHistMaker_rdict.pcm " + hmpath +
              "/CalibCorr " + tmpdir)
    os.system("cp -r " + configpath + " " + tmpdir + "/Config")
    os.system("cp -r ${WZDIR}/Inputs " + tmpdir + "/Inputs")
    os.system("mkdir -p " + tmpdir + "/ReweightingTools; cp ${WZDIR}/ReweightingTools/donteventhinkaboutit " + tmpdir + "/ReweightingTools")
    os.makedirs(tmpdir + '/Corrections/onnx')
    os.system("cp -r ${WZDIR}/Corrections/onnx/lib " + tmpdir + "/Corrections/onnx/lib")
    os.makedirs(tmpdir + '/Utils')
    os.system("cp ${WZDIR}/Utils/list_data.txt " + tmpdir + "/Utils")
    tarfilename = "archive_" + thedate + ".tgz"
    os.system("cd " + tmpdir + "; tar -czf " + tarfilename + " ./*; cp " + tarfilename + " " + out + "; cd -")
    os.system("cd " + cwd)

    # link the archive to the local directory
    os.system("ln -s " + out + "/" + tarfilename + " " + cwd)

    print("Created " + tarfilename)

    # clean up after ourself...
    try:
        rmtree(tmpdir)
        print("Removed temporary directory " + tmpdir)
    except Exception as e:
        print("Could not remove temporary directory " + tmpdir)
        print("Reason:")
        print(e)

###########################
## S U B M I T   J O B S ##
###########################

if not tarfilename[0] == '/':
    tarfilename = cwd + '/' + tarfilename

# copy script to output for reference
scriptdir_out = out + "/scripts"
os.makedirs(scriptdir_out, exist_ok=True)
os.system("cp " + scriptname + " " + scriptdir_out)

# git info
git_branch = subprocess.check_output(['git', '-C', WZDIR, 'rev-parse', '--abbrev-ref', 'HEAD']).decode('utf-8').strip()
git_commit = subprocess.check_output(['git', '-C', WZDIR, 'rev-parse', 'HEAD']).decode('utf-8').strip()
git_tag = subprocess.check_output(['git', '-C', WZDIR, 'describe', '--tags', '--abbrev=0', '--always']).decode('utf-8').strip()
if os.path.exists(out + '/git_info.txt'):
    # check git info
    lines = []
    with open(out + '/git_info.txt') as f:
        lines = f.readlines()
    if len(lines) != 3 or git_tag != lines[0].split(':')[1].strip() or git_commit != lines[1].split(
            ':')[1].strip() or git_branch != lines[2].split(':')[1].strip():
        print("ERROR inconsistent git info found in " + out + '/git_info.txt')
        print("\nCurrent git info:")
        print("Git tag: " + git_tag)
        print("Git commit: " + git_commit)
        print("Git branch: " + git_branch)
        print("\nInfo found in " + out + '/git_info.txt:')
        for l in lines:
            print(l)
        print("\nAborting.")
        sys.exit(1)
else:
    # write git info
    with open(out + '/git_info.txt', 'w') as f:
        f.write("Git tag: " + git_tag + '\n')
        f.write("Git commit: " + git_commit + '\n')
        f.write("Git branch: " + git_branch + '\n')

# HTCondor (CERN)
if args.batch == "HTCondor":
    
    if os.getenv('HMSITE') == "HD":
        print("Run dedicated setup for Heidelberg.")
        NEWscriptname = scriptdir + "/HD_submission_script_" + args.vartag + "_" + thedate + "_" + thestring + ".sh"
        scriptnamestart = scriptdir + "/submission_script_" + args.vartag + "_" + thedate + "_" + thestring

        subprocess.run(["chmod", "+x", scriptname], check=True)
        with open(NEWscriptname, "w") as f:
            f.write("#!/bin/bash\n")

            f.write("export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase \n")
            f.write("source $ATLAS_LOCAL_ROOT_BASE/user/atlasLocalSetup.sh \n")
            f.write("""arg1=$(printf '%s' "$1" | sed 's/[\\&/]/\\\\&/g')\n""")
            f.write("""arg2=$(printf '%s' "$2" | sed 's/[\\&/]/\\\\&/g')\n""")
            f.write(f'sed "s|INPUT1|$arg1|g; s|INPUT2|$arg2|g" {scriptname} > {scriptnamestart}_$arg1.sh \n')
            f.write(f'chmod +x {scriptnamestart}_$arg1.sh \n')

            payload_cmd = f'{scriptnamestart}_$arg1.sh'
            f.write(f'setupATLAS -c el9 \\\n')
            f.write('    -m /data/silo01/users/backes/ \\\n')
            f.write('    -m /data/field03/users/backes/ \\\n')
            f.write('    -m /data/barn01/backes/HistMaker/ \\\n')
            f.write(f'    -r "{payload_cmd}"\n')

        subprocess.run(["chmod", "+x", scriptname], check=True)
        subprocess.run(["chmod", "+x", NEWscriptname], check=True)

        # the submission file
        jobdict = {
            "JobBatchName": args.versiontag + "_" + mainconfig_nopath,
            "executable": NEWscriptname,
            "arguments": "$(Process) %s" % tarfilename,
            "output": "condor/$(Cluster).$(Process).out",
            "error": "condor/$(Cluster).$(Process).err",
            "log": "condor/$(Cluster).log",
            "request_memory": "4GB",
            "request_disk": "10GB",
            "notify_user": "mathias.backes@kip.uni-heidelberg.de",
            "notification": "error",
            "+UseCC7": "true",
            "+UseTurkey": "true",
            "+UsePeacock": "true",
            "+UsePeacockHDD": "true",
            "concurrency_limits": "IO_LIMIT:2"
        }
    else:
        # the submission file
        jobdict = {
            "JobBatchName": args.versiontag + "_" + mainconfig_nopath,
            "executable": scriptname,
            "arguments": "$(ProcId) %s" % tarfilename,
            "output": "condor/$(ClusterId).$(ProcId).out",
            "error": "condor/$(ClusterId).$(ProcId).err",
            "log": "condor/$(ClusterId).log",
            "MY.SendCredential": True,
            "+JobFlavour": '"%s"' % args.queue,
        }
    
    if args.maxretries > 0:
        jobdict["max_retries"] = args.maxretries
        jobdict["num_retries"] = args.maxretries
    # if request manual transfer, forbid HTCondor from transmitting anything

    # check how many jobs should be submitted
    NJOBS = int(subprocess.check_output(["grep", "NJOBS", scriptname]).decode('utf-8').strip().split("=")[-1])

    # write submission file
    condorsubfile = os.getcwd() + "/condorConfig_" + args.vartag + "_" + thedate + "_" + thestring + ".sub"
    with open(condorsubfile, 'w') as f:
        for key, val in jobdict.items():
            f.write(key + ' = ' + str(val) + '\n')
        # end with the queue command
        f.write('queue ' + str(NJOBS) + '\n')

    # submit
    job_id = ""
    if not args.dryrun:
        print("Going to submit the jobs...")
        # subprocess.run(['condor_submit', condorsubfile])
        submit_cmd = 'condor_submit ' + condorsubfile
        job_id = submit_job(submit_cmd, args.batch)
        print("Submitted " + str(NJOBS) + " jobs.")
    else:
        print("If this was not a dry run, we would have submitted %d jobs with the following options:" % NJOBS)
        print(jobdict)
    for i in range(NJOBS):
        OUTFILE = allcmd[i]["OUTFILE"]
        jobdbfile.write(f"{job_id}.{i},{NJOBS},{OUTDIR}/{OUTFILE},{scriptname},{tarfilename},{condorsubfile},?\n")

else:  # LYON
    jobtime = defaulttime
    if args.jobtime != defaulttime:
        jobtime = args.jobtime
    elif args.queue == "espresso":
        jobtime = "0-00:20"
    elif args.queue == "microcentury":
        jobtime = "0-01:00"
    elif args.queue == "longlunch":
        jobtime = "0-02:00"
    elif args.queue == "workday":
        jobtime = "0-08:00"
    elif args.queue == "tomorrow":
        jobtime = "1-00:00"
    elif args.queue == "testmatch":
        jobtime = "3-00:00"
    elif args.queue == "nextweek":
        jobtime = "7-00:00"

    if args.flavour == "huge":
        args.memory = "10G"

    # check how many jobs should be submitted
    NJOBS = int(subprocess.check_output(["grep", "NJOBS", scriptname]).decode('utf-8').strip().split("=")[-1])

    joboptions = "-c " + str(args.nCPU) + " --mem=" + args.memory + " -t " + jobtime + " --array=0-" + str(NJOBS - 1)
    # put output into dedicated directory
    logdir = os.getcwd() + "/slurm"
    os.makedirs(logdir, exist_ok=True)
    log_str = joboptions + " --output=" + logdir  #use this in the loop l.480
    joboptions = log_str + "/slurm-%A_%a.out"  # careful this is not parsed in the csv

    cmd = "sbatch " + joboptions + " " + scriptname

    print(defaulttime, jobtime, args.queue)

    job_id = ""
    if not args.dryrun:
        print("Going to submit the jobs...")
        submit_cmd = cmd + " " + tarfilename
        job_id = submit_job(submit_cmd, args.batch)
        print("Submitted " + str(NJOBS) + " jobs.")
    else:
        print("If this was not a dry run, we would have submitted %d jobs with the following command:" % NJOBS)
        print(cmd + tarfilename)
    for i in range(NJOBS):
        OUTFILE = allcmd[i]["OUTFILE"]
        # Need to modify job options to take into account job_id
        db_job_options = log_str + "/slurm-" + str(job_id) + "_" + str(i) + ".out"
        jobdbfile.write(f"{job_id}.{i},{NJOBS},{OUTDIR}/{OUTFILE},{scriptname},{tarfilename},{db_job_options},?\n")

if jobdbfile is not None:
    jobdbfile.close()
    print("Wrote job database to " + jobdbfile.name)

