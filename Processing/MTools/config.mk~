CXXPDF := -I${PDFDIR}/include -I../MWDetectorResponse
LIBPDF := -L${PDFDIR}/lib -lLHAPDF

OPTFLAGS   := ${CXXPDF} -g -Wall -Wextra -pipe 
LIBRARYNAME := WMass

ROOT_EXTRA_LIBS := -lTreePlayer -lFoam -lRooFit -lRooFitCore -lXMLIO -lXMLParser -lMathMore -lProof -lPyROOT ${LIBPDF} -lTMVA 
