
# Nominal

./launchConfig.sh -s data_samples.txt -v test51
./launchConfig.sh -s signal_samples.txt -v test51
./launchConfig.sh -s background_samples.txt -v test51

# Variations

./launchConfig.sh -s data_samples.txt       -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 100" -t Bootstrap -v test51
./launchConfig.sh -s signal_samples.txt     -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 100" -t Bootstrap -v test51

./launchConfig.sh -s background_samples.txt -r "APPLY_NORMSYST : 1" -t Normalization -v test51
./launchConfig.sh -s signal_samples.txt     -r "APPLY_NORMSYST : 1" -t Normalization -v test51

./launchConfig.sh -s signal_samples.txt     -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [trig]"  -t ElecSF_trig -v test51
./launchConfig.sh -s signal_samples.txt     -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [id]"    -t ElecSF_id -v test51
./launchConfig.sh -s signal_samples.txt     -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [iso]"   -t ElecSF_iso -v test51
./launchConfig.sh -s signal_samples.txt     -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [reco]"  -t ElecSF_reco -v test51
