#! /bin/zsh

# MODELS=(LArCalibUp LArUnconvCalibUp LArElecCalibUp LArElecUnconvUp G4Up PSUp S12Up MatIDUp MatCryoUp MatCaloUp GainUp Nominal None)
# ORIGIN=ZeeAllUp
# for model in $MODELS
# do
#     # cp refmcSyst${ORIGIN}.yaml refmcSyst${model}.yaml
#     # echo sed -i \'s/${ORIGIN}/${model}/g\' refmcSyst${model}.yaml
#     echo  "\$DOEC ./BabySitterTest.sh \$COMMON \$LMc  --yaml \$Fd/refmcSyst${model}.yaml --flag _mc12_Syst${model}  \$NJob --files mc12_ref.root,mc12_sum.root"
#     echo  "\$DOEC ./BabySitterTest.sh \$COMMON \$LMcE --yaml \$Fd/refmcSyst${model}.yaml --flag _mc12E_Syst${model} \$NJob --files mc12_ref.root,mc12_sum.root"
# done

MODELS=(SamplingTermUp MaterialIDUp MaterialCaloUp MaterialCryoUp MaterialGapUp PileUpUp LastResolutionVariation Nominal)
ORIGIN=ZSmearingUp
for model in $MODELS
do
    #cp refmcSystSm${ORIGIN}.yaml refmcSystSm${model}.yaml
    #echo sed -i \'s/${ORIGIN}/${model}/g\' refmcSystSm${model}.yaml
    echo  "\$DOEC ./BabySitterTest.sh \$COMMON \$LMc  --yaml \$Fd/refmcSystSm${model}.yaml --flag _mc12_Syst${model}  \$NJob --files mc12_ref.root,mc12_sum.root"
    echo  "\$DOEC ./BabySitterTest.sh \$COMMON \$LMcE --yaml \$Fd/refmcSystSm${model}.yaml --flag _mc12E_Syst${model} \$NJob --files mc12_ref.root,mc12_sum.root"
done