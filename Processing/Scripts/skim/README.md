# Creating reduced trees

In this README we assume that the `setup.sh` script at the root of this repository has been run first,
   as well as `Processing/compile.sh`. In addition, we will assume that the user will run the utility
   from a working directory different from `WZDIR/Scripts/skim` (e.g. `$WZDIR/run/some_dir`).

```
# Prepare the working directory
source prepare.sh

## Compile
make

## Setup panda
lsetup panda

## Make sure that you have a valid proxy
voms-proxy-info
# If not, issue voms-proxy-init --voms atlas

## Submit jobs
# See example commands in submit.sh
# The jobs will run run.sh
```
