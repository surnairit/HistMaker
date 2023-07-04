# Source files to compile (without suffix)
FILES := EventLoop CutManager ConfigTool Selector ElectronSelector MuonSelector EventSelector HistManager TransientTree TruthSelector MultiJetModules MiniTreeSysNameGetter JetSelector

# Header files to use for dictionary generation
# In this module: is the same as FILES
DICTFILES := LinkDef
DICT_AUXFILES := TLorentzVector.h TCut.h map.h 

# Executable files
PROGRAMS := HistMaker

NEEDS_ROOT := yes
