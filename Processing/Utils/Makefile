ROOTCFLAGS := $(shell root-config --cflags)

all: AiMoments.o TLVUtils.o

%.o: %.cxx
	@echo "compiling $(notdir $<)"
	@gcc -c -g $(ROOTCFLAGS) $<

clean:
	@rm -f *.o
