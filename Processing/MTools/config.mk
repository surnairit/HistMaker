CXXPDF := -I${PDFDIR}/include -I../MWDetectorResponse

OPTFLAGS   := ${CXXPDF} -g -Wall -Wextra -pipe -Wno-deprecated
LIBRARYNAME := WMass

ROOT_EXTRA_LIBS := -lTreePlayer -lFoam -lRooFit -lRooFitCore -lXMLIO -lXMLParser -lMathMore -lProof -lPyROOT -lTMVA 
