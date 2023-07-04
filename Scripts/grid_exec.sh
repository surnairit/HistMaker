
echo "%IN:" 
echo $1

FILELIST=`echo $2 | sed "s/\//.list/"`

echo $1 | sed "s/\,/\n/g" > $FILELIST
echo "List: " $FILELIST
cat $FILELIST

echo
echo "Setting up"
source setup_slc6.sh

echo
echo PATH:
echo $PATH

echo
echo LD_LIBRARY_PATH:
echo $LD_LIBRARY_PATH

echo
echo "Running (or trying)":
echo "./bin/main -path $FILELIST -list true -yaml YAML -tree TREE"

./bin/main -path $FILELIST -list true -yaml YAML -tree TREE

