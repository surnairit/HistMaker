ROOTCFLAGS    = $(shell root-config --cflags)
ROOTLIBS      = $(shell root-config --libs)
ROOTGLIBS     = $(shell root-config --glibs)

CXX           = g++
CXXFLAGS      =-I$(ROOTSYS)/include -O -Wall -fPIC
LD            = g++
LDFLAGS       = -g
SOFLAGS       = -shared

CXXFLAGS     += $(ROOTCFLAGS)
LIBS          = $(ROOTLIBS)
GLIBS         = $(ROOTGLIBS)

OBJS          = skim.o skim_dict.o

skim: ${OBJS}
	$(CXX) -o $@ $(OBJS) $(CXXFLAGS) $(LIBS)

skim.o: skim.cxx skim.h
	$(CXX) -c $(CXXFLAGS) $(GDBFLAGS) $<

skim_dict.o: skim_dict.cpp
	$(CXX) -c $(CXXFLAGS) $(GDBFLAGS) $<

skim_dict.cpp: skim.h LinkDef.h
	rootcling $@ $^

# clean
clean:
	rm -f skim *~ *.o *.o~ *.pcm core skim_dict.cpp
