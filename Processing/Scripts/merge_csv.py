import glob, os, sys
from argparse import ArgumentParser

parser = ArgumentParser()
parser.add_argument('inputs', nargs='+', help='Input CSV files to be merged')
parser.add_argument('output', type=str, help='File name for the output merged CSV')
args = parser.parse_args()

# Define the output file
output_file = args.output

# The output should not exist
if os.path.isfile(output_file):
    print(f"ERROR: the specified output file ({output_file}) already exists.")
    parser.print_usage()
    sys.exit(1)

# Get all CSV files in the current directory
csv_files = []
for i in args.inputs:
    r = glob.glob(i)
    for f in r:
        csv_files.append(f)

# Open the output file for writing
with open(output_file, 'w') as outfile:
    # Write the header from the first file
    with open(csv_files[0], 'r') as infile:
        header = infile.readline()
        outfile.write(header)

    # Append the contents of all files except the header
    for csv_file in csv_files:
        with open(csv_file, 'r') as infile:
            next(infile)  # Skip the header line
            for line in infile:
                outfile.write(line)
