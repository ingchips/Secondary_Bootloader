// ----------------------------------------------------------------------------
// Copyright Message                                                           
// ----------------------------------------------------------------------------
//                                                                             
// INGCHIPS confidential and proprietary.                                      
// COPYRIGHT (c) 2024 by INGCHIPS
//                                                                             
// All rights are reserved. Reproduction in whole or in part is                
// prohibited without the written consent of the copyright owner.              
//                                                                             
// ----------------------------------------------------------------------------
// Design Information                                                          
// ----------------------------------------------------------------------------
//                                                                             
// File         : aon1_ctrl_reg.h
//                                                                             
// Author       : INGCHIPS                                                     
//                                                                             
// Organisation : INGCHIPS                                                     
//                                                                             
// Date         : 2024/7/10 
//                                                                             
// Revision     : v0.1                                                         
//                                                                             
// Project      :                                                              
//                                                                             
// Description  :                                                              
//                                                                             
// ----------------------------------------------------------------------------
// Revision History                                                            
// ----------------------------------------------------------------------------
//                                                                             
// Date       Author          Revision  Change Description                     
// ========== =============== ========= =======================================
// 2024/7/10  INGCHIPS        v0.1      Create
//                                                                             
// ----------------------------------------------------------------------------
#ifndef AON1_CTRL_REG__H
#define AON1_CTRL_REG__H

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t int_reg_en_rc32k                 : 1 ;
        volatile uint32_t dly_sys_clkup_slp2act            : 4 ;
        volatile uint32_t int_reg_sel_clk_32k_source       : 1 ;
        volatile uint32_t int_reg_en_clk_32k_cnt           : 1 ;
        volatile uint32_t int_reg_io_osc_en                : 1 ;
        volatile uint32_t int_reg_io_osc_byp               : 1 ;
        volatile uint32_t int_reg_io_osc_cfg               : 8 ;
        volatile uint32_t usb_phy_ctrl                     : 9 ;
        volatile uint32_t reg_rcmfd_en_mode                : 1 ;
        volatile uint32_t reg_rcmfd_en                     : 1 ;
        volatile uint32_t reg_boot_pin_clr                 : 1 ;
        volatile uint32_t reg_rstn_rtc_cnt                 : 1 ;
        volatile uint32_t reg_prstn_aon1_ctrl              : 1 ;
        volatile uint32_t config_testmode                  : 1 ;
    }f;
}aon1_ctrl_REG_aon1_reg0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t int_reg_cnt_tgt                  : 32;
    }f;
}aon1_ctrl_REG_aon1_reg1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_rcmfd_clk_en                 : 1 ;
        volatile uint32_t reg_aon1_rcmfd_ostb              : 3 ;
        volatile uint32_t reg_aon1_rcmfd_sw                : 1 ;
        volatile uint32_t reg_aon1_slp2fact_en             : 1 ;
        volatile uint32_t reg_ana_fast_boot                : 1 ;
        volatile uint32_t reg_aon1_io_latch                : 1 ;
        volatile uint32_t reg_sel_clkrf_rcn_sys            : 1 ;
        volatile uint32_t int_reg_ext_int_pol              : 1 ;
        volatile uint32_t int_reg_ext_int_en               : 1 ;
        volatile uint32_t int_reg_cnt_slp_en               : 1 ;
        volatile uint32_t reg_aon1_deepsleep_en            : 1 ;
        volatile uint32_t reg_dpslp_ramret00               : 1 ;
        volatile uint32_t lle_cte_ant_pattern_aon_en       : 1 ;
        volatile uint32_t reg_en_clk_32k_rstu              : 1 ;
        volatile uint32_t aon1_reg4_reserved0              : 1 ;
        volatile uint32_t aon1_reg4_reserved1              : 1 ;
        volatile uint32_t reg_dpslp_ramret01               : 1 ;
        volatile uint32_t reg_xo_ready_boot                : 1 ;
        volatile uint32_t reg_boot_finished_sel            : 1 ;
        volatile uint32_t sel_clk_lle_sram1                : 1 ;
        volatile uint32_t sel_clk_lle_sram2                : 1 ;
        volatile uint32_t sel_clk_lle_sram3                : 1 ;
        volatile uint32_t bk_dcdc_bypass_en_slp            : 1 ;
        volatile uint32_t ldo12_lp_en_slp                  : 1 ;
        volatile uint32_t en12_psw_fsh_slp                 : 1 ;
        volatile uint32_t bk_dcdc_bypass_drv_slp           : 1 ;
        volatile uint32_t bg_core_pd_slp                   : 1 ;
        volatile uint32_t bk_vbk_pwr_en_slp                : 1 ;
        volatile uint32_t reg_lle_pwrwkup_req_mask         : 1 ;
        volatile uint32_t aon1_reg4_reserved2              : 1 ;
    }f;
}aon1_ctrl_REG_aon1_reg4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_aon1_boot                    : 32;
    }f;
}aon1_ctrl_REG_aon1_boot;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t bk_dcdc_en_swh                   : 1 ;
        volatile uint32_t bk_dcdc_en_act                   : 1 ;
        volatile uint32_t bk_dcdc_bypass_en_swh            : 1 ;
        volatile uint32_t bk_dcdc_bypass_en_act            : 1 ;
        volatile uint32_t bk_ldo12_en_act                  : 1 ;
        volatile uint32_t ldo12_lp_en_act                  : 1 ;
        volatile uint32_t sw_pd_flashio_act                : 1 ;
        volatile uint32_t en12_psw_fsh_act                 : 1 ;
        volatile uint32_t bk_vbk_pwr_en_act                : 1 ;
        volatile uint32_t seq_xo_en_dig_act                : 1 ;
        volatile uint32_t isob_dig2rf_act                  : 1 ;
        volatile uint32_t seq_ldo_ant_hiz_act              : 1 ;
        volatile uint32_t bk_dcdc_bypass_drv_act           : 1 ;
        volatile uint32_t rc16m_pow_en_act                 : 1 ;
        volatile uint32_t sdadc_digpow_en_act              : 1 ;
        volatile uint32_t sadc_digpow_en_act               : 1 ;
        volatile uint32_t bg_core_pd_act                   : 1 ;
        volatile uint32_t aon2_io_en_act                   : 1 ;
        volatile uint32_t aon2_io_en_slp                   : 1 ;
        volatile uint32_t aon1_reg5_reserved0              : 1 ;
        volatile uint32_t div_hclk_denom                   : 4 ;
        volatile uint32_t div_flash_denom                  : 4 ;
        volatile uint32_t div_hclk_update                  : 1 ;
        volatile uint32_t div_flash_update                 : 1 ;
        volatile uint32_t sel_hclk                         : 1 ;
        volatile uint32_t sel_clk_flash                    : 1 ;
    }f;
}aon1_ctrl_REG_aon1_reg5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t en_actcnt                        : 1 ;
        volatile uint32_t clr_actcnt                       : 1 ;
        volatile uint32_t int_actcnt_mask                  : 1 ;
        volatile uint32_t int_actcnt_32k                   : 1 ;
        volatile uint32_t reg_bypass_pmu_pdr_rstn          : 1 ;
        volatile uint32_t reg_bypass_pmu_pvd_rstn          : 1 ;
        volatile uint32_t reg_dpslp_disable_32k            : 1 ;
        volatile uint32_t unused0                          : 1 ;
        volatile uint32_t unused1                          : 1 ;
        volatile uint32_t unused2                          : 4 ;
        volatile uint32_t div_hclk_update_act              : 1 ;
        volatile uint32_t div_flash_update_act             : 1 ;
        volatile uint32_t unused3                          : 1 ;
        volatile uint32_t reg_xo_cdac_rtc                  : 6 ;
        volatile uint32_t unused4                          : 10;
    }f;
}aon1_ctrl_REG_aon1_cnt_int;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t dly_ldocoreen_slp2act            : 6 ;
        volatile uint32_t dly_ldocoreok_slp2act            : 6 ;
        volatile uint32_t dly_dcdcsw1_slp2act              : 5 ;
        volatile uint32_t dly_dcdcsw2_slp2act              : 5 ;
        volatile uint32_t dly_flashv12en_slp2act           : 2 ;
        volatile uint32_t dly_isob_dig2rf_slp2act          : 2 ;
        volatile uint32_t dly_lle_pd_act2slp               : 3 ;
        volatile uint32_t dly_sys_pd_act2slp               : 3 ;
    }f;
}aon1_ctrl_REG_aon1_dly_ctrl0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t dly_tbcuwkup_slp2act             : 6 ;
        volatile uint32_t dly_memen_slp2act                : 6 ;
        volatile uint32_t dly_sys_pd_slp2act               : 4 ;
        volatile uint32_t dly_sysclkok_slp2act             : 4 ;
        volatile uint32_t dly_aonshort_act2slp             : 3 ;
        volatile uint32_t dly_flashv12en_act2slp           : 3 ;
        volatile uint32_t dly_ldocoreenact2slp             : 3 ;
        volatile uint32_t dly_dcdcen_act2slp               : 3 ;
    }f;
}aon1_ctrl_REG_aon1_dly_ctrl1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t pll_en                           : 1 ;
        volatile uint32_t pll_div_pre_reg                  : 6 ;
        volatile uint32_t pll_div_loop_reg                 : 8 ;
        volatile uint32_t pll_div_out_reg                  : 6 ;
        volatile uint32_t pll_sw_vco_reg                   : 3 ;
        volatile uint32_t pll_sw_icp_reg                   : 2 ;
        volatile uint32_t pll_sw_lp_reg                    : 1 ;
        volatile uint32_t pll_sw_lock_reg                  : 1 ;
        volatile uint32_t pll_sw_vreg_reg                  : 2 ;
        volatile uint32_t unused5                          : 2 ;
    }f;
}aon1_ctrl_REG_pll_ctrl_reg;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t patch_cfg                        : 32;
    }f;
}aon1_ctrl_REG_patch_cfg;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t bk_ldo33_trim                    : 5 ;
        volatile uint32_t bk_ldo12_trim                    : 5 ;
        volatile uint32_t ldo12_ibsel                      : 5 ;
        volatile uint32_t ldo12_tr                         : 3 ;
        volatile uint32_t ldo_lvd_sel                      : 3 ;
        volatile uint32_t bk_bod_trim                      : 3 ;
        volatile uint32_t bk_bor3312_tr                    : 4 ;
        volatile uint32_t bk_ldobk_trim_act                : 4 ;
    }f;
}aon1_ctrl_REG_PMU_CFG0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t bk_rc32k_msb_trim                : 4 ;
        volatile uint32_t bk_rc32k_lsb_trim                : 10;
        volatile uint32_t dcdc_trim                        : 6 ;
        volatile uint32_t dcdc_pwr_sel                     : 2 ;
        volatile uint32_t dcdc_pfm_vth                     : 2 ;
        volatile uint32_t dcdc_zcd                         : 3 ;
        volatile uint32_t dcdc_freq_sels                   : 2 ;
        volatile uint32_t dcdc_nov_sel                     : 2 ;
        volatile uint32_t unused6                          : 1 ;
    }f;
}aon1_ctrl_REG_PMU_CFG1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t dcdc_och                         : 2 ;
        volatile uint32_t dcdc_test_sel                    : 3 ;
        volatile uint32_t dcdc_antiring_en                 : 1 ;
        volatile uint32_t dcdc_sr_sel                      : 1 ;
        volatile uint32_t dcdc_drv_sel                     : 1 ;
        volatile uint32_t dcdc_pfm_mode                    : 1 ;
        volatile uint32_t dcdc_force_ccm                   : 1 ;
        volatile uint32_t dcdc_scp_en                      : 1 ;
        volatile uint32_t dcdc_ochen                       : 1 ;
        volatile uint32_t ldo_lvd_en                       : 1 ;
        volatile uint32_t bk_bor33_en                      : 1 ;
        volatile uint32_t ldo_bod_en                       : 1 ;
        volatile uint32_t bk_ldobk_trim_slp                : 4 ;
        volatile uint32_t rc_freq_ext_en                   : 1 ;
        volatile uint32_t bk_ldo33_pd                      : 1 ;
        volatile uint32_t pmu_aon_rsv                      : 8 ;
        volatile uint32_t unused7                          : 3 ;
    }f;
}aon1_ctrl_REG_PMU_CFG2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t bg_core_vtrim                    : 4 ;
        volatile uint32_t rc16m_ftrim_ext                  : 6 ;
        volatile uint32_t rc16m_ctrim_ext                  : 6 ;
        volatile uint32_t unused8                          : 2 ;
        volatile uint32_t rc16m_test_en                    : 1 ;
        volatile uint32_t rc16m_en                         : 1 ;
        volatile uint32_t bk_ldo32k_test_en                : 1 ;
        volatile uint32_t vbk_test_en                      : 1 ;
        volatile uint32_t ldo_bod_test_en                  : 1 ;
        volatile uint32_t ldocore_test_en                  : 1 ;
        volatile uint32_t rc2m_cal                         : 8 ;
    }f;
}aon1_ctrl_REG_PMU_CFG3;

typedef struct
{
volatile aon1_ctrl_REG_aon1_reg0                                     aon1_reg0                     ; //0x0
volatile aon1_ctrl_REG_aon1_reg1                                     aon1_reg1                     ; //0x4
volatile uint32_t                                                    null_reg0                     ; //0x8
volatile uint32_t                                                    null_reg1                     ; //0xC
volatile aon1_ctrl_REG_aon1_reg4                                     aon1_reg4                     ; //0x10
volatile aon1_ctrl_REG_aon1_boot                                     aon1_boot                     ; //0x14
volatile aon1_ctrl_REG_aon1_reg5                                     aon1_reg5                     ; //0x18
volatile aon1_ctrl_REG_aon1_cnt_int                                  aon1_cnt_int                  ; //0x1C
volatile aon1_ctrl_REG_aon1_dly_ctrl0                                aon1_dly_ctrl0                ; //0x20
volatile aon1_ctrl_REG_aon1_dly_ctrl1                                aon1_dly_ctrl1                ; //0x24
volatile aon1_ctrl_REG_pll_ctrl_reg                                  pll_ctrl_reg                  ; //0x28
volatile aon1_ctrl_REG_patch_cfg                                     patch_cfg                     ; //0x2C
volatile aon1_ctrl_REG_PMU_CFG0                                      PMU_CFG0                      ; //0x30
volatile aon1_ctrl_REG_PMU_CFG1                                      PMU_CFG1                      ; //0x34
volatile aon1_ctrl_REG_PMU_CFG2                                      PMU_CFG2                      ; //0x38
volatile aon1_ctrl_REG_PMU_CFG3                                      PMU_CFG3                      ; //0x3C
}aon1_ctrl_REG_H;

#endif //aon1_ctrl_REG__H
