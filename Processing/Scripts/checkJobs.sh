#!/bin/bash
#    by default it picks up all *.list files in the current folder. Checks both in DIR and DIR_unmerged
#    a custom path may be provided with -l argument
#    -f tells the script to look only into a particular .list file
#    -o allows to provide a custom output list, which will have a name $argument.list
#
#

outlist="not_done.list"
oneFile=""
relaunch="true"

usage() {
    echo
    echo "Usage $0: [-h] [-n] [-l listpath] [-f oneFile] [-o outlist]"
    echo
    echo  Default values:
    echo "listpath = 0" 
    echo "oneFile = 0"
    echo "outlist = not_done.list"
    echo "relaunch = true"
    echo
    exit 0
}

while getopts "hnl:f:o:" option; do
    case "$option" in
        h) usage;;
	n) relaunch="false";;
        l) listpath=${OPTARG};;
        f) oneFile=${OPTARG};;
        o) outlist=${OPTARG};;
    esac
done

rm -f ${outlist}

listfiles=`ls ${listpath}*.list`

if [ $oneFile ]; then
    echo "The following list file selected:"
    listfiles=${oneFile}
    echo ${listfiles}
else
    if [ $listpath ]; then
    echo "Looking for .list files in folder ${listpath}"
    else 
    echo "Looking for .list files in current folder"

    fi
fi

for file in $listfiles; do
    echo $file 
    while read -r command; do
       filepath=`echo $command | grep -o -P '(?<=outfile ).*(?= --confpath)'`
       filename=`basename $filepath`
       filedir=`dirname $filepath`
       lsoutput=${filedir}/${filename}
       lsoutput2=${filedir}_unmerged/${filename}
       if [[ -f $lsoutput ]] || [[ -f $lsoutput2 ]]; then 
           if [[ -f $lsoutput ]]; then 
	       echo lsoutput $lsoutput
               filesize=`du $lsoutput | awk '{print $1}' `
 	   else 
	       echo lsoutput2 $lsoutput2
               filesize=`du $lsoutput2 | awk '{print $1}' `
           fi
           echo "file $filename exists; size $filesize kB"
           if [[ $filesize -le 50 ]]; then
               echo "file too small, RERUNNING"
               echo $command >> ${outlist}
           fi
       else 
	   echo "file $filename DOEST NOT EXIST"
           echo "writing into ${outlist}"
           echo $command >> ${outlist}
       fi       
    done < $file
done

echo
if [[ "${relaunch}" == "true" ]] && [[ -f ${outlist} ]]; then
    echo "Now launching retries from file ${outlist}"
    echo launchConfig.sh -c ${outlist}
else
    check="present"
    if [[ ! -f ${outlist} ]]; then
	check="absent"
    fi
    echo Outlist : ${outlist} ${check}
    echo Relaunch : $relaunch
    echo " -> not rerunning"
    echo
fi
