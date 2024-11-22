import pandas as pd
import matplotlib.pyplot as plt
import argparse

parser = argparse.ArgumentParser()
parser.add_argument("input", type=str, help="Input CSV to parse")
args = parser.parse_args()

# Step 1: Read the CSV file
df = pd.read_csv(args.input)

# Step 2: Convert the "timestamp" column to datetime objects
df['timestamp'] = pd.to_datetime(df['timestamp'])

# also take the abs of down errors
for c in df.columns:
    if c.endswith("_down"):
        df[c] = abs(df[c])

from matplotlib.backends.backend_pdf import PdfPages

# Create the PdfPages object to which we will save the pages:
# The with statement makes sure that the PdfPages object is closed properly at
# the end of the block, even if an Exception occurs.
with PdfPages('mw_plot.pdf') as pdf:
    ## central values with error bars

    # Step 3: Create the plot
    plt.figure(figsize=(10, 6))

    # error bars
    plt.errorbar(df['timestamp'], df['mw_mt_el'], yerr=[df['mw_mt_el_up'], df['mw_mt_el_down']], color='blue')
    plt.errorbar(df['timestamp'], df['mw_mt_mu'], yerr=[df['mw_mt_mu_up'], df['mw_mt_mu_down']], color='red')
    plt.errorbar(df['timestamp'], df['mw_mt_comb'], yerr=[df['mw_mt_comb_up'], df['mw_mt_comb_down']], color='black')
    plt.errorbar(df['timestamp'], df['mw_mt_el'], yerr=[df['mw_mt_el_stat_up'], df['mw_mt_el_stat_down']], color='blue', linewidth=4)
    plt.errorbar(df['timestamp'], df['mw_mt_mu'], yerr=[df['mw_mt_mu_stat_up'], df['mw_mt_mu_stat_down']], color='red', linewidth=4)
    plt.errorbar(df['timestamp'], df['mw_mt_comb'], yerr=[df['mw_mt_comb_stat_up'], df['mw_mt_comb_stat_down']], color='black', linewidth=4)

    # central values
    plt.plot(df['timestamp'], df['mw_mt_el'], marker='o', linestyle='-', label='el', color='blue')
    plt.plot(df['timestamp'], df['mw_mt_mu'], marker='o', linestyle='-', label='mu', color='red')
    plt.plot(df['timestamp'], df['mw_mt_comb'], marker='o', linestyle='-', label='comb', color='black')

    # Step 4: Annotate each point with the corresponding "commit"
    prevy = 0
    for i, txt in enumerate(df['commit']):
        txt = txt[:8]
        y = df['mw_mt_comb'][i]
        if i > 0 and y != prevy:
            color = 'red'
        else:
            color = 'black'
        plt.annotate(txt, (df['timestamp'][i], y), xytext=(5, 5), textcoords='offset points', rotation=45, color=color)
        prevy = df['mw_mt_comb'][i]
    prevtag = ""
    for i, txt in enumerate(df['latest tag']):
        if txt != df['commit'][i] and txt != prevtag:
            prevtag = txt
            plt.annotate(txt, (df['timestamp'][i], df['mw_mt_comb'][i]),
                         xytext=(5, -10),
                         textcoords='offset points',
                         rotation=45,
                         color='red')

    # Set labels and title
    plt.xlabel('Timestamp')
    plt.ylabel('mW (mT) [GeV]')
    plt.title('mW (mT) vs. Timestamp with Commits and Tags')
    plt.grid(True)
    plt.legend()
    plt.show()
    pdf.savefig()  # saves the current figure into a pdf page
    plt.close()

    # also make a plot of the stat and syst errors themselves directly
    # Step 3: Create the plot
    plt.figure(figsize=(10, 6))

    # central values
    plt.plot(df['timestamp'], df['mw_mt_el_stat_up'], marker='x', linestyle='--', label='el (stat)', color='blue')
    plt.plot(df['timestamp'], df['mw_mt_mu_stat_up'], marker='x', linestyle='--', label='mu (stat)', color='red')
    plt.plot(df['timestamp'], df['mw_mt_comb_stat_up'], marker='x', linestyle='--', label='comb (stat)', color='black')
    plt.plot(df['timestamp'], df['mw_mt_el_up'], marker='o', linestyle='-', label='el (tot)', color='blue')
    plt.plot(df['timestamp'], df['mw_mt_mu_up'], marker='o', linestyle='-', label='mu (tot)', color='red')
    plt.plot(df['timestamp'], df['mw_mt_comb_up'], marker='o', linestyle='-', label='comb (tot)', color='black')

    # Step 4: Annotate each point with the corresponding "commit"
    prevy = 0
    for i, txt in enumerate(df['commit']):
        txt = txt[:8]
        y = df['mw_mt_comb_up'][i]
        if i > 0 and y != prevy:
            color = 'red'
        else:
            color = 'black'
        plt.annotate(txt, (df['timestamp'][i], y), xytext=(5, 5), textcoords='offset points', rotation=45, color=color)
        prevy = df['mw_mt_comb_up'][i]
    prevtag = ""
    for i, txt in enumerate(df['latest tag']):
        if txt != prevtag:
            prevtag = txt
            plt.annotate(txt, (df['timestamp'][i], df['mw_mt_comb_up'][i]), xytext=(5, -10), textcoords='offset points', rotation=45)

    # Set labels and title
    plt.xlabel('Timestamp')
    plt.ylabel('mW up error (mT) [GeV]')
    plt.title('mW up error (mT) vs. Timestamp with Commits and Tags')
    plt.grid(True)
    plt.legend()
    plt.show()
    pdf.savefig()  # saves the current figure into a pdf page
    plt.close()

    # Step 3: Create the plot
    plt.figure(figsize=(10, 6))

    # central values
    plt.plot(df['timestamp'], df['mw_mt_el_stat_down'], marker='x', linestyle='--', label='el (stat)', color='blue')
    plt.plot(df['timestamp'], df['mw_mt_mu_stat_down'], marker='x', linestyle='--', label='mu (stat)', color='red')
    plt.plot(df['timestamp'], df['mw_mt_comb_stat_down'], marker='x', linestyle='--', label='comb (stat)', color='black')
    plt.plot(df['timestamp'], df['mw_mt_el_down'], marker='o', linestyle='-', label='el (tot)', color='blue')
    plt.plot(df['timestamp'], df['mw_mt_mu_down'], marker='o', linestyle='-', label='mu (tot)', color='red')
    plt.plot(df['timestamp'], df['mw_mt_comb_down'], marker='o', linestyle='-', label='comb (tot)', color='black')

    # Step 4: Annotate each point with the corresponding "commit"
    prevy = 0
    for i, txt in enumerate(df['commit']):
        txt = txt[:8]
        y = df['mw_mt_comb_down'][i]
        if i > 0 and y != prevy:
            color = 'red'
        else:
            color = 'black'
        plt.annotate(txt, (df['timestamp'][i], y), xytext=(5, 5), textcoords='offset points', rotation=45, color=color)
        prevy = df['mw_mt_comb_down'][i]
    prevtag = ""
    for i, txt in enumerate(df['latest tag']):
        if txt != prevtag:
            prevtag = txt
            plt.annotate(txt, (df['timestamp'][i], df['mw_mt_comb_down'][i]), xytext=(5, -10), textcoords='offset points', rotation=45)

    # Set labels and title
    plt.xlabel('Timestamp')
    plt.ylabel('mW down error (mT) [GeV]')
    plt.title('mW down error (mT) vs. Timestamp with Commits and Tags')
    plt.grid(True)
    plt.legend()
    plt.show()
    pdf.savefig()  # saves the current figure into a pdf page
    plt.close()
