#!/bin/bash

#
# This script is called from the main Makefile to generate makefile
# bits for each of the modules (those of the subdirectories that
# contain a config.mk file). Those are the files gen.mk and dictgen.mk
# (rules for the ROOT dictionary generation).
#
#    This program is free software: you can redistribute it and/or modify
#    it under the terms of the GNU General Public License as published by
#    the Free Software Foundation, either version 3 of the License, or
#    (at your option) any later version.
#
# Author: P.F. Giraud
#

modules=$*

function makegen
{
    mod=$1
    cat >> gen.mk <<EOF

# module.mk appends to FILES and DICTFILES
FILES :=
DICTFILES :=
DICT_AUXFILES :=
USEWILDCARD :=
PROGRAMS :=

THISMODULE := ${mod}

# including the module.mk file
-include \$(patsubst %, %/module.mk,${mod})
-include \$(patsubst %, %/pfgct/module.mk,${mod})

ifdef USEWILDCARD
  FILES := \$(patsubst ${mod}/%,%,\$(basename \$(wildcard \$(patsubst %,${mod}/%,\$(FILES)))))
endif

# appending the values found in FILES to the variable SRC
SRC += \$(patsubst %,${mod}/%,\$(FILES))

# all subdirectories for this given set of FILES
SUBDIRS := \$(sort ${mod} \$(dir \$(patsubst %,${mod}/%,\$(FILES))))

# put these subdirectories in the INCLUDEFLAGS
INCLUDEFLAGS += \$(patsubst %, -I%, \$(SUBDIRS))
#INCLUDEFLAGS += \$(patsubst %, -I\$(MODDIR)/%, \$(SUBDIRS))

# appending the values found in DICTFILES to DICTH_modulename
DICTAUXH_${mod} := \$(foreach i, \$(patsubst %,%,\$(DICT_AUXFILES)), \$(i))
DICTH_${mod} := \$(foreach i, \$(patsubst %,${mod}/%,\$(DICTFILES)), \$(wildcard \$(i).h) \$(wildcard \$(i).hh))
# if dict header files exist, append to variable SRC
ifneq (\$(DICTH_${mod}),)
SRC += ${mod}/dict_\$(notdir ${mod})

endif

PROG += \$(patsubst %,\$(BINDIR)/%,\$(notdir \$(PROGRAMS)))

# appending the values found in FILES to the variable SRC
PROGSRC += \$(patsubst %,${mod}/%,\$(PROGRAMS))

${mod}_PROGDIRS := \$(sort \$(dir \$(PROGRAMS)))

# make sure the output directories are there
__dummy := \$(shell mkdir -p \$(DEPDIR)/${mod} \$(OBJDIR)/${mod})
__dummy := \$(shell mkdir -p \$(patsubst %,\$(DEPDIR)/%,\$(SUBDIRS)))
__dummy := \$(shell mkdir -p \$(patsubst %,\$(OBJDIR)/%,\$(SUBDIRS)))
#__dummy := \$(shell mkdir -p \$(patsubst %,\$(MODDIR)/%,\$(SUBDIRS)))

# a couple of rules to copy executable files correctly
\$(BINDIR)/%: \${OBJDIR}/${mod}/%.bin
	cp \$^ \$@

\$(BINDIR)/%: ${mod}/bin/%
	cp \$^ \$@

define ${mod}_PROGRAM_template
\$(BINDIR)/%: \${OBJDIR}/${mod}/\$(1)/%.bin
	cp \$\$^ \$\$@
endef

\$(foreach sd,\$(${mod}_PROGDIRS),\$(eval \$(call ${mod}_PROGRAM_template,\$(sd))))

${mod}/%SK.cc ${mod}/%.hh: ${mod}/idl/%.idl
	omniidl \$(OMNICORBAFLAGS) -C${mod} -bcxx \$^

EOF
}

function makedictgen
{
    mod=$1
    cat >> dictgen.mk <<EOF
${mod}/dict_\$(notdir ${mod}).cc: \$(DICTH_${mod})
	@echo "Generating dictionary \$@..."
	@\$(ROOTCINT) -f \$@ -c -p \$(filter -I% -D%,\$(CXXFLAGS)) \$(DICTAUXH_${mod}) \$^
EOF
}

rm -f gen.mk dictgen.mk

for i in $modules; do
    makegen $i
    makedictgen $i
done
