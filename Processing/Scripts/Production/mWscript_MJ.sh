#!/bin/bash


#===========================================================================================================================================================

# Configurations

analysis=test

array_cme=(5 13)

array_process=(wminusenu wplusenu wminusmunu wplusmunu)

NPERJOB=1000000

#===========================================================================================================================================================

# Submission Loop

for sqrts in ${array_cme[*]}
do
  for channel in ${array_process[*]}
  do
    python3 submit_jobs.py -a MJ_Wmass/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -v ${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass -q "workday"

    sleep 2s

    python3 submit_jobs.py -a MJ_Wmass/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list \
        -v ${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass -q "workday"
    
    sleep 2s

    python3 submit_jobs.py -a MJ_Wmass/${channel}_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list \
        -v ${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass -q "workday"
    
    sleep 2s

    if [ $sqrts -eq 13 ]; then
        python3 submit_jobs.py -a MJ_Wmass/${channel}_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list -v ${analysis} \
            -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass  -q "workday"
    fi
    
    sleep 2s
  done
done

#===========================================================================================================================================================



