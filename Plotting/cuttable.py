
import ROOT
import argparse
import yaml
import math
import os
import textwrap, fileinput, os

parser = argparse.ArgumentParser()
parser.add_argument('configfile', type=str, help='input HIST file')
parser.add_argument('--rounding', type=int, default=1, help='round? true(1) false(0)')
parser.add_argument('--outfile', type=str, default="cutflow", help='name of file')
parser.add_argument('--wrap', type=int, default=1, help='wrap table in LaTeX?')
parser.add_argument('--percent', type=int, default=0, help='add cut percents to cutflow?')

args = parser.parse_args()
configfile = args.configfile
rounding = args.rounding
outfile = args.outfile
wrap = args.wrap
percent = args.percent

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

def round_sigfigs(num, sig_figs):
    if num != 0:
        return round(num, -int(math.floor(math.log10(abs(num))) - (sig_figs - 1)))
    else:
        return 0  # Can't take the log of 0


with open(configfile, 'r') as stream:
    #Setup
    config = yaml.load(stream)
    inputpath = config['inputpath']
    outputpath = config['outputpath']
    selection = config['selection']
    selectiontex = config['selectiontex']
    selectiontexplus = config['selectiontexplus']
    selectiontexminus = config['selectiontexminus']
    energytag = config['energytag']
    L1= float(config['luminosity'])

    if not os.path.exists(outputpath):
        os.makedirs(outputpath)
    
    text_file = open("%s/%s.tex" % (outputpath,outfile), "w")
    print "Writing %s/%s.tex ..." % (outputpath,outfile)
    
    
    f = ROOT.TFile.Open("%s/%s" % (inputpath,config['Data']['filelist'][0]), 'read') 
    h_cutflow = f.Get('%s/%sCutFlow' % (selection, selection))
    cutstring = str(h_cutflow.GetSize() - 3)

    f = ROOT.TFile.Open("%s/%s" % (inputpath,config['Data']['filelist'][0]), 'read')
    h_temp = f.Get('%s/%sCutFlow' % (selection, selection)).Clone()
    h_temp.SetDirectory(0)
    h_temp.Reset()
    f.Close()
    h_data = h_temp.Clone()
    h_mc = h_temp.Clone()

    for i in config['Data']['filelist']:
        f = ROOT.TFile.Open("%s/%s" % (inputpath,i), 'read')
        h = f.Get('%s/%sCutFlow' % (selection, selection)).Clone()
        h_data.Add(h)

    mclist = []        
    mclabellist = []
    if (len(config['MonteCarlo']) !=0):
        for mc in config['MonteCarlo']:
            name = mc['name']
            h_sum = h_temp.Clone()
            h_sum.SetDirectory(0)
            for filename in mc['filelist']:
                if (filename != "false"):
                    f = ROOT.TFile.Open("%s/%s" % (inputpath,filename), 'read')
                    h_lumi = f.Get('GLOBAL/h_mcLumi')
                    L2 = h_lumi.GetBinContent(1)*(10**(9))
                    Scaler = (L1/L2)
                    h = f.Get('%s/%sCutFlow' % (selection, selection)).Clone()
                    h.Scale(Scaler)
                    h_sum.Add(h)
                    f.Close()
            label= mc['label']
            rootcol= int(mc['rootcol'])
            mclist.append(h_sum)
            mclabellist.append(mc['label'])

    if (wrap == 1):
        text_file.write("\\documentclass{article}\n")
        text_file.write("\\usepackage[a4paper,margin=1in,landscape]{geometry}\n")
        text_file.write("\\usepackage{booktabs}\n")
        text_file.write("\\begin{document}\n")

    
    if (percent == 1):
        text_file.write("\\begin{tabular}{l | l r %s }" % (len(mclist)*'| c r '))
    else:
        text_file.write("\\begin{tabular}{l | l l %s }" % (len(mclist)*'| c c c '))

    text_file.write("\n\\toprule")
    text_file.write("\n\\multicolumn{1}{c}{Cut}")

    text_file.write(" & \\multicolumn{2}{c}{Data} ")
        
    for i in mclabellist:
        if "#" in i:
            if (percent == 1):
                text_file.write(" & \\multicolumn{2}{c}{%s}" % ("$" + i.replace('#',' \\') + "$"))
            else:
                text_file.write(" & \\multicolumn{3}{c}{%s}" % ("$" + i.replace('#',' \\') + "$"))
        else:
            if (percent == 1):
                text_file.write(" & \\multicolumn{2}{c}{%s}" % (i))
            else:
                text_file.write(" & \\multicolumn{3}{c}{%s}" % (i))

    text_file.write("\\\\\n\\midrule")

    for i in range(1,int(cutstring)+2):

        if "#" in (h_data.GetXaxis().GetBinLabel(i)) or "{" in (h_data.GetXaxis().GetBinLabel(i)):
            text_file.write("\n %s" % ("$" + h_data.GetXaxis().GetBinLabel(i).replace('#',' \\') + "$") )
        else:
            text_file.write("\n %s" % (h_data.GetXaxis().GetBinLabel(i)))

        if (percent == 1):
            text_file.write(" & %s & %s \\%%" % (int(h_data.GetBinContent(i)),round_sigfigs(100*h_data.GetBinContent(i)/h_data.GetBinContent(1),3) ))
        else:
            text_file.write(" & %s & " % (int(h_data.GetBinContent(i))))

        for mc in mclist:
            if (rounding == 1):
                a, b = round_sig(mc.GetBinContent(i),mc.GetBinError(i))
            else:
                a, b = mc.GetBinContent(i),mc.GetBinError(i)

            if (percent == 1):
                if (mc.GetBinContent(1)!=0):
                    text_file.write(" & %s  & %s \\%%" % (int(mc.GetBinContent(i)),round_sigfigs(100*mc.GetBinContent(i)/mc.GetBinContent(1),3) ))
                else:
                    text_file.write(" & %s  & %s \\%%" % (int(mc.GetBinContent(i)), 0))

            else:
                text_file.write(" & %s & $\\pm$ & %s" % (a,b))

            
        text_file.write(" \\\\")        
        print "%s and %s" % (h_data.GetXaxis().GetBinLabel(i),h_data.GetBinContent(i))

    text_file.write("\\bottomrule")
        
    text_file.write("\n\\end{tabular}")
    if (wrap == 1):
        text_file.write("\n\\end{document}")
