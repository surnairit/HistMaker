#!/usr/bin/env /usr/bin/python

import uproot as ur
import os


def getentries(filename, treename="tr"):
    """Return the number of entries for tree in filename"""
    # print(filename)
    with ur.open(filename) as file:
        if not treename in file:
            return 0
        tr = file[treename]
        return tr.num_entries


def getEventNumbers(listfile):
    """Update listfile, adding at the end of each line the corresponding number of events"""
    WZDIR = os.environ['WZDIR']
    lines_out = []  # what we will write to the output

    with open(listfile) as f_in:
        for aaa in f_in:
            # aaa contains a list of ROOT files
            aaa = aaa.replace('\n', '')
            ntot = 0
            print("\nInitial %s: %d" % (aaa, ntot))
            with open(WZDIR + '/Inputs/' + aaa) as file_aaa:
                for bbb in file_aaa:
                    bbb = bbb.replace('\n', '')
                    if bbb[-5:] != ".root":
                        continue
                    ntot = ntot + getentries(bbb, "treeAnaWZ")
            lines_out.append(aaa + ' ' + str(ntot) + '\n')

    # overwrite listfile with event numbers added
    with open(listfile, 'w') as f_out:
        for line in lines_out:
            f_out.write(line)


if __name__ == "__main__":
    import sys
    if len(sys.argv) != 2:
        print("ERROR expected exactly 1 argument (the list file)")
        sys.exit(0)
    getEventNumbers(sys.argv[1])
