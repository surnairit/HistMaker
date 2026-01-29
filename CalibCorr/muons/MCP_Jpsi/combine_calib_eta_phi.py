import ROOT
from argparse import ArgumentParser

def merge_root_files(eta_file, phi_file, output_file):
    # Open the input files
    f_eta = ROOT.TFile.Open(eta_file, "READ")
    f_phi = ROOT.TFile.Open(phi_file, "READ")

    # Create the output file
    f_out = ROOT.TFile(output_file, "RECREATE")

    # Copy all histograms from file_eta.root to output.root
    for key in f_eta.GetListOfKeys():
        obj = key.ReadObj()
        obj.Write()

    # Copy all histograms from file_phi.root to output.root with _lvl2 suffix
    for key in f_phi.GetListOfKeys():
        obj = key.ReadObj()
        new_name = f"{obj.GetName()}_lvl2"
        obj.SetName(new_name)
        obj.Write()

    # Close all files
    f_eta.Close()
    f_phi.Close()
    f_out.Close()

if __name__ == "__main__":
    parser = ArgumentParser()
    # eta calibration (e.g. /sps/atlas/s/sgupta01/MuonCalibrationFit_eta2/calibr_params.root)
    parser.add_argument("input_eta", type=str, help="eta calibration")
    # phi calibration (e.g. /sps/atlas/s/sgupta01/MuonCalibrationFit_phi2/calibr_params.root)
    parser.add_argument("input_phi", type=str, help="phi calibration")
    # output file combining the two
    parser.add_argument("output", type=str, help="output file with combined calibration")
    args = parser.parse_args()

    eta_file = args.input_eta
    phi_file = args.input_phi
    output_file = args.output

    merge_root_files(eta_file, phi_file, output_file)
    print(f"Merged histograms saved to {output_file}")
