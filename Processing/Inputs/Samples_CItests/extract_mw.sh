#!/bin/bash

# time stamp
timestamp=`date -u`

# commit hash
commit=`git rev-parse HEAD`

# git tag
gittag=`git describe --tags --abbrev=0 --always`

# mW (mt, el)
mw_mt_el=`grep "mw " Wmass_mt_el/Fits/Wmass_mt_el.txt | awk '{print $2}'`
mw_mt_el_up=`grep "mw " Wmass_mt_el/Fits/Wmass_mt_el.txt | awk '{print $3}'`
mw_mt_el_down=`grep "mw " Wmass_mt_el/Fits/Wmass_mt_el.txt | awk '{print $4}'`
mw_mt_el_stat_up=`grep "mw " Wmass_mt_el/Fits/Wmass_mt_el_statOnly.txt | awk '{print $3}'`
mw_mt_el_stat_down=`grep "mw " Wmass_mt_el/Fits/Wmass_mt_el_statOnly.txt | awk '{print $4}'`

# mW (mt, mu)
mw_mt_mu=`grep "mw " Wmass_mt_mu/Fits/Wmass_mt_mu.txt | awk '{print $2}'`
mw_mt_mu_up=`grep "mw " Wmass_mt_mu/Fits/Wmass_mt_mu.txt | awk '{print $3}'`
mw_mt_mu_down=`grep "mw " Wmass_mt_mu/Fits/Wmass_mt_mu.txt | awk '{print $4}'`
mw_mt_mu_stat_up=`grep "mw " Wmass_mt_mu/Fits/Wmass_mt_mu_statOnly.txt | awk '{print $3}'`
mw_mt_mu_stat_down=`grep "mw " Wmass_mt_mu/Fits/Wmass_mt_mu_statOnly.txt | awk '{print $4}'`

# mW (mt, comb)
mw_mt_comb=`grep "mw " Wmass_mt_comb/Fits/Wmass_mt_comb.txt | awk '{print $2}'`
mw_mt_comb_up=`grep "mw " Wmass_mt_comb/Fits/Wmass_mt_comb.txt | awk '{print $3}'`
mw_mt_comb_down=`grep "mw " Wmass_mt_comb/Fits/Wmass_mt_comb.txt | awk '{print $4}'`
mw_mt_comb_stat_up=`grep "mw " Wmass_mt_comb/Fits/Wmass_mt_comb_statOnly.txt | awk '{print $3}'`
mw_mt_comb_stat_down=`grep "mw " Wmass_mt_comb/Fits/Wmass_mt_comb_statOnly.txt | awk '{print $4}'`

# print
echo "${timestamp},${commit},${gittag},"\
"${mw_mt_el},${mw_mt_el_up},${mw_mt_el_down},${mw_mt_el_stat_up},${mw_mt_el_stat_down},"\
"${mw_mt_mu},${mw_mt_mu_up},${mw_mt_mu_down},${mw_mt_mu_stat_up},${mw_mt_mu_stat_down},"\
"${mw_mt_comb},${mw_mt_comb_up},${mw_mt_comb_down},${mw_mt_comb_stat_up},${mw_mt_comb_stat_down}"