PTAG=$1 # eg p833, p1248...
YEAR=$2 # 2011, 2012

(( YEAR=$YEAR-2000 ))


EEDSLIST=(data${YEAR}\*Egamma\*SMZEE\*${PTAG}\* data${YEAR}\*Egamma\*SMDYEE\*${PTAG}\* data${YEAR}\*Egamma\*SMWENU\*${PTAG}\*)
MMDSLIST=(data${YEAR}\*Muons\*SMZMUMU\*${PTAG}\* data${YEAR}\*Muons\*SMDYMUMU\*${PTAG}\* data${YEAR}\*Muons\*SMWMUNU\*${PTAG}\*)
MCLIST=(mc${YEAR}\*SMWENU\*${PTAG}\* mc${YEAR}\*SMWZ\*${PTAG}\* mc${YEAR}\*SMLIGHT\*${PTAG}\*)

for aaa in $EEDSLIST $MMDSLIST $MCLIST; do
    
    bbb=`echo $aaa | sed s/\*/_/g`
    dq2-ls "$aaa/" | grep -v JJ | sort > $bbb.DQ2list
    dq2-ls -s IN2P3-CC_LOCALGROUPDISK-MW "$aaa" | grep -v JJ | sort > $bbb.MWlist
    echo $aaa : `wc $bbb.MWlist | awk '{print $1}'` / `wc $bbb.DQ2list | awk '{print $1}'`

done

