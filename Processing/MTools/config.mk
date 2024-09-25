CXXPDF := -I${PDFDIR}/include -I../MWDetectorResponse

CXXSPECIFIC   := ${CXXPDF} -ICorrections/onnx/include/
OPTFLAGS   := -g -Wall -Wextra -pipe -Wno-deprecated
LIBRARYNAME := WMass

ROOT_EXTRA_LIBS := -lTreePlayer -lFoam -lRooFit -lRooFitCore -lXMLIO -lXMLParser -lMathMore 

LIBS := -LCorrections/onnx/lib -lonnxruntime
