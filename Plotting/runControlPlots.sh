#!/bin/bash


## Load input direction and add it to the bash files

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

sed -i "s|^path=.*|path=${samplepath}|" "Zchecks/doPlots.sh"
sed -i "s|^path=.*|path=${samplepath}|" "Wchecks/doPlots.sh"
sed -i "s|^path=.*|path=${samplepath}|" "PDFComparisons/doPlots.sh"


## RUN

mkdir -p ControlPlots

cd Zchecks ; ./doPlots.sh ; 
cp Z_book.tex Results/. ; cd Results ; pdflatex Z_book.tex ; cd ..
mv Results ../ControlPlots/Z_Results ; cd ..

cd Wchecks ; ./doPlots.sh ; 
cp W_book.tex Results/. ; cd Results ; pdflatex W_book.tex ; cd ..
mv Results ../ControlPlots/W_Results ; cd ..

cd PDFComparisons ; ./doPlots.sh ; 
cp PDF_book.tex Results/. ; cd Results ; pdflatex PDF_book.tex ; cd ..
mv Results ../ControlPlots/PDF_Results ; cd ..

cp -r ControlPlots $samplepath/ControlPlots