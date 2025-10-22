import ROOT
from argparse import ArgumentParser


def get_suffix(base_name, file_name):
    # Remove the common prefix and extension to get the suffix
    base_prefix = base_name.split('.')[0]
    file_prefix = file_name.split('.')[0]

    # remove the final part, which is either 'Data' or 'MC'
    base_prefix = '_'.join(base_prefix.split('_')[:-1])
    file_prefix = '_'.join(file_prefix.split('_')[:-1])

    if file_prefix.startswith(base_prefix):
        return file_prefix[len(base_prefix):]
    else:
        return ""


def merge_root_files(input_files, output_file):
    # Create a new TFile for writing
    output = ROOT.TFile.Open(output_file, "RECREATE")

    base_name = input_files[0]

    for file_name in input_files:
        # Open the input file
        input_file = ROOT.TFile.Open(file_name)
        if not input_file or input_file.IsZombie():
            print(f"Error opening file: {file_name}")
            continue

        # Get list of keys (histograms) from the file
        keys = input_file.GetListOfKeys()
        for key in keys:
            histo_name = key.GetName()

            # Get the suffix for this file
            suffix = get_suffix(base_name, file_name)

            if suffix:
                new_histo_name = f"{histo_name}_{suffix}"
            else:
                new_histo_name = histo_name

            # Get the histogram object
            histo = input_file.Get(histo_name)

            if histo and isinstance(histo, ROOT.TH1):
                # Rename the histogram
                histo.SetName(new_histo_name)

                # Write the histogram to the output file
                output.cd()
                histo.Write()

        input_file.Close()

    output.Close()
    print(f"Merged histograms written to {output_file}")


parser = ArgumentParser()
parser.add_argument('output', type=str, help='Output file with all variations for systematics')
parser.add_argument('inputs', nargs='+', type=str, help='Input files (Nominal, then systematic variations)')
args = parser.parse_args()

# List of input files
input_files = args.inputs

# Output file name
output_file = args.output

# Merge the files
merge_root_files(input_files, output_file)
