import re
import argparse
import os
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

# ======= Generic (non-MSHT) parsing (unchanged) =================================
_g1_as_regex = re.compile(
    r"g1_(?P<g1>[0-9]+(?:\.[0-9]+)?)_as_(?:(?:as)?)(?P<asdigits>[0-9]+)"
)

def parse_g1_as(line):
    """
    Parse g1 and alpha_s digits from a sysname line (generic, non-MSHT).

    Returns:
        (g1_float, as_int, as_digits_str) or (None, None, None) if not matched.
    Notes:
        - Accepts g1 like 0.3, 0.5, 0.7
        - Accepts as like 118, 0118, 01180, and 'as_as118' (digits captured as 118)
        - We keep the raw digits string so we don't lose leading zeros for display/consistency.
    """
    m = _g1_as_regex.search(line)
    if not m:
        return None, None, None
    g1 = float(m.group("g1"))
    as_digits_str = m.group("asdigits")         # keep leading zeros
    as_val = int(as_digits_str)                  # numeric for sorting
    return g1, as_val, as_digits_str

# ======= MSHT20nnlo-specific parsing ============================================

# g1_0.5_as_<token><num> then optional _m(b|c)_mem<num>
# Examples:
#   g1_0.5_as_mem12
#   g1_0.5_as_as118
#   g1_0.5_as_as118_mb_mem1
#   g1_0.5_as_as118_mc_mem8
_msht_g1_as_regex = re.compile(
    r"g1_(?P<g1>[0-9]+(?:\.[0-9]+)?)_as_(?P<as_token>[A-Za-z]+)(?P<as_num>[0-9]+)(?P<rest>.*)$"
)

_msht_mbmc_regex = re.compile(
    r"_(?P<tag>m[bc])_mem(?P<mem>[0-9]+)\b"
)

def msht_parse(line):
    """
    Parse an MSHT20nnlo line into sortable components.

    Returns:
        {
          'line': original line,
          'g1': float,
          'as_num': int,                  # XX from as_ZZXX
          'as_key': (as_token, as_num),   # full AS identity for step (2)
          'mbmc_tag': '', 'mb', or 'mc',  # '' if none
          'mbmc_mem': int or None,        # mem number if present
        }
      or None if can't parse.
    """
    m = _msht_g1_as_regex.search(line)
    if not m:
        return None
    g1 = float(m.group("g1"))
    as_token = m.group("as_token")
    as_num = int(m.group("as_num"))
    rest = m.group("rest") or ""

    mbmc_tag = ''
    mbmc_mem = None
    m2 = _msht_mbmc_regex.search(rest)
    if m2:
        mbmc_tag = m2.group("tag")  # 'mb' or 'mc'
        mbmc_mem = int(m2.group("mem"))

    return {
        'line': line,
        'g1': g1,
        'as_num': as_num,
        'as_key': (as_token, as_num),
        'mbmc_tag': mbmc_tag,
        'mbmc_mem': mbmc_mem,
    }

def msht_variation_order(lines):
    """
    MSHT20nnlo specific ordering:

      Category 1 (central αs): as_token == 'as' and no mb/mc
        - Group by as_num, within each group sort by g1 ascending.

      Category 2 (mem-like): as_token != 'as' and no mb/mc
        - For fixed g1: sort by as_num ascending.

      Category 3 (members): any with mb/mc
        - For fixed g1 and as_key: '' (none) < 'mb' < 'mc'; within each, mem ascending.

      Finally append any unparsable in original order.
    """
    orig_idx = {ln: i for i, ln in enumerate(lines)}

    parsed = []
    unparsable = []
    for ln in lines:
        info = msht_parse(ln)
        if info is None:
            unparsable.append(ln)
        else:
            parsed.append(info)

    # Partition into categories
    central = [d for d in parsed if d['as_key'][0].lower() == 'as' and d['mbmc_tag'] == '']
    memlike = [d for d in parsed if d['as_key'][0].lower() != 'as' and d['mbmc_tag'] == '']
    members = [d for d in parsed if d['mbmc_tag'] != '']

    used = set()
    ordered = []

    def tag_rank(tag):
        return {'': 0, 'mb': 1, 'mc': 2}.get(tag, 99)

    # --- 1) Central αs first: group by as_num, then sort by g1 ---
    from itertools import groupby
    central_sorted = sorted(central, key=lambda d: (d['as_num'], d['g1'], orig_idx[d['line']]))
    for _, grp in groupby(central_sorted, key=lambda d: d['as_num']):
        block = sorted(list(grp), key=lambda d: (d['g1'], orig_idx[d['line']]))
        for d in block:
            if d['line'] not in used:
                ordered.append(d['line'])
                used.add(d['line'])

    # --- 2) mem-like next: for each g1, sort by as_num ---
    # group by g1
    by_g1 = defaultdict(list)
    for d in memlike:
        by_g1[d['g1']].append(d)
    for g1_val in sorted(by_g1.keys()):
        block = by_g1[g1_val]
        block_sorted = sorted(block, key=lambda d: (d['as_num'], orig_idx[d['line']]))
        for d in block_sorted:
            if d['line'] not in used:
                ordered.append(d['line'])
                used.add(d['line'])

    # --- 3) mb/mc members last: for each g1 & as_key, sort by tag then mem ---
    by_g1_as = defaultdict(list)
    for d in members:
        by_g1_as[(d['g1'], d['as_key'])].append(d)
    for (g1_val, as_key) in sorted(by_g1_as.keys(), key=lambda k: (k[0], k[1][1], k[1][0])):
        block = by_g1_as[(g1_val, as_key)]
        block_sorted = sorted(
            block,
            key=lambda d: (tag_rank(d['mbmc_tag']),
                           d['mbmc_mem'] if d['mbmc_mem'] is not None else 10**9,
                           orig_idx[d['line']])
        )
        for d in block_sorted:
            if d['line'] not in used:
                ordered.append(d['line'])
                used.add(d['line'])

    # Append any leftovers (including unparsable) in original order
    for ln in sorted([ln for ln in lines if ln not in used], key=lambda s: orig_idx[s]):
        ordered.append(ln)

    # De-dup safeguard
    seen = set()
    final = []
    for ln in ordered:
        if ln not in seen:
            final.append(ln)
            seen.add(ln)
    return final

# ======= Generic ordering (unchanged) ===========================================
def smart_variation_order(lines, pdf_name=None):
    """
    Implement the requested 'down/up' ordering for generic PDFs,
    and MSHT20nnlo-special logic when pdf_name == 'MSHT20nnlo'.
    """
    if pdf_name == "MSHT20nnlo":
        return msht_variation_order(lines)

    # ---- Generic path (same as previously shared) ----
    original_order = {line: idx for idx, line in enumerate(lines)}

    parsed = []
    unparsable = []
    for ln in lines:
        g1, as_val, as_digits = parse_g1_as(ln)
        if g1 is None:
            unparsable.append(ln)
        else:
            parsed.append((ln, g1, as_val))

    by_g1 = defaultdict(list)
    by_as = defaultdict(list)
    for ln, g1, as_val in parsed:
        by_g1[g1].append((ln, g1, as_val))
        by_as[as_val].append((ln, g1, as_val))

    used = set()
    ordered = []

    # 1) Same g1, multiple DISTINCT as -> sort by as
    for g1_val, items in sorted(by_g1.items(), key=lambda kv: kv[0]):
        distinct_as = sorted({it[2] for it in items})
        if len(distinct_as) >= 2:
            for _, _, as_val in sorted(items, key=lambda t: (t[2], original_order[t[0]])):
                ln_candidates = [t[0] for t in items if t[2] == as_val and t[0] not in used]
                for x in sorted(ln_candidates, key=lambda s: original_order[s]):
                    ordered.append(x)
                    used.add(x)

    # 2) Same as, multiple DISTINCT g1 -> sort by g1
    for as_val, items in sorted(by_as.items(), key=lambda kv: kv[0]):
        distinct_g1 = sorted({it[1] for it in items})
        if len(distinct_g1) >= 2:
            for _, g1, _ in sorted(items, key=lambda t: (t[1], original_order[t[0]])):
                candidates = [t[0] for t in items if t[1] == g1 and t[0] not in used]
                for x in sorted(candidates, key=lambda s: original_order[s]):
                    ordered.append(x)
                    used.add(x)

    # 3) Append the rest
    remaining = [ln for ln in lines if ln not in used]
    remaining.sort(key=lambda s: original_order[s])
    ordered.extend(remaining)

    # De-duplicate
    seen = set()
    final = []
    for ln in ordered:
        if ln not in seen:
            final.append(ln)
            seen.add(ln)
    return final

# ======= Main split function (small change: pass pdf_name) ======================
def split_by_pdf(input_filename, outdir, target_pdfset=None):
    pdf_lines = defaultdict(list)

    with open(input_filename, 'r') as file:
        for line in file:
            line = line.strip()
            if not line or is_strict_nominal(line):
                continue  # Skip blank or strictly nominal lines
            pdf_name, cme = extract_pdf_name(line)
            if pdf_name and cme:
                if target_pdfset is None or pdf_name == target_pdfset:
                    pdf_lines[(pdf_name, cme)].append(line)

    for (pdf_name, cme), lines in pdf_lines.items():
        # Apply ordering (MSHT20nnlo has its own path)
        sorted_lines = smart_variation_order(lines, pdf_name=pdf_name)
        output_filename = f"{outdir}/qcd_sys{pdf_name}_{cme}TeV.txt"
        with open(output_filename, 'w') as outfile:
            outfile.write('\n'.join(sorted_lines) + '\n')
        print(f"Wrote {len(sorted_lines)} lines to {output_filename}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Split QCD systematics by PDF set")
    parser.add_argument("--path", type=str, required=True, help="Path to input file")
    parser.add_argument("--pdfset", type=str, required=False, help="PDF set name to filter (optional)")
    parser.add_argument("--energy", type=str, required=True, help="Energy, e.g. 5TeV or 13TeV")
    parser.add_argument("--outdir", type=str, required=True, help="output directory")

    args = parser.parse_args()

    input_file = os.path.join(args.path, f"qcd_sysnames_{args.energy}.txt")
    split_by_pdf(input_file, args.outdir, args.pdfset)
