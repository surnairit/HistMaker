import argparse

parser = argparse.ArgumentParser()
parser.add_argument("--check_all", action="store_true", help="Check all files in list file (default: check only first)")
args = parser.parse_args()

import subprocess, os, sys
from XRootD import client

WZDIR = os.getenv('WZDIR')
if len(WZDIR) == 0:
    print("WZDIR not defined; please set up!")
    sys.exit(10)
dirInputs = WZDIR + '/Inputs'

proxy_check = subprocess.check_output("voms-proxy-info").decode("utf-8")
if not "timeleft" in proxy_check:  # need a valid proxy first
    subprocess.run("voms-proxy-init --voms atlas")

###################
##   functions   ##
###################

# global variable holding list of checked files
listfiles = {}


def check_samplefile(file, check_all=False):
    # if known file: do not check it again
    if file in listfiles.keys():
        return listfiles[file]

    # check that file exists
    if not os.path.isfile(file):
        listfiles[file] = False
        return False

    # skip files other than TXT files
    if not file.endswith('.txt'):
        return True

    lines = []
    print("Checking " + file + "...")
    with open(file) as f:
        lines = f.readlines()
    if len(lines) == 0:
        return False
    ok = True
    for l in lines:
        l = l.strip()

        # special case of EOS
        if l.startswith('/eos/user/'):
            l = 'root://eosuser.cern.ch:/' + l
        elif l.startswith('/eos/atlas/'):
            l = 'root://eosatlas.cern.ch:/' + l

        if l.startswith('root://'):  # XRootD case
            with client.File() as xrootd_file:
                r = xrootd_file.open(l)
                status = r[0].status
                if status != 0:
                    ok = False
                    break
                xrootd_file.close()
        else:
            if not os.path.isfile(l):
                ok = False
                break
        if not check_all: break
    listfiles[file] = ok
    return ok


def check_listfile(file, check_all=False):
    # if known file: do not check it again
    if file in listfiles.keys():
        return listfiles[file]

    # check that file exists
    if not os.path.isfile(file):
        listfiles[file] = False
        return False

    lines = []
    print("Checking " + file + "...")
    with open(file) as f:
        lines = f.readlines()
    if len(lines) == 0:
        return False
    for l in lines:
        l = l.split(' ')[0].strip()
        if not check_samplefile(dirInputs + '/' + l, check_all):
            listfiles[file] = False
            return False
    listfiles[file] = True
    return True


###################
##   main part   ##
###################

# loop over all files
for dir in os.listdir(dirInputs):
    if not os.path.isdir(dir): continue
    if dir.startswith('Lists_'):
        for listfile in os.listdir(dirInputs + '/' + dir):
            if not os.path.isfile(dirInputs + '/' + dir + '/' + listfile): continue
            check_listfile(dirInputs + '/' + dir + '/' + listfile)
    elif dir.startswith('Samples_'):
        for samplefile in os.listdir(dirInputs + '/' + dir):
            if not os.path.isfile(dirInputs + '/' + dir + '/' + samplefile): continue
            check_samplefile(dirInputs + '/' + dir + '/' + samplefile)

# print results
print("\n")
print("#######################################")
print("##         Problematic files:        ##")
print("#######################################")
print("\n")
for file, isgood in listfiles.items():
    if not isgood:
        print(file)
