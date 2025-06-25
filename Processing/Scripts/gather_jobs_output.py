from argparse import ArgumentParser
import glob, sys, os

parser = ArgumentParser()
parser.add_argument('--mv', action='store_true', help='Move files rather than copying them')
args = parser.parse_args()

cmd = 'cp -r'
cmd_msg = 'Copying'
if args.mv:
    cmd = 'mv'
    cmd_msg = 'Moving'

# Step 1: find the output directory
files = glob.glob('subm*.sh')
outputdir = ''
for file in files:
    dirname = ''
    with open(file) as f:
        for line in f:
            for word in line.split():
                if "groups/WMass" in word:
                    dirname = word.replace("${OUTFILE}", "")
                    break

    # remove the last two parts of the path
    isabspath = (dirname[0] == '/')
    dirname = dirname.split('/')
    dirname = [x for x in dirname if len(x) > 0]
    dirname = dirname[:-2]
    dirname = '/'.join(dirname)
    if isabspath and not dirname[0] == '/':
        dirname = '/' + dirname

    if outputdir == '':
        outputdir = dirname
    elif outputdir != dirname:
        print("ERROR inconsistent output directories: " + outputdir + ", " + dirname)
        sys.exit(1)

os.makedirs(dirname + '/logs', exist_ok=True)
os.makedirs(dirname + '/scripts', exist_ok=True)

# Step 2: detect batch system used
batch = "HTCondor"
files_slurm = glob.glob('slurm-*out')
if len(files_slurm) > 0:
    batch = "SLURM"

# Step 3: copy or move submission scripts
print(cmd_msg + " log files...")
cmd_scripts = cmd + " submission_script*sh " + outputdir + "/scripts"
print(cmd_scripts)
os.system(cmd_scripts)

# Step 4: copy or move log files
print(cmd_msg + " log files...")
if batch == "HTCondor":
    cmd_log = cmd + " condor " + outputdir
else:
    cmd_log = cmd + " slurm-*.out " + outputdir + "/logs"
print(cmd_log)
os.system(cmd_log)
