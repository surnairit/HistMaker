# Source files to compile (without suffix)                                                                                                                                                                         
FILES := UserBase UserAnalysis Example RecoilCalibHistos MicroTreeMaker TruthAnalysis CosThetaStar PhiCS

# Header files to use for dictionary generation                                                                                                                                                                      
# In this module: is the same as FILES                                                                                                                                                                               
DICTFILES :=
DICT_AUXFILES :=
# Executable files                                                                                                                                                                                                   
PROGRAMS := runMJ

NEEDS_ROOT := yes
