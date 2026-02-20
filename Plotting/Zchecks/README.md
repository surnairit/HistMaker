
# Z Checks Instructions

- Install the ATLAS python plot package by running ```pip install atlasplots```
- Initialise ```source HistMaker/setup.sh```
- Submit jobs by running ```source  HistMaker/Processing/Scripts/mWScripts/mWscript_Zchecks.sh```. [This is not necessary if you use an official production. Just set the right path.]
- Adapt the path, channel and CME in the shell script with ```vim doPlots.sh```
- The option ```-r``` in the python scripts includes the systematic uncertainties. All the necessary files need to be in the official production (only after v20261201).
- You can specify the histograms that you want to plot, for a more extensive check of the hadronic recoil you can also set ```extensive_recoil_plots="true"```.
- Execute the plotting routine with  ```source doPlots.sh```
- (Optional) If you have results for all channels and pdflatex installed you can use ```pdflatex ../Z_book.tex``` and ```pdflatex ../RCC_book.tex``` inside your folder ```Results``` to generate a book of plots.