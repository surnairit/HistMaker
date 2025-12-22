#!/bin/env python3

import os, argparse, subprocess, re
import ROOT
import csv
from tqdm import tqdm
import shutil

# the default system depends on where we are
batch_default = "HTCondor"
if os.getenv('HMSITE') == "LYON":
    batch_default = "SLURM"

thedate = subprocess.run(["date", "+%Y%m%d_%H%M%S"], stdout=subprocess.PIPE).stdout.decode('utf-8')[:-1]

jobstatuses = {
    "H": "held",
    "R": "running",
    "I": "idle",
    "C": "completed",
    "X": "removed",
    "F": "failed",
    "S": "suspended",
    "<": "transf. input",
    ">": "transf. output",
    "M": "missing",
    "OE": "empty output",
    "OM": "missing output",
    "?": "unknown",
    "OK": "success"
}
status_resub = {'X', 'F', 'M', 'OE', 'OM', '?'}
status_checkoutput = {'C'}

# HTCondor JobStatus according to https://htcondor.readthedocs.io/en/latest/apis/python-bindings/api/htcondor.html#htcondor.JobStatus
jobstatus_condor = ["?", "I", "R", "X", "C", "H", ">", "S"]

# Slurm states according to https://slurm.schedmd.com/sacct.html#SECTION_JOB-STATE-CODES
jobstatus_slurm = {
    "BOOT_FAIL": "F",
    "CANCELLED": "X",
    "COMPLETED": "C",
    "DEADLINE": "F",
    "FAILED": "F",
    "NODE_FAIL": "F",
    "OUT_OF_MEMORY": "F",
    "PENDING": "I",
    "PREEMPTED": "F",
    "RUNNING": "R",
    "REQUEUED": "I",
    "RESIZING": "H",
    "REVOKED": "X",
    "SUSPENDED": "S",
    "TO": "F"
}


def is_root_file_empty(file_path):
    root_file = None
    try:
        # Attempt to open the ROOT file
        root_file = ROOT.TFile.Open(file_path)
        ret = None
        if not root_file:
            print("Failed to open the ROOT file.")
            ret = None

        # Check if the file is empty
        keyList = root_file.GetListOfKeys()
        if not keyList:
            ret = None
        else:
            # check if at least one event was processed in one of the cutflow histos
            ret = True
            for key in keyList:
                if not key.GetName().endswith("CutFlow"):
                    continue
                if not ROOT.gROOT.GetClass(key.GetClassName()).InheritsFrom('TH1'):
                    continue
                h = key.ReadObj()
                if h.GetNbinsX() > 1 and h.GetBinContent(1) > 0:
                    ret = False
                    break
    except Exception as e:
        # Handle the exception (e.g., print an error message)
        print(f"An error occurred while opening the file: {e}")
        ret = None
    finally:
        # Ensure the file is closed after checking
        if root_file:
            root_file.Close()

    return ret


def check_job_status(jobid):
    if batch_default == "HTCondor":
        if check_job_status.statuses is None:  # first time we call the function
            check_job_status.statuses = {}
            cmd = ["condor_q", "-l", "-af", "JobStatus"]
            result = subprocess.run(cmd, capture_output=True, text=True).stdout
            result = result.split('\n')
            clusterid, procid, status = None, None, None
            for l in result:
                l = l.strip()
                if l.startswith('ClusterId'):
                    clusterid = l.split('=')[1].strip()
                elif l.startswith('ProcId'):
                    procid = l.split('=')[1].strip()
                elif l.startswith('JobStatus'):
                    status = int(l.split('=')[1].strip())
                    if status < len(jobstatus_condor):
                        status = jobstatus_condor[status]
                    else:
                        status = '?'
                elif len(l) == 0 and clusterid and procid and status:
                    jobid_i = f"{clusterid}.{procid}"
                    check_job_status.statuses[jobid_i] = status

        # job IDs not in the output of condor_q -l will be assumed to have completed, such that we will check the corresponding output
        return check_job_status.statuses.get(jobid, 'C')
    else:  # Slurm
        cmd = ["sacct", "-j", jobid, "-X", "-ojobid,state"]
        result = subprocess.run(cmd, capture_output=True, text=True).stdout
        if len(result.strip()) == 0:
            return '?'
        result = result.split('\n')
        for l in result:
            l = l.strip().split()
            if len(l) < 2:
                continue
            l_jobid = l[0].replace('_', '.')
            if not l_jobid == jobid:
                continue
            l_status = l[1].replace('+', '')
            status = jobstatus_slurm.get(l_status, "?")
            # print(jobid, status)
            return status
    return '?'


# initialise
check_job_status.statuses = None


def submit_job(jobid, script, submit_args, archive, idx_toresub):
    # try re-submitting the job
    cmd = ""
    result = None
    if jobid:
        if batch_default == 'SLURM':
            isok = True
            result = None
            for i in idx_toresub:
                cmd = ['scontrol', 'requeue', jobid + '_' + i]
                print(cmd)
                result = subprocess.run(cmd, capture_output=True, text=True)
                if result.returncode != 0:
                    isok = False
                    break
            if not isok:
                print(f"Error submitting job (error message: \"{result.stderr.strip()}\")")
                print("Retrying with a new job id")
                # update the "array" part of the args
                submit_args_new = []
                for a in submit_args.split():
                    if '--array' in a:
                        a = '--array=' + ','.join(idx_toresub)
                    submit_args_new.append(a)
                cmd = "sbatch " + " ".join(submit_args_new) + " " + script + " " + archive
                print(cmd)
                result = subprocess.run(cmd.split(), capture_output=True, text=True)
        elif batch_default == 'HTCondor':
            print('Cannot resubmit jobs with HTCondor, will submit a new one with the same options.')
            condorfile = [x for x in submit_args.split() if x.endswith('.sub')][0]
            condorfile_resub = condorfile
            if idx_toresub:  # restrict to specific idxs
                condorfile_resub = condorfile.replace('.sub', '_resub' + thedate + '.sub')
                shutil.copyfile(condorfile, condorfile_resub)
                cmd_sed = ["sed", "-i", "'s/ProcId/arg/g'", condorfile_resub]
                subprocess.run(cmd_sed, capture_output=True, text=True)
                idx_toresub = ",".join([str(x) for x in idx_toresub])
                cmd_sed = ["sed", "-i", f"'s/queue [0-9]*/queue 1 arg in {idx_toresub}/g'", condorfile_resub]
                subprocess.run(cmd_sed, capture_output=True, text=True)
                print("New submission file:", condorfile_resub)
            cmd = ['condor_submit', condorfile_resub]
            print(cmd)
            result = subprocess.run(cmd, capture_output=True, text=True)
        else:
            print("ERROR unknown batch system: " + batch_default)
            return None

    # Check if the command was successful
    if result.returncode != 0:
        print("Error submitting job:", result.stderr)
        return None

    # Extract the job ID from the output
    output = result.stdout.strip()
    if batch_default == 'SLURM':
        match = re.search(r'Submitted batch job (\d+)', output)
        if match:
            job_id = match.group(1)
            return job_id
        else:
            print("Job ID not found in output:", output)
            # return the original job ID
            return jobid
    elif batch_default == 'HTCondor':
        match = re.search(r'submitted to cluster (\d+).', output)
        if match:
            job_id = match.group(1)
            return job_id
        else:
            print("Job ID not found in output:", output)
            return None
    else:
        print("ERROR unknown batch system: " + batch_default)
        return None


parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter)
parser.add_argument('--jobdb',
                    type=str,
                    nargs='+',
                    help='Path to job DB file(s) to check (in CSV format, created by submit_jobs.py or check_jobs.py)',
                    required=True)
parser.add_argument('--jobdb_updated', type=str, help='Path to job DB file updated by this script', default=f"job_db_updated_{thedate}.csv")
parser.add_argument('--checkfiles', '-cf', action='store_true', help='Check if output files are valid')
parser.add_argument('--resubmit', action='store_true', help='Go ahead and resubmit failed jobs')
parser.add_argument('--yes', '-y', action='store_true', help='Do no ask for confirmation before resubmitting')
parser.add_argument('--archive',
                    type=str,
                    default="",
                    help="Overwrite archive with this one. Special cases: \"latest\" to re-use the latest archive.")
args = parser.parse_args()

# If a commandfile is provided: start by check the status of job IDs
csv_reader = []

for csvfilename in args.jobdb:
    with open(csvfilename) as csv_file:
        # Create a DictReader object
        csv_reader_i = csv.DictReader(csv_file)
        csv_reader = csv_reader + list(csv_reader_i)

jobdict_updated = {}
statuses_orig = {}
statuses_now = {}

# if archive was provided: just use it
tarfilename = ""
if len(args.archive) > 0 and os.path.exists(args.archive):
    tarfilename = args.archive
    print("INFO: you provided an archive (" + args.archive + "), so I will use it instead of what was originally used.")
elif args.archive == "latest":  # look for the latest archive in the output directory
    pwd = os.getcwd()
    print("Looking for the latest archive in " + pwd)
    cmd = 'ls -tr ' + pwd + '/archive_*.tgz | tail -n1'
    ps = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    tarfilename = ps.communicate()[0].decode('utf-8').strip()

for row in tqdm(csv_reader):
    jobid = row["jobID"]
    if jobid.startswith('.'):  # unknown job ID
        jobid = None
    njobs = row["Njobs"]
    output = row["outfile"]
    script = row["script"]
    submit_args = row["submit_args"]
    status = row["status"]
    statuses_orig[jobid] = status
    archive = row["archive"] if "archive" in row and tarfilename == "" else tarfilename
    # if the archive path is a relative path: assume that it is relative to the current directory
    if len(archive) > 0 and not archive[0] == '/':
        archive = os.getcwd() + '/' + archive

    # check the status of the jobs
    if jobid:
        status_new = check_job_status(jobid)
    else:
        status_new = '?'

    jobindex = jobid.split('.')[1]

    if status_new in status_checkoutput:
        filename = output[:-5] + f"_{jobindex}.root"
        # go ahead and actually check the files
        ismissing = False
        isempty = False
        if not os.path.exists(output) or os.path.exists(filename):
            ismissing = True
        elif args.checkfiles:
            # also check if file is not empty, if we need to
            if os.path.exists(filename):
                r = is_root_file_empty(filename)
            else:
                r = is_root_file_empty(output)
            if r is None:
                ismissing = True
            elif r is True:
                isempty = True
        if ismissing:
            status_new = 'OM'
        elif isempty:
            status_new = 'OE'
        elif status_new == 'C':
            status_new = 'OK'

    statuses_now[output] = status_new

    jobdict_updated[output] = {
        "jobID": jobid,
        "Njobs": njobs,
        "outfile": output,
        "script": script,
        "archive": archive,
        "submit_args": submit_args,
        "status": status_new
    }

jobdict_grouped = {}
for r in jobdict_updated.values():
    script = r["script"]
    jobid0 = r["jobID"].split('.')[0]
    key = script + jobid0
    r["index"] = r["jobID"].split('.')[1]
    if key in jobdict_grouped:
        jobdict_grouped[key].append(r)
    else:
        jobdict_grouped[key] = [r]

resub_tot = []

for jobs in jobdict_grouped.values():
    idx_toresub = [r["index"] for r in jobs if r["status"] in status_resub]
    files_toresub = [r["outfile"] for r in jobs if r["status"] in status_resub]
    script = jobs[0]["script"]
    njobs = jobs[0]["Njobs"]
    jobid = jobs[0]["jobID"].split('.')[0]
    submit_args = jobs[0]["submit_args"]
    do_resubmit = False
    if len(idx_toresub) > 0 and args.resubmit:
        resub_info = f"Resubmit {len(idx_toresub)}/{njobs} (jobid={jobid}, script={script}, submit_args={submit_args}, idx_toresub={idx_toresub}, files={files_toresub})"
        if args.yes:
            do_resubmit = True
            print(resub_info)
        else:
            print(resub_info + '? (y/n)')
            a = input().lower()
            do_resubmit = (a == 'y' or a == 'yes')
    jobid_resub = []
    if do_resubmit:
        if len(idx_toresub) == njobs:
            idx_toresub = list(range(njobs))
        jobid_resub = submit_job(jobid, script, submit_args, archive, idx_toresub=idx_toresub)
        if jobid_resub:
            print("Successfully resubmitted job:", jobid_resub)
            for i in range(len(idx_toresub)):
                idx = idx_toresub[i]
                f = files_toresub[i]
                jobid_resub_i = f"{jobid_resub}.{idx}"
                jobdict_updated[f]["jobID"] = jobid_resub_i
                jobdict_updated[f]["status"] = "?"
                statuses_now[f] = "?"
            resub_tot.append(len(idx_toresub))

# print summary (number of jobs resubmitted, statistics per job status)
print(f"(Re-)submitted {sum(resub_tot)} jobs in {len(resub_tot)} tasks")
print(f"Job status statistics before (in {args.jobdb}):")
# for k, v in statuses_orig.items():
# print(f"{jobstatuses.get(k,k)}: {jobstatuses[v]}")
for s in jobstatuses.keys():
    numjobs_s = len([f for f, js in statuses_orig.items() if js == s])
    if numjobs_s > 0:
        print(f"{jobstatuses[s]} ({s}): {numjobs_s}")
print(f"Job status statistics now (in {args.jobdb_updated}):")
for s in jobstatuses.keys():
    numjobs_s = len([f for f, js in statuses_now.items() if js == s])
    if numjobs_s > 0:
        print(f"{jobstatuses[s]} ({s}): {numjobs_s}")

# update the CSV
keys = jobdict_updated[next(iter(jobdict_updated))].keys()
with open(args.jobdb_updated, 'w', newline='') as output_file:
    dict_writer = csv.DictWriter(output_file, keys)
    dict_writer.writeheader()
    dict_writer.writerows(jobdict_updated.values())
print("Wrote updated job status to", args.jobdb_updated)
