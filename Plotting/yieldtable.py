
import ROOT
import argparse
import yaml
import math
import os
import textwrap, fileinput, os

parser = argparse.ArgumentParser()
parser.add_argument('configfile', type=str, help='input HIST file')
parser.add_argument('--rounding', type=int, default=1, help='round? true(1) false(0)')
parser.add_argument('--outfile', type=str, default="yield", help='name of file')
parser.add_argument('--wrap', type=int, default=1, help='wrap table in LaTeX?')
args = parser.parse_args()
configfile = args.configfile
rounding = args.rounding
outfile = args.outfile
wrap = args.wrap

ROOT.TH1.SetDefaultSumw2(True)

def round_sig(val, err, sig=2):

    if err == 0:
        return (val,0)

    else:
        magerr = int(math.floor(math.log10(abs(err))))
        mag = magerr-sig+1
        rval = round(val/math.pow(10,mag))*math.pow(10,mag)
        rerr = round(err/math.pow(10,mag))*math.pow(10,mag)

        # return rval, rerr        
        # return pre-formatted strings
        if mag > 0:
            fmt = "%%.%if" % 0
        else:
            fmt = "%%.%if" % -mag
            
        return (fmt % rval, fmt % rerr)


with open(configfile, 'r') as stream:
    #Setup
    config = yaml.load(stream)
    inputpath = config['inputpath']
    outputpath = config['outputpath']
    L1= float(config['luminosity'])

    text_file = open("%s/%s.tex" % (outputpath,outfile), "w")
    print "Writing %s/%s.tex ..." % (outputpath,outfile)

    if (wrap == 1):
        text_file.write("\\documentclass{article}\n")
        text_file.write("\\usepackage[a4paper,margin=1in,landscape]{geometry}\n")
        text_file.write("\\usepackage{booktabs}\n")
        text_file.write("\\begin{document}\n")
    
    if not os.path.exists(outputpath):
        os.makedirs(outputpath)
    
    selectionlist = ['WenuSelection','WmunuSelection','ZeeSelection','ZmumuSelection']

    text_file.write("\\begin{tabular}{*{%s}{c}}" % (len(selectionlist)*3 + 1))
    text_file.write("\n\\toprule")

    text_file.write("\n\\multicolumn{1}{c}{}")
    for i in selectionlist:
        text_file.write(" & \\multicolumn{3}{l}{%s}" % i)
    text_file.write("\\\\\n")

    text_file.write("\midrule")

    #Loop over Data Files   
    for i in config['Data']['filelist']:
        f = ROOT.TFile.Open("%s/%s" % (inputpath,i), 'read')
        text_file.write("\nData")    
        for selection in selectionlist:
            h = f.Get('%s/%sCutFlow' % (selection, selection))
            cut = int(h.GetSize() - 3)
            text_file.write(" & \\multicolumn{3}{l}{%s}" % (int(h.GetBinContent(cut))))

    text_file.write("\\\\\n")        
    text_file.write("\midrule\n")
            
    for mc in reversed(config['MonteCarlo']):
        label = mc['label']
        if "#" in label:
            label = "$" + label.replace('#',' \\') + "$"
        text_file.write("%s" % label)
        for selection in selectionlist:
            cut = 0
            for filename in mc['filelist']:
                if (filename == mc['filelist'][0]):
                    f = ROOT.TFile.Open("%s/%s" % (inputpath,filename), 'read')
                    h = f.Get('%s/%sCutFlow' % (selection, selection))
                    h_lumi = f.Get('GLOBAL/h_mcLumi')
                    L2 = h_lumi.GetBinContent(1)*(10**(9))
                    Scaler = (L1/L2)
                    h_sum = f.Get('%s/%sCutFlow' % (selection, selection))
                    cut = int(h.GetSize() - 3)
                    h_sum.SetDirectory(0)
                    h_sum.Scale(Scaler)
                    f.Close()
                else:
                    f = ROOT.TFile.Open("%s/%s" % (inputpath,filename), 'read')
                    h_lumi = f.Get('GLOBAL/h_mcLumi')
                    L2 = h_lumi.GetBinContent(1)*(10**(9))
                    Scaler = (L1/L2)
                    h = f.Get('%s/%sCutFlow' % (selection, selection))
                    h.Scale(Scaler)
                    h_sum.Add(h)
                    
                    f.Close()

            if (rounding == 1):
                a, b = round_sig(h_sum.GetBinContent(cut),h_sum.GetBinError(cut))
            else:
                a, b = h_sum.GetBinContent(cut),h_sum.GetBinError(cut)
                
            text_file.write(" & %s & $\\pm$ & %s" % (a,b))

        text_file.write("\\\\\n")    
        
            
text_file.write("\\bottomrule")
text_file.write("\n\\end{tabular}")


if (wrap == 1):
    text_file.write("\n\\end{document}")


text_file.close()

