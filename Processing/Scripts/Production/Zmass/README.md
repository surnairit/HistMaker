# Submitting jobs for mZ

```
# create output directory
rundir=$WZDIR/run/testprod
cd $rundir

# submit jobs for nominal
# calibration type can be MCP or SimFit
calibtype="SimFit"

# nominal
$WZDIR/Scripts/Production/Zmass/Nominal_zmass.sh -c ${calibtype}
$WZDIR/Scripts/Production/Zmass/Nominal_zmass_emu.sh -c ${calibtype}

# systs
$WZDIR/Scripts/Production/Zmass/mucalibSyst_zmass.sh -c ${calibtype}
$WZDIR/Scripts/Production/Zmass/otherSyst_zmass.sh -c ${calibtype}

# wait for the jobs to finish...
# check output
python $WZDIR/Scripts/check_jobs.py -cf
# move all the scripts and log files to the output directory
python $WZDIR/Scripts/gather_jobs_output.py --mv
```