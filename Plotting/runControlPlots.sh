#!/bin/bash


## Load input direction and add it to the bash files

WORK_DIR=$(pwd)

while [[ $# -gt 0 ]]; do
  case $1 in
    --inputdir)
      samplepath="$2"
      shift 2
      ;;
    *)
      echo "Unknown option: $1"
      echo "Usage: ./runControlPlots.sh --inputdir <dir>"
      return 1 2>/dev/null || exit 1
      ;;
  esac
done

if [[ -z "$samplepath" ]]; then
  echo "Error: --inputdir is required"
  echo "Usage: ./runControlPlots.sh --inputdir <dir>"
  return 1 2>/dev/null || exit 1
fi

sed -i "s|^path=.*|path=${samplepath}|" "$HMDIR/Plotting/Zchecks/doPlots.sh"
sed -i "s|^path=.*|path=${samplepath}|" "$HMDIR/Plotting/Wchecks/doPlots.sh"
sed -i "s|^path=.*|path=${samplepath}|" "$HMDIR/Plotting/PDFComparisons/doPlots.sh"


## RUN

mkdir -p $WORK_DIR/ControlPlots

cd $HMDIR/Plotting/Zchecks ; ./doPlots.sh ; 
cp Z_book.tex Results/. ; cd Results ; pdflatex Z_book.tex ; cd ..
mv Results $WORK_DIR/ControlPlots/Z_Results ;

$HMDIR/Plotting/Wchecks ; ./doPlots.sh ; 
cp W_book.tex Results/. ; cd Results ; pdflatex W_book.tex ; cd ..
mv Results $WORK_DIR/ControlPlots/W_Results ;

$HMDIR/Plotting/PDFComparisons ; ./doPlots.sh ; 
cp PDF_book.tex Results/. ; cd Results ; pdflatex PDF_book.tex ; cd ..
mv Results $WORK_DIR/ControlPlots/PDF_Results ;
