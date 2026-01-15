#!/bin/bash

if [ $# != 2 ]; then
    echo "This script expects two arguments."
    echo
    echo "Usage:"
    echo "source controlplots_mz.sh <location of HistMaker output> <output directory for plots>"
    echo
    echo "IT IS MANDATORY TO USE ABSOLUTE PATHS"
    echo
    echo "Example:"
    echo "source controlplots_mz.sh $HISTDIR/histograms/v20251219_echapon_prod_ZmassAnalysis_SimFit $PWD/controlplots_mz"
    return 1
fi

histdir=$1
output=$2

for year in 1516 17 18; do 
   rtag=r13145
   if [ $year == "1516" ]; then
      rtag=r13167
   elif [ $year == "17" ]; then
      rtag=r13144
   fi

   ############################################
   # hadd some files for convenience
   # WZ
   hadd $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/wz_${year}.root $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.WZ*${rtag}*.root.root 
   hadd $histdir/ZmassAnalysis_emu_MC_13TeV_SimFit/Nominal/wz_${year}.root $histdir/ZmassAnalysis_emu_MC_13TeV_SimFit/Nominal/*WZ*${rtag}*.root.root
   # ZZ
   hadd $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/zz_${year}.root $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.ZZ*${rtag}*.root.root 
   hadd $histdir/ZmassAnalysis_emu_MC_13TeV_SimFit/Nominal/zz_${year}.root $histdir/ZmassAnalysis_emu_MC_13TeV_SimFit/Nominal/*ZZ*${rtag}*.root.root
   # ttbar
   hadd $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/ttbar_${year}.root $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.ttbar*${rtag}*.root.root 
   hadd $histdir/ZmassAnalysis_emu_MC_13TeV_SimFit/Nominal/ttbar_${year}.root $histdir/ZmassAnalysis_emu_MC_13TeV_SimFit/Nominal/*ttbar*${rtag}*.root.root
   # data (for 1516)
   if [ $year == "1516" ]; then
      hadd $histdir/ZmassAnalysis_zmumu_DATA_13TeV_SimFit/Nominal/data1516.root $histdir/ZmassAnalysis_zmumu_DATA_13TeV_SimFit/Nominal/user.echapon.data15_13TeV.periodAllYear.physics_Main.PHYS.grp15_v01_p5631_v03_skimmed_v3_outTree_skimmed.root.root $histdir/ZmassAnalysis_zmumu_DATA_13TeV_SimFit/Nominal/user.echapon.data16_13TeV.periodAllYear.physics_Main.PHYS.grp16_v01_p5631_v03_skimmed_v3_outTree_skimmed.root.root
      hadd $histdir/ZmassAnalysis_zmumu_ss_DATA_13TeV_SimFit/Nominal/data1516.root $histdir/ZmassAnalysis_zmumu_ss_DATA_13TeV_SimFit/Nominal/user.echapon.data15_13TeV.periodAllYear.physics_Main.PHYS.grp15_v01_p5631_v03_skimmed_v3_outTree_skimmed.root.root $histdir/ZmassAnalysis_zmumu_ss_DATA_13TeV_SimFit/Nominal/user.echapon.data16_13TeV.periodAllYear.physics_Main.PHYS.grp16_v01_p5631_v03_skimmed_v3_outTree_skimmed.root.root

      hadd $histdir/ZmassAnalysis_emu_DATA_13TeV_SimFit/Nominal/data1516.root $histdir/ZmassAnalysis_emu_DATA_13TeV_SimFit/Nominal/user.echapon.data15_13TeV.periodAllYear.physics_Main.PHYS.grp15_v01_p6479_v01_outTree.root.root $histdir/ZmassAnalysis_emu_DATA_13TeV_SimFit/Nominal/user.echapon.data16_13TeV.periodAllYear.physics_Main.PHYS.grp16_v01_p6479_v01_outTree.root.root
      hadd $histdir/ZmassAnalysis_emu_ss_DATA_13TeV_SimFit/Nominal/data1516.root $histdir/ZmassAnalysis_emu_ss_DATA_13TeV_SimFit/Nominal/user.echapon.data15_13TeV.periodAllYear.physics_Main.PHYS.grp15_v01_p6479_v01_outTree.root.root $histdir/ZmassAnalysis_emu_ss_DATA_13TeV_SimFit/Nominal/user.echapon.data16_13TeV.periodAllYear.physics_Main.PHYS.grp16_v01_p6479_v01_outTree.root.root
      hadd 
   fi
   
   ############################################
   # - data-MC zmumu
   #   - lin scale
   #   - log scale
   python $WZDIR/../Plotting_Z/plotAllAuto.py --input $histdir --output $output/dataMC_${year} --normfactor 1 --config $WZDIR/Scripts/controlplots_Zmass/config_zmumu_${year}.json
   python $WZDIR/../Plotting_Z/plotAllAuto.py --input $histdir --output $output/dataMC_${year}_log --normfactor 1 --config $WZDIR/Scripts/controlplots_Zmass/config_zmumu_${year}.json --log

   ############################################
   # - data-MC emu
   #   - lin scale
   #   - log scale
   python $WZDIR/../Plotting_Z/plotAllAuto.py --input $histdir --output $output/dataMC_emu_${year} --normfactor 1 --config $WZDIR/Scripts/controlplots_Zmass/config_emu_${year}.json

   ############################################
   # - template variations (mllGeV_cut7 only)
   #   - mass
   #   - width
   python $WZDIR/../Plotting_Z/plotTemplateVariations.py --input $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root --output $output/templates_${year}

   ############################################
   # - normalisation variations (mllGeV_cut7 only, signal only)
   python $WZDIR/../Plotting_Z/plotWeightVariations.py --input $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root --output $output/NormVariations_${year} --prune 1e-5 --pattern up --suffix NormVariations --ratiomin 0.94 --ratiomax 1.06

   ############################################
   # - SF variations (cut7 only)
   python $WZDIR/../Plotting_Z/plotWeightVariations.py --input $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root --output $output/WeightVariations_${year} --prune 1e-5 --pattern up --suffix WeightVariations --ratiomin 0.94 --ratiomax 1.06
   python $WZDIR/../Plotting_Z/plotWeightVariations.py --input $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root --output $output/WeightVariations_${year}_norm --prune 1e-5 --pattern up --suffix WeightVariations --ratiomin 0.99 --ratiomax 1.01 --normvars

   ############################################
   # - sagbias variations (cut7 only)
   python $WZDIR/../Plotting_Z/compareVariations.py --output $output/sagbias_syst_${year} $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__sagbias_Iso_up.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__sagbias_largeMassRange_up.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__sagbias_narrowMassRange_up.root Nominal,Iso,largeMassRange,narrowMassRange --histpattern 'ZmumuSelection/.*cut7' --ratiomax 1.01

   ############################################
   # - SimFit syst (cut7 only)
   python $WZDIR/../Plotting_Z/compareVariations.py --output $output/momcor_syst_${year} $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__Bkg.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__massDown.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__massUp.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__ptReso.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__ptScale.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_syst__Smoothing.root Nominal,Bkg,massUp,massDown,ptReso,ptScale,Smoothing --histpattern 'ZmumuSelection/.*cut7' --ratiomax 1.05

   ############################################
   # - SimFit stat (cut7 only)
   # generate list of files and list of tags
   files=$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root
   tags=Nominal
   for i in `seq 0 29`; do
      files=${files},$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_mucalib_stat_${i}.root
      tags=${tags},$i
   done
   python $WZDIR/../Plotting_Z/compareVariations.py --output $output/momcor_stat_${year} $files $tags --histpattern 'ZmumuSelection/.*cut7' --ratiomax 1.01

   ############################################
   # - EW rew (cut7 only)
   python $WZDIR/../Plotting_Z/compareVariations.py --output $output/EWrew_${year} --ratiomax 1.05 $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_syst_EWrewHO.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_syst_EWrewNLO_nofit.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_syst_noEWRew.root Nominal,HO,NLOBare_nofit,noEW --histpattern 'ZmumuSelection/.*cut7'

   ############################################
   # - other phys modeling syst (cut7 only)
   python $WZDIR/../Plotting_Z/compareVariations.py --output $output/physicsModelling_${year} --ratiomax 1.02 $histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_syst_noZptRew.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_syst_yesAiRew.root,$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_syst_ZptRewNoNorm.root Nominal,noZpt,yesAi,ZptNoNorm --histpattern 'ZmumuSelection/.*cut7'

   ############################################
   # - PDF variations
   #   - all eigenvectors of 1 PDF
   #   - different PDFs
   # but first, an hadd may be required
   pdffile=$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit_PDFvars/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_syst_PDFs.root
   python $WZDIR/../Plotting_Z/plotThVariations.py --input $pdffile --output $output/PDFs_${year}
   python $WZDIR/../Plotting_Z/plotThVariations.py --input $pdffile --output $output/PDFs_nonorm_${year} --normvars

   ############################################
   # - mass profiles vs Z pt and y
   if [ $year == 1516 ]; then
      datafile=$histdir/ZmassAnalysis_zmumu_DATA_13TeV_SimFit/Nominal/data1516.root
   else
      datafile=`ls $histdir/ZmassAnalysis_zmumu_DATA_13TeV_SimFit/Nominal/user.echapon.data${year}_13TeV.periodAllYear.physics_Main.PHYS.grp${year}_v0?_p5631_v0?_skimmed_v3_outTree_skimmed.root.root`
   fi
   mcfile=$histdir/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/user.echapon.mc20.Zmumu.e3601_s3681_${rtag}_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.root
   python $WZDIR/../Plotting_Z/plotMassProfiles.py $datafile $mcfile --outputdir $output/profiles_${year} --cut cut7 --diffmin -0.2 --diffmax 0.2

   ############################################
   # - make slides from a selection of plots
   cp $WZDIR/Scripts/controlplots_Zmass/plots.tex $output/plots_${year}.tex
   cd $output
   histdir_forgrep=$(echo $histdir | sed 's/\//\\\//g')
   output_forgrep=$(echo $output | sed 's/\//\\\//g')
   sed -i 's/YEAR/'${year}'/g' plots_${year}.tex
   sed -i 's/OUTPUT/'${output_forgrep}'/g' plots_${year}.tex
   sed -i 's/HISTDIR/'${histdir_forgrep}'/g' plots_${year}.tex
   pdflatex plots_${year}.tex
   pdflatex plots_${year}.tex
   pdflatex plots_${year}.tex
   cd -
done