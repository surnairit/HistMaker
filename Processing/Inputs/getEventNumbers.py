#!/usr/bin/env /usr/bin/python

import uproot as ur
import os
import time


def getentries(filename, treename="tr", nretry=5, delay=2):
    """
    Return the number of entries for tree in filename with retry logic.

    Parameters:
        filename (str): The path to the file.
        treename (str): The name of the tree within the file. Default is "tr".
        nretry (int): Number of times to retry opening the file. Default is 3.
        delay (float): Delay between retries in seconds. Default is 2.

    Returns:
        int: The number of entries in the tree, or 0 if the file cannot be opened.
    """
    for attempt in range(nretry):
        try:
            with ur.open(filename) as file:
                if not treename in file:
                    return 0
                tr = file[treename]
                return tr.num_entries
        except OSError as e:
            print(f"Error opening {filename}! Attempt {attempt + 1} failed: {e}")
            if attempt < nretry - 1:
                time.sleep(delay)
    return 0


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
            with open(aaa) as file_aaa:
                for bbb in file_aaa:
                    bbb = bbb.replace('\n', '')
                    if bbb[-5:] != ".root":
                        continue
                    nevt = getentries(bbb, "treeAnaWZ")
                    ntot = ntot + nevt
                    print(f'{bbb} : {nevt}')
                print(f'--> Total : {ntot}')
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
