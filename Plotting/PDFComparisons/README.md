
# PDF Comparisons Instructions

- Install the ATLAS python plot package by running ```pip install atlasplots```
- Initialise ```source HistMaker/setup.sh```
- Submit jobs by running ```./HistMaker/Processing/Scripts/mWScripts/mWscript_doAllNominal.sh``` and ```./HistMaker/Processing/Scripts/mWScripts/mWscript_doAllQCD.sh```. [This is not necessary if you use an official production. Just set the right path.]
- Adapt the path, channel and CME in the shell script with ```vim doPlots.sh```
- Additionally choose the ptym reweightings that you want to plot by changing the lists ```array_ptym_X``` and ```indices```.
- Execute the plotting routine with  ```source doPlots.sh```
- (Optional) If you have results for all channels and pdflatex installed you can use ```pdflatex PDF_book.tex``` to generate a book of plots.
