import re
from collections import defaultdict

# Patterns that represent the nominal configurations (strict match at line end)
strict_nominal_patterns = [
    "g1_0.5_as_118",
    "g1_0.5_as_0118",
    "g1_0.5_as_as118"
]

def extract_pdf_name(line):
    """
    Extract the PDF name and CME energy from a line.
    """
    match = re.match(r"DYTURBO_NNLL_([^_]+)_([0-9]+TeV)_", line)
    if match:
        return match.group(1), match.group(2).replace("TeV", "")
    else:
        return None, None

def is_strict_nominal(line):
    """
    Check if the line ends with an exact nominal pattern (no suffixes like _mb_mem1).
    """
    return any(line.endswith(pattern) for pattern in strict_nominal_patterns)

def split_by_pdf(input_filename):
    pdf_lines = defaultdict(list)

    with open(input_filename, 'r') as file:
        for line in file:
            line = line.strip()
            if not line or is_strict_nominal(line):
                continue  # Skip blank or strictly nominal lines
            pdf_name, cme = extract_pdf_name(line)
            if pdf_name and cme:
                pdf_lines[(pdf_name, cme)].append(line)

    for (pdf_name, cme), lines in pdf_lines.items():
        output_filename = f"qcd_sys{pdf_name}_{cme}TeV.txt"
        with open(output_filename, 'w') as outfile:
            outfile.write('\n'.join(lines) + '\n')
        print(f"Wrote {len(lines)} lines to {output_filename}")

############### Files generation ##############
split_by_pdf("qcd_sysnames_5TeV.txt")
split_by_pdf("qcd_sysnames_13TeV.txt")
