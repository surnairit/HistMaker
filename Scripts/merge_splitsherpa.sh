base_split=Sherpa_Zmumu
base_target=mc16_13TeV.464100.Sherpa_221_NNPDF30NNLO_Zmumu.e5271_s3126_r10244_r10210_p3654
for ((i=0; i <= 3; i++)); do
    mv ${base_split}_${i}.root ${base_target}_${i}.root
done
hadd ${base_target}_${i}.root ${base_split}_[4-9].root ${base_split}_1?.root 

base_split=Sherpa_Zee
base_target=mc16_13TeV.464114.Sherpa_221_NNPDF30NNLO_Zee.e5299_s3126_r10244_r10210_p3654
for ((i=0; i <= 3; i++)); do
    mv ${base_split}_${i}.root ${base_target}_${i}.root
done
hadd ${base_target}_${i}.root ${base_split}_[4-9].root ${base_split}_1?.root 

base_split=Sherpa_Wplusmunu
base_target=mc16_13TeV.464156.Sherpa_221_NNPDF30NNLO_Wplusmunu.e5340_s3126_r10244_r10210_p3654
for ((i=0; i <= 4; i++)); do
    mv ${base_split}_${i}.root ${base_target}_${i}.root
done
hadd ${base_target}_${i}.root ${base_split}_[5-9].root ${base_split}_1?.root 

base_split=Sherpa_Wminmunu
base_target=mc16_13TeV.564156.Sherpa_221_NNPDF30NNLO_Wminmunu.e5340_s3126_r10244_r10210_p3654
for ((i=0; i <= 4; i++)); do
    mv ${base_split}_${i}.root ${base_target}_${i}.root
done
hadd ${base_target}_${i}.root ${base_split}_[5-9].root ${base_split}_1?.root 

base_split=Sherpa_Wplusenu
base_target=mc16_13TeV.464170.Sherpa_221_NNPDF30NNLO_Wplusenu.e5340_s3126_r10244_r10210_p3665
for ((i=0; i <= 4; i++)); do
    mv ${base_split}_${i}.root ${base_target}_${i}.root
done
hadd ${base_target}_${i}.root ${base_split}_[5-9].root ${base_split}_1?.root 

base_split=Sherpa_Wminenu
base_target=mc16_13TeV.564170.Sherpa_221_NNPDF30NNLO_Wminenu.e5340_s3126_r10244_r10210_p3665
for ((i=0; i <= 4; i++)); do
    mv ${base_split}_${i}.root ${base_target}_${i}.root
done
hadd ${base_target}_${i}.root ${base_split}_[5-9].root ${base_split}_1?.root 

base_split=Sherpa_Wplusmunu_5TeV
base_target=mc16_5TeV.464385.Sherpa_225_NNPDF30NNLO_Wplusmunu.e7094_e5984_s3238_r10243_r10210_p3665
mv ${base_split}_0.root ${base_target}.root

base_split=Sherpa_Wminmunu_5TeV
base_target=mc16_5TeV.564385.Sherpa_225_NNPDF30NNLO_Wminmunu.e7094_e5984_s3238_r10243_r10210_p3665
mv ${base_split}_0.root ${base_target}.root

base_split=Sherpa_Wplusenu_5TeV
base_target=mc16_5TeV.464384.Sherpa_225_NNPDF30NNLO_Wplusenu.e7094_e5984_s3238_r10243_r10210_p3665
mv ${base_split}_0.root ${base_target}.root

base_split=Sherpa_Wminenu_5TeV
base_target=mc16_5TeV.564384.Sherpa_225_NNPDF30NNLO_Wminenu.e7094_e5984_s3238_r10243_r10210_p3665
mv ${base_split}_0.root ${base_target}.root

