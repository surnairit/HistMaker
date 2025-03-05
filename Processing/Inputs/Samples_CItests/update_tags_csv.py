import pandas as pd
import argparse, subprocess

parser = argparse.ArgumentParser()
parser.add_argument("input", type=str, help="Input CSV to parse")
args = parser.parse_args()

# Step 1: Read the CSV file
df = pd.read_csv(args.input)


def git_tag(c):
    try:
        return (subprocess.check_output(['git', 'describe', '--abbrev=0', '--always', '--tags', c]).decode('utf-8').strip())
    except:
        return ""


# Step 2: update tag column
df["latest tag"] = df["commit"].apply(git_tag)
df.to_csv(args.input, index=False)
