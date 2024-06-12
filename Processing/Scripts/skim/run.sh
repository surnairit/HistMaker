#!/bin/bash

input=$1

# setup ATLAS software

export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh || echo 'setupATLAS : ignore'

# setup recent ROOT version and corresponding environment
lsetup "views LCG_104d_ATLAS_10 x86_64-el9-gcc13-opt"

# compile
make

# run
# sel='Max(ROOT::RVec<float>(mu_uncalib_idpt))>25e3&&Sum(ROOT::RVec<float>(mu_uncalib_idpt)>12e3&&abs(ROOT::RVec<float>(mu_uncalib_ideta))<1.2)>=2'
# vars="mu_pt,mu_delta_z0,mu_d0sig,mu_eta,mu_phi,mu_isosf,mu_isodataeff,mu_trigmceff,mu_trigsf,mu_trigMatch,mu_charge,mcChannelNumber,RunNumber,lbn,passTrigger_mu,npv,EventWeight,nTracksPV,EvtNumber,vxp_z0,actual_mu,mu_id_delta_z0,mu_idpt,mu_uncalib_idpt,mu_id_theta,mu_id_z0,mu_id_d0mu_id_delta_z0sinth,mu_sys_tight_recosf_vec,mu_isosf,mu_medium_recosf,mu_ttvasf,mu_trigsf,mu_tight_recosf,mu_isTightmu_author,mu_type,mu_medium_recodataeff,mu_isodataeff,mu_isolation,mu_id_d0,mu_id_d0sig,mu_id_phi,mu_id_qOverP,mu_id_delta_z0sinth,mu_uncalib_pt,mu_uncalib_ideta,mu_uncalib_idphi,mu_author,mu_isTight"

sel='Max(ROOT::RVec<float>(mu_uncalib_idpt))>24.5e3&&Sum(ROOT::RVec<float>(mu_uncalib_idpt)>11.5e3&&abs(ROOT::RVec<float>(mu_uncalib_ideta))<1.25)>=2'
vars="mu_pt,mu_delta_z0,mu_d0sig,mu_eta,mu_phi,mu_isosf,mu_isodataeff,mu_trigmceff,mu_trigsf,mu_trigMatch,mu_charge,mcChannelNumber,RunNumber,lbn,passTrigger_mu,npv,EventWeight,nTracksPV,EvtNumber,vxp_z0,actual_mu,mu_id_delta_z0,mu_idpt,mu_uncalib_idpt,mu_id_theta,mu_id_z0,mu_id_d0mu_id_delta_z0sinth,mu_sys_tight_recosf_vec,mu_isosf,mu_medium_recosf,mu_ttvasf,mu_trigsf,mu_tight_recosf,mu_isTightmu_author,mu_type,mu_medium_recodataeff,mu_isodataeff,mu_isolation,mu_id_d0,mu_id_d0sig,mu_id_phi,mu_id_qOverP,mu_id_delta_z0sinth,mu_uncalib_pt,mu_uncalib_ideta,mu_uncalib_idphi,mu_author,mu_isTight,tboson_pt,tboson_eta,tboson_phi,tboson_e,tboson_pdgId,actualmu,tparton_pdgId1,tparton_pdgId2,tlep_born_pt,tlep_born_eta,tlep_born_phi,tlep_born_e,tlep_bars_pt,tlep_bare_eta,tlep_bare_phi,tlep_bare_e,tlep_dressed_pt,tlep_dressed_eta,tlep_dressed_phi,tlep_dressed_e,tneutrino_pt,tneutrino_eta,tneutrino_phi,tneutrino_e,tphoton_pt,tphoton_eta,tphoton_phi,tphoton_e,tlep_born_pdgId,tlep_bare_pdgId,tlep_dressed_pdgId"

# prun provides a comma-separated list of files, but the skim executable wants a TXT file with one file per line
echo $input | sed 's/,/\n/g' > tmplist.txt

./skim tmplist.txt outTree_skimmed.root $sel $vars
