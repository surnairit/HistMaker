#!/usr/bin/env python3

import os
import sys
import subprocess


def extract_tag(filename):
    """
    Extract the rXXXXX tag from a filename robustly.
    """
    parts = filename.split('_')
    for part in parts:
        if part.startswith('r'):
            tag = part.split('.')[0]  # remove .root or other suffix
            if tag[1:].isdigit():
                return tag
    return None


def strip_tag(filename):
    """
    Return filename with rXXXXX tag removed for matching purposes.
    """
    tag = extract_tag(filename)
    if tag:
        return filename.replace(f"_{tag}", "")
    return filename


def merge_root_files(main_dir, output_dir=None, analysis="WmassAnalysis", process="wplusenu"):
    dir17 = os.path.join(main_dir, f'{analysis}_{process}_MC_17_13TeV/')
    dir18 = os.path.join(main_dir, f'{analysis}_{process}_MC_18_13TeV/')
    outdir = os.path.join(output_dir, f'{analysis}_{process}_MC_13TeV')

    print("dir17 : ", dir17)
    print("dir18 : ", dir18)
    print("outdir : ", outdir)

    if os.path.exists(dir17) and os.path.exists(dir18):
        os.makedirs(outdir,exist_ok=True)
    else:
        return
    
    for subdir, dirs, files in os.walk(dir17):
        rel_path = os.path.relpath(subdir, dir17)
        subdir18 = os.path.join(dir18, rel_path)
        out_subdir = os.path.join(outdir, rel_path)

        if not os.path.exists(out_subdir):
            os.makedirs(out_subdir)

        if not os.path.exists(subdir18):
            print(f"Warning: {subdir18} does not exist. Skipping.")
            continue

        print("Checking : ", subdir)

        files17 = [f for f in os.listdir(subdir) if f.endswith('.root')]
        files18 = [f for f in os.listdir(subdir18) if f.endswith('.root')]

        # Create stripped file dictionaries for easy comparison
        stripped17 = {strip_tag(f): f for f in files17}
        stripped18 = {strip_tag(f): f for f in files18}

        all_keys = set(stripped17.keys()).union(set(stripped18.keys()))

        missing_in_18 = []
        missing_in_17 = []

        for key in all_keys:
            file17 = stripped17.get(key)
            file18 = stripped18.get(key)

            if file17 and file18:
                tag17 = extract_tag(file17)
                tag18 = extract_tag(file18)

                if not tag17 or not tag18:
                    print(f"Could not extract tag from {file17} or {file18}. Skipping.")
                    continue

                # Build output filename
                name_part, ext = os.path.splitext(file17)
                if f"_{tag17}" in name_part:
                    name_part_replaced = name_part.replace(f"_{tag17}", f"_{tag17}_{tag18}")
                else:
                    name_part_replaced = f"{name_part}_{tag17}_{tag18}"

                out_file = f"{name_part_replaced}{ext}"

                path17 = os.path.join(subdir, file17)
                path18 = os.path.join(subdir18, file18)
                out_path = os.path.join(out_subdir, out_file)

                cmd = ["hadd", "-f", out_path, path17, path18]
                print(f"Merging:\n  {path17}\n  {path18}\n-> {out_path}")

                try:
                    subprocess.run(cmd, check=True)
                except subprocess.CalledProcessError as e:
                    print(f"Error merging {file17} and {file18}: {e}")

            elif file17 and not file18:
                missing_in_18.append(file17)
            elif file18 and not file17:
                missing_in_17.append(file18)

        if missing_in_18:
            print(f"Files in 17 but missing in 18 for {rel_path}:")
            for f in missing_in_18:
                print(f"  {f}")
        if missing_in_17:
            print(f"Files in 18 but missing in 17 for {rel_path}:")
            for f in missing_in_17:
                print(f"  {f}")
        if not missing_in_18 and not missing_in_17:
            print(f"✅ 17 and 18 have the same files in {rel_path}.")


def merge_data(main_dir, output_dir=None, analysis="WmassAnalysis", process="wplusenu"):
    """
    Merge data17 and data18 files in WmassAnalysis_wplusenu_DATA_13TeV folder.
    """
    data_dir = os.path.join(main_dir, f'{analysis}_{process}_DATA_13TeV/')
    outdir = os.path.join(output_dir, f'{analysis}_{process}_DATA_13TeV/')

    if not os.path.exists(data_dir):
        return

    if not os.path.exists(outdir):
        os.makedirs(outdir)

    for subdir, dirs, files in os.walk(data_dir):
        rel_path = os.path.relpath(subdir, data_dir)
        out_subdir = os.path.join(outdir, rel_path)

        if not os.path.exists(out_subdir):
            os.makedirs(out_subdir)

        files_root = [f for f in files if f.endswith('.root')]
        data17 = next((f for f in files_root if 'data17' in f), None)
        data18 = next((f for f in files_root if 'data18' in f), None)

        if not data17 or not data18:
            print(f"Skipping {subdir}: missing data17 or data18 file.")
            continue

        out_file = data17.replace('data17', 'data17_18')
        out_path = os.path.join(out_subdir, out_file)

        path17 = os.path.join(subdir, data17)
        path18 = os.path.join(subdir, data18)

        cmd = ["hadd", "-f", out_path, path17, path18]
        print(f"Merging data files:\n  {path17}\n  {path18}\n-> {out_path}")

        try:
            subprocess.run(cmd, check=True)
        except subprocess.CalledProcessError as e:
            print(f"Error merging data files in {subdir}: {e}")


if __name__ == "__main__":
    if len(sys.argv) != 6:
        print("Usage: python mergeMC_13TeV.py <main_dir> <output_dir> <analysis_type> <decay> <isMC>")
        sys.exit(1)

    main_dir = sys.argv[1]
    output_dir = sys.argv[2]
    analysis_type = sys.argv[3]
    decay = sys.argv[4]
    isMC = sys.argv[5]

    if not os.path.isdir(main_dir):
        print(f"Error: main_dir '{main_dir}' does not exist")
        sys.exit(2)

    if not os.path.isdir(output_dir):
        print(f"Warning: output_dir '{output_dir}' does not exist, attempting to create it...")
        os.makedirs(output_dir, exist_ok=True)

    if isMC == "MC":
        merge_root_files(main_dir, output_dir, analysis_type, decay)
    else:
        merge_data(main_dir, output_dir, analysis_type, decay)
