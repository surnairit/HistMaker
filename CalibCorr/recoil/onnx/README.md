# OT calibration of HR

## Nominal calibrations
---
### Z: (SumETUE | $p_T^{ll}$)
#### Transformations:
* SumETUE: LogSquash
* $p_T^{ll}$: LogSquash
#### Path:
- Model: `onnx/sumetue_5tev_2024_Oct_24_16_56_12_452450_499_gradient_testing_for_onnx_meta.onnx`
- Samples (MC>Data): 
    - MC (sig/bkg): `v20230411_fballi_OT_pTZanalysis_bkg_not_working / v20230423_fballi_OT_pTZanalysis`
    - Data: `v20230411_fballi_OT_pTZanalysis_bkg_not_working`

---
### Z: ($u_{perp}$, bias | $p_T^{ll}$, OT(SumETUE))
#### Transformations:
* $u_{perp}$: None
* bias: None
* SumETUE: None
* $p_T^{ll}$: None
#### Path:
- Model: `onnx/recoil_5TeV_massive_w_resample_no_trans_2024_Oct_29_11_27_14_943689_249_gradient_testing_for_onnx_meta`
- Samples (MC>Data): 
    - MC (sig/bkg): `v20230411_fballi_OT_pTZanalysis_bkg_not_working / v20230423_fballi_OT_pTZanalysis`
    - Data: `v20230411_fballi_OT_pTZanalysis_bkg_not_working`
#### Requirements
   - Calibration for SumETUE
---

### W: (SumET | $u_T$ (truth $u_T$))
#### Transformations:
* SumET: None
* $u_T$: None
#### Path:
`/home/users/a/algren/work/HistMaker/CalibCorr/recoil/onnx/######.onnx`
#### Requirements
   - Calibration for $u_T$ from the recoil calibration
---

## Sherpa calibrations
---
### Z: (SumETUE | $p_T^{ll}$)
#### Transformations:
* SumETUE: LogSquash
* $p_T^{ll}$: LogSquash
#### Path:
- Model: `/home/users/a/algren/work/HistMaker/CalibCorr/recoil/onnx/######.onnx`
- Samples: 
    - MC (sig): v20230824_fballi_prod_pTZanalysis

---

### Z: ($u_{perp}$, bias | $p_T^{ll}$, OT(SumETUE))
#### Transformations:
* $u_{perp}$: None
* bias: None
* SumETUE: None
* $p_T^{ll}$: None
#### Path:
`/home/users/a/algren/work/HistMaker/CalibCorr/recoil/onnx/######.onnx`

---

### W: (SumET | $u_T$ (truth $u_T$))
#### Transformations:
* SumET: None
* $u_T$: None
#### Path:
`/home/users/a/algren/work/HistMaker/CalibCorr/recoil/onnx/######.onnx`

---
---


# Data

 * v20230323_fballi_OT_pTZanalysis
    Data and uncalibrated MC - buggy

 * v20230405_fballi_OT_pTZanalysis
    Data and uncalibrated MC - buggy

 * v20230411_fballi_OT_pTZanalysis
    Data and uncalibrated MC - buggy background

 * v20230423_fballi_OT_pTZanalysis
    uncalibrated MC - fixed background (starting point for 5 TeV calib)

 * v20230712_fballi_OT_pTWanalysis
    Data and W MC :  calibrated in Z2D (uT is also calibrated i think)

 * v20230712_fballi_OT_pTZanalysis
   Z MC : fully calibrated (closure check)

 * v20230724_fballi_OT_pTWanalysis
    W MC :  calibrated in SumETUE but not in uT : this is for the extrapolation uncertainty (derive 4D W MC to Z data)

 * v20230725_fballi_OT_pTWanalysis
    Fully calibrated W

 * v20230824_fballi_prod_pTZanalysis
    SherpaZ, uncalibrated

 * v20230828_fballi_OT_pTZanalysis
   13 TeV Z data and MC, uncalibrated (starting point for 13 TeV calib)

 * v20230919_fballi_OT_pTZanalysis
   Z MC, with 2D sumETUE calibration from standard procedure (to cross-check the impact of SumETUE reweighting)

 * v20231031_fballi_OT_pTWanalysis
   W MC :  calibrated in Z2D (uT is also calibrated) - this is for SumETUE vs uT calibration after some update end of October