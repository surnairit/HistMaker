
#use on directoy like 'pTwminusanalysis5TeVMC' something like that
#source checkROOT directory
#this produces an errlog and a toRemove file
#check errlog to be sure all problematic files are included in 'toRemove'
#the run rm `cat toRemove`

dir=$1

for i in $(ls ${dir}/*/*.root); do
 j=$(basename $dir) 
root -l -b -q $i >> log_${j} 2>> errlog_${j}
done

grep -o 'cannot read directory info of file [^ ]*.root' errlog_${j} | cut -d " " -f 7 > toRemove_${j}.list
grep -o 'Error in <TFile::Init>: file [^ ]*.root' errlog_${j} | cut -d " " -f 5 >> toRemove_${j}.list
grep -o 'Warning in <TApplication::GetOptions>: file [^ ]*.root' errlog_${j} | cut -d " " -f 5 >> toRemove_${j}.list
grep -o 'error reading all requested bytes from file [^ ]*.root' errlog_${j} | cut -d " " -f 8 >> toRemove_${j}.list

#for i in $(cat toRemove_${j}.list); do
#  rm $i
#done
#rm 'cat toRemove_${j}.list'


