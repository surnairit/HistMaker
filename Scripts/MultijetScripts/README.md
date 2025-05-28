## Multijet Scripts for a W mass analysis

# Basic Usage

- Start by setting up the HistMaker repository:

```ruby
cd /Your/Path/to/HistMaker
source setup.sh
cd Scripts/MultijetScripts
```
- You should use an official production which van be found in ```/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/```. If you want to produce your own version of these histograms see instrutions at the end of this README.

- Modify the file ```initial.sh``` to include the correct path, channels and sqrts. The possible variables are given in the default file. Your result should be something like

```ruby
samplepath="/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v..."
array_ch=(wplusenu wplusenu wminusmunu wplusmunu) 
array_sqrt=(5 13)
array_var=(met mT Pt) 
```

- Execute the file via

```ruby
source initial.sh
```

- Perform the MJ estimation including the fits:

```ruby
cd Merge
source merge.sh
cd ../MJfit/
source fitMJ.sh
cd ../MJplot/
source plotMJ.sh
cd ..
```

- The calculated MJ distributions can be accessed in ```MJplot/XTeV/Wchannel.root```.





# Advanced Usage (use your own production)

- Adapt the HistMaker MJ production script with the usual HistMaker settings at

```ruby
cd /Processing/Scripts/
vim mWScripts/mWscript_MJ.sh
```

- Submit Jobs via 

```ruby
source mWScripts/mWscript_MJ.sh
```

- Perform an ```hadd``` procedure in the HistMaker outputs by using 

```ruby
source FirstMerge.sh /Path/to/your/outputs
```

- This is now a suitable input for the merge/fit/plot algorithm described above.





This code structure was provided by Zhibo Wu.
In case of any questions just drop me a message: mathias.josef.backes@cern.ch