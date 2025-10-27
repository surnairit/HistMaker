#!/usr/bin/env python3

import os
import sys
import argparse
import subprocess
import glob
import re
from pathlib import Path
import yaml

class Colors:
    RED = '\033[91m'
    GREEN = '\033[92m'
    YELLOW = '\033[93m'
    BLUE = '\033[94m'
    MAGENTA = '\033[95m'
    CYAN = '\033[96m'
    WHITE = '\033[97m'
    BOLD = '\033[1m'
    END = '\033[0m'  # Reset

def colored_print(message, color=""):
    """Print with ANSI color codes"""
    if sys.stdout.isatty():  # Only use colors if output is to terminal
        print(f"{color}{message}{Colors.END}")
    else:
        print(message)

def run_hadd(target, inputs, parallel_jobs=4, force=False):
    """Run hadd command with given inputs and target"""
    cmd = ['hadd']
    if force:
        cmd.append('-f')
    else:
        if os.path.exists(target):
            colored_print(f"Target {target} already exists, skipping", Colors.RED)
            return True
    cmd.extend(['-j', str(parallel_jobs)])
    cmd.append(target)
    cmd.extend(inputs)

    colored_print(f"Running hadd with target {target}", Colors.GREEN + Colors.BOLD)
    # colored_print(f"Command: {' '.join(cmd)}")

    try:
        result = subprocess.run(cmd, check=True, capture_output=True, text=True)
        # colored_print(f"Successfully created {target}", Colors.GREEN)
        return True
    except subprocess.CalledProcessError as e:
        colored_print(f"Error running hadd: {e}", Colors.RED)
        print(f"Stdout: {e.stdout}")
        print(f"Stderr: {e.stderr}")
        return False

def hadd_sample_splits(sample_dir):
    """Merge split files for each unique sample"""
    sample_dir = Path(sample_dir)
    
    if not sample_dir.exists():
        print(f"Directory {sample_dir} does not exist")
        return
    
    # Find all .root files
    root_files = list(sample_dir.glob("*.root"))
    if not root_files:
        print(f"No ROOT files found in {sample_dir}")
        return
    
    # Extract unique sample names (removing _N.root suffix)
    unique_samples = set()
    pattern = re.compile(r'_\d+\.root$')
    
    for file_path in root_files:
        filename = file_path.name
        # Remove incrementing _N.root suffix
        base_name = pattern.sub('', filename)
        unique_samples.add(base_name)

    colored_print(f"Found {len(unique_samples)} unique samples in {sample_dir}", Colors.BLUE)

    # Create merged_samples directory
    merged_dir = sample_dir / "merged_samples"
    merged_dir.mkdir(exist_ok=True)
    
    # Merge each unique sample
    for base_name in sorted(unique_samples):
        # Find all files matching this base name with _N.root pattern
        pattern_files = list(sample_dir.glob(f"{base_name}_*.root"))
        
        if pattern_files == []:
            colored_print(f"No files found for sample {base_name}", Colors.RED)
            continue

        target_file = merged_dir / f"{base_name}.root"
        input_files = [str(f) for f in pattern_files]
        run_hadd(str(target_file), input_files)

def hadd_sample_types(sample_dir, categories):
    """Merge files for each unique sample type. Load categories from yaml"""
    sample_dir = Path(sample_dir)

    # Create merged_categories directory
    categories_dir = sample_dir / "merged_categories"
    categories_dir.mkdir(exist_ok=True)

    # Merge files for each category
    for category, samples in categories.items():
        # Aggregate file paths by globbing for DSIDs
        pattern_files = []
        for s in samples:
            files = sample_dir.glob(f"*{s}*.root")
            pattern_files.extend(str(f) for f in files)
        if pattern_files == []:
            colored_print(f"No files found for category {category}", Colors.RED)
            continue
        target_file = categories_dir / f"{category}.root"
        run_hadd(str(target_file), pattern_files)

def hadd_supergroups(sample_dir, supergroups):
    """Merge background groups for each unique sample type"""
    sample_dir = Path(sample_dir)

    # Create merged_categories directory
    categories_dir = sample_dir / "merged_categories"
    categories_dir.mkdir(exist_ok=True)

    # Merge files for each background group
    for group, categories in supergroups.items():
        # Aggregate file paths by globbing for DSIDs
        pattern_files = []
        for c in categories:
            files = categories_dir.glob(f"{c}.root")
            pattern_files.extend(str(f) for f in files)
        if pattern_files == []:
            colored_print(f"No files found for background group {group}", Colors.RED)
            continue
        target_file = categories_dir / f"{group}.root"
        run_hadd(str(target_file), pattern_files)

def hadd_samples_to_total(sample_dir):
    """Merge all samples into a total file"""
    sample_dir = Path(sample_dir)
    merged_samples_dir = sample_dir / "merged_samples"
    
    if not merged_samples_dir.exists():
        print(f"Merged samples directory {merged_samples_dir} does not exist")
        return
    
    # Find all merged sample files
    sample_files = list(merged_samples_dir.glob("*.root"))
    
    if not sample_files:
        print(f"No merged sample files found in {merged_samples_dir}")
        return
    
    # Create merged_categories directory
    categories_dir = sample_dir / "merged_categories"
    categories_dir.mkdir(exist_ok=True)
    
    # Merge all samples into total
    target_file = categories_dir / "total.root"
    input_files = [str(f) for f in sample_files]
    run_hadd(str(target_file), input_files)

def process_channel_directory(channel_dir, categories, supergroups):
    hadd_sample_splits(channel_dir)
    hadd_sample_types(channel_dir, categories)
    hadd_supergroups(channel_dir, supergroups)
    hadd_samples_to_total(channel_dir)

def combine_years(output_dir, nominal_dirs):
    """Combine nominal directories for different years"""

    output_dir = Path(output_dir)
    output_dir.mkdir(exist_ok=True)
    output_nominal_dir = output_dir / "Nominal"
    output_nominal_dir.mkdir(exist_ok=True)

    output_merged_category_dir = output_nominal_dir / "merged_categories"
    output_merged_category_dir.mkdir(exist_ok=True)

    category_path = nominal_dirs[0] / "merged_categories"

    # Go through all files in the nominal directories
    category_files = [str(f.name) for f in category_path.glob("*.root")]

    for c in category_files:
        target = str(output_merged_category_dir / c)
        sources = [str(n / "merged_categories" / c) for n in nominal_dirs]
        run_hadd(target, sources)

def hadd_channel(workdir, lep, energy, categories, supergroups):
    """Process a specific lepton channel and energy"""
    workdir = Path(workdir)
    colored_print(f"Processing decay channel {lep} {energy}TeV", Colors.YELLOW)

    # Process DATA
    data_pattern = f"*_{lep}_DATA_{energy}TeV"
    data_dirs = list(workdir.glob(data_pattern))
    
    for data_dir in data_dirs:
        nominal_dir = data_dir / "Nominal"
        if nominal_dir.exists():
            colored_print(f"Processing DATA: {nominal_dir}", Colors.YELLOW)
            process_channel_directory(nominal_dir, categories, supergroups)
    
    # Process MC
    if energy == 5:
        # 5 TeV MC
        mc_pattern = f"*_{lep}_MC_{energy}TeV"
        mc_dirs = list(workdir.glob(mc_pattern))
        
        for mc_dir in mc_dirs:
            nominal_dir = mc_dir / "Nominal"
            if nominal_dir.exists():
                colored_print(f"Processing MC: {nominal_dir}", Colors.YELLOW)
                process_channel_directory(nominal_dir, categories, supergroups)
    else:
        # 13 TeV MC (separate Y17 and Y18)
        for year in ['Y17', 'Y18', '17', '18']:
            mc_pattern = f"*_{lep}_MC_{year}_{energy}TeV"
            mc_dirs = list(workdir.glob(mc_pattern))
            
            for mc_dir in mc_dirs:
                nominal_dir = mc_dir / "Nominal"
                if nominal_dir.exists():
                    colored_print(f"Processing MC {year}: {nominal_dir}", Colors.YELLOW)
                    process_channel_directory(nominal_dir, categories, supergroups)

        mc_pattern = f"*_{lep}_MC_*_{energy}TeV"
        mc_dirs = list(workdir.glob(mc_pattern))
        # Take the first path in mc_dirs, remove the Y17 part and take it as the output directory name
        output_dir = str(mc_dirs[0]).replace(f"_Y17_", "_").replace(f"_Y18_", "_").replace(f"_17_", "_").replace(f"_18_", "_")
        nominal_dirs = [mc_dir / "Nominal" for mc_dir in mc_dirs]
        colored_print(f"Processing MC: {nominal_dirs}", Colors.YELLOW)
        combine_years(output_dir, nominal_dirs)

def main():
    parser = argparse.ArgumentParser(
        description="Python script to replicate hadd_batchjobs.sh functionality",
        formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument('-o', '--output-dir', required=True,
                       help='Output directory containing the batch job results')
    parser.add_argument('--decaychannels', nargs='+', default=['zee', 'zmumu'],
                       choices=['zee', 'zmumu', 'wminusenu', 'wplusenu', 'wminusmunu', 'wplusmunu'],
                       help='Lepton channels to process')
    parser.add_argument('--energies', nargs='+', type=int, default=[5, 13],
                       choices=[5, 13],
                       help='Center-of-mass energies to process (TeV)')
    parser.add_argument('--categoriesyaml', default='categories.yaml',
                       help='Path to the categories YAML file')
    parser.add_argument('--supergroupsyaml', default='supergroups.yaml',
                       help='Path to the supergroups YAML file')

    args = parser.parse_args()
    
    workdir = Path(args.output_dir)
    if not workdir.exists():
        colored_print(f"Error: Output directory {workdir} does not exist", Colors.RED)
        sys.exit(1)

    # Load yaml file from path categories_yaml
    with open(args.categoriesyaml) as f:
        categories = yaml.safe_load(f)

    with open(args.supergroupsyaml) as f:
        supergroups = yaml.safe_load(f)

    colored_print(f"Processing directory: {workdir}", Colors.BLUE)
    colored_print(f"Decay Channels: {args.decaychannels}", Colors.BLUE)
    colored_print(f"Energies: {args.energies} TeV", Colors.BLUE)
    print()
    
    # Process each decay channel and energy combination
    for decaychannel in args.decaychannels:
        for energy in args.energies:
            hadd_channel(workdir, decaychannel, energy, categories, supergroups)
            print()
    
if __name__ == "__main__":
    main()