#!/bin/env python3

import argparse

parser = argparse.ArgumentParser()
parser.add_argument("--onlynew", default=False, action='store_true', 
   help="Only print configuration keys not already in $WZDIR/Processing/README.md")

args = parser.parse_args()

allFuncs = {"getIntParam": "int", 
        "getIntParm_0": "int", 
        "getBoolParam": "bool", 
        "getFloatParam": "float", 
        "getDoubleParam": "double", 
        "getStringParam": "string", 
        "getPathParam": "path", 
        "getIntParamVec": "int", 
        "getFloatParamVec": "float", 
        "getStringParamVec": "string"}

allKeys = {}

import os,sys

for current_dir, subdirs, files in os.walk( '.' ):
    #  # Current Iteration Directory
    #  print( current_dir )

    #  # Directories
    #  for dirname in subdirs:
    #      print( '\t' + dirname )

    #  # Files
    for filename in files:
        #  print( '\t' + filename )

        # only parse .cxx and .h files
        filename = filename.strip()
        if not (filename[-4:]==".cxx" or filename[-2:]==".h"):
                continue

        # skip the ConfigTool itself...
        if "ConfigTool" in filename:
            continue

        lines = []
        with open(current_dir+'/'+filename) as f:
            lines = f.readlines()

        # look for configuration keys
        for l in lines:
            l = l.strip()
            if len(l)==0:
                continue
            for f, t in allFuncs.items():
                if f in l:
                    # get they key
                    #  print(f, l)
                    key = l.split(f)[1].strip()
                    #  print(key)
                    key = key.split('"')[1].strip()
                    #  print(key)

                    # if this is the first time we see this key: add it to the list
                    if not key in allKeys.keys():
                        allKeys[key] = {"type": allFuncs[f], "occurrences": set()}

                    # record where we found this key
                    allKeys[key]["occurrences"].add(current_dir+'/'+filename)

                    break

# now print what we found
wzdir = os.getenv("WZDIR")
current_readme = []
with open(wzdir+'/README.md') as f:
   current_readme = f.readlines()

for key, val in allKeys.items():
    # check if we already knew this
    found = False
    if args.onlynew:
       for l in current_readme:
          if "**"+key+"**" in l:
             found = True
             break
    # print (if not found, or if not asking only for new conf keys)
    if not found or not args.onlynew:
       print('* **' + key + "** (" + val["type"] + '):')
       print("    * Description:")
       print("    * Found in: ", end='')
       s = str(val["occurrences"])
       s = s.replace('./', '').replace("'", "").replace("{","").replace("}","")
       print(s)

