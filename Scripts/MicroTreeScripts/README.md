# Microtree copytree

**Basic usage:**

Copytree requires HistMaker output with MicroTree and MCLUMI options:

- Config Options:
```
# MicroTree Setup                                                                                                                                                                                                                            
USERANA_LIST    :       [MicroTreeMaker]
USERANA_SEL     :       WenuSelection
MICROTREE_BOSON         :       "W"
MICROTREE_SIGNAL        :       true
MCLUMI                  :       1
```

- Copytree arguments:
```
--inputfile:     [The HistMaker Output]
--outputfile:    [Name of Compressed Output]
--lumiscale:     [Luminosity to scale to in pb^-1]
```

With a HistMaker output of Wplusenu_13TeV_intermediate.root, copytree is ran like:

- Example Copytree Run- (limi 5TeV 258.4) :
```
python copytree.py --inputfile Wplusenu_13TeV_intermediate.root --outputfile Wplusenu_13TeV.root --lumiscale 146.6
```

