import os, sys, textwrap, fileinput

InputSize = len(sys.argv)
TheName = ""


def DumpHelper():
    print( "" )
    print( "This macro should be used to create a user analysis skeleton derived from UserBase" )
    print( "Usage: python NewUserAnalysis.py AnalysisClassName (no suffxes)" )
    print( "" )
    return


def DumpCXX():
    TheCxxFile = open(TheName + ".cxx", "w")
    TheText = textwrap.dedent("""
#ifndef """ + TheName.upper() + """_CXX
#define """ + TheName.upper() + """_CXX

#include \"""" + TheName + """.h\"

""" + TheName + """::""" + TheName + """(MiniTreeMakerCommon* treeIn,
                                 TransientTree* treeOut,
                                 ConfigTool* config): UserBase(treeIn, treeOut, config) {

  m_AlgName = \"""" + TheName + """\";

}


bool """ + TheName + """::ExecuteBeforeSelection() {

  return true;

}


bool """ + TheName + """::ExecuteAfterSelection() {

  return true;

}


bool """ + TheName + """::ExecuteAfterSelectionFail() {

  return true;

}


bool """ + TheName + """::Initialize() {

  //Initialize your own histos.
  return true;

}


bool """ + TheName + """::Finalize() {

  //Uncomment to create the folder that correspondto your algo and then wrtie your own histos.
  //TDirectory* dir = gFile->mkdir( \"""" + TheName + """\" );
  //dir->cd();
  //gDirectory->pwd();
  return true;

}


#endif""")
    TheCxxFile.write(TheText)
    return


def DumpH():
    TheHFile = open(TheName + ".h", "w")
    TheText = textwrap.dedent("""
#ifndef """ + TheName.upper() + """_H
#define """ + TheName.upper() + """_H

#include \"MiniTreeMakerCommon.h\"
#include \"TransientTree.h\"
#include \"ConfigTool.h\"
#include \"UserBase.h\"

class """ + TheName + """ : public UserBase {
  
 public:
  """ + TheName + """(MiniTreeMakerCommon* treeIn,
                  TransientTree* treeOut,
                  ConfigTool* config);
  
  bool ExecuteBeforeSelection();  
  bool ExecuteAfterSelection();
  bool ExecuteAfterSelectionFail();
  bool Initialize(); 
  bool Finalize();
 
 private:
  //Define your histos here

};

#endif
""")
    TheHFile.write(TheText)
    return


def UpdateModuleMK():

    for Line in fileinput.input("module.mk", inplace=1):
        line = Line[:-1]
        if "FILES := UserBase" in line:
            print( line + " " + TheName )
            pass
        else:
            print( line )
            pass
        pass
    return


def UpdateUserAnalysis():

    #modify the .h to include this new class
    Hmodified = False
    for Line in fileinput.input("UserAnalysis.h", inplace=1):
        line = Line[:-1]
        if "#" not in line and not Hmodified:
            print( "#include \"" + TheName + ".h\"" )
            print( line )
            Hmodified = True
            pass
        else:
            print( line )
            pass
        pass

    CXXmodified = False
    for Line in fileinput.input("UserAnalysis.cxx", inplace=1):
        line = Line[:-1]
        if "else" in line and not CXXmodified:
            print( "  else if(name==\"" + TheName + "\")" )
            print( "    return (UserBase*) new " + TheName + "(treeIn, treeOut, config);" )
            print( line )
            CXXmodified = True
            pass
        else:
            print( line )
            pass
        pass

    return


try:
    TheName = sys.argv[1]
except:
    DumpHelper()
    sys.exit()
    pass

if InputSize != 2 or TheName == "-h" or TheName == "--help":
    DumpHelper()
    pass

DumpCXX()
DumpH()
# UpdateModuleMK()
UpdateUserAnalysis()
