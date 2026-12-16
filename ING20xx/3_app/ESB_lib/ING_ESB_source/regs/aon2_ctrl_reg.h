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
// File         : aon2_ctrl_reg.h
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
#ifndef AON2_CTRL_REG__H
#define AON2_CTRL_REG__H

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sw_pd_sysdomain_act              : 1 ;
        volatile uint32_t iso_sys2rtc_act                  : 1 ;
        volatile uint32_t rstn_sys_act                     : 1 ;
        volatile uint32_t cg_sys_act                       : 1 ;
        volatile uint32_t sw_pd_lledomain_act              : 1 ;
        volatile uint32_t iso_lle2rtc_act                  : 1 ;
        volatile uint32_t rstn_lle_act                     : 1 ;
        volatile uint32_t cg_lle_act                       : 1 ;
        volatile uint32_t sw_pd_sysdomain_slp              : 1 ;
        volatile uint32_t iso_sys2rtc_slp                  : 1 ;
        volatile uint32_t rstn_sys_slp                     : 1 ;
        volatile uint32_t cg_sys_slp                       : 1 ;
        volatile uint32_t sw_pd_lledomain_slp              : 1 ;
        volatile uint32_t iso_lle2rtc_slp                  : 1 ;
        volatile uint32_t rstn_lle_slp                     : 1 ;
        volatile uint32_t cg_lle_slp                       : 1 ;
        volatile uint32_t lle_pwrwkup_req_act              : 1 ;
        volatile uint32_t reg_go2slp_dr                    : 1 ;
        volatile uint32_t reg_go2slp_sys_dr                : 1 ;
        volatile uint32_t aon2_ctrl_reserved               : 13;
    }f;
}aon2_ctrl_REG_power_seq_signal_ctrl0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t bk_dcdc_en_slp                   : 1 ;
        volatile uint32_t bk_ldo12_en_slp                  : 1 ;
        volatile uint32_t sw_pd_flashio_slp                : 1 ;
        volatile uint32_t seq_xo_en_dig_slp                : 1 ;
        volatile uint32_t isob_dig2rf_slp                  : 1 ;
        volatile uint32_t seq_ldo_ant_hiz_slp              : 1 ;
        volatile uint32_t pll_en_slp                       : 1 ;
        volatile uint32_t rc16m_pow_en_slp                 : 1 ;
        volatile uint32_t sdadc_digpow_en_slp              : 1 ;
        volatile uint32_t sadc_digpow_en_slp               : 1 ;
        volatile uint32_t rc16m_en_slp                     : 1 ;
        volatile uint32_t sharemem_glc_sd_slp              : 1 ;
        volatile uint32_t sram0_sd_slp                     : 1 ;
        volatile uint32_t sram1_sd_slp                     : 1 ;
        volatile uint32_t sram2_sd_slp                     : 1 ;
        volatile uint32_t sram3_sd_slp                     : 1 ;
        volatile uint32_t sram4_sd_slp                     : 1 ;
        volatile uint32_t sram5_sd_slp                     : 1 ;
        volatile uint32_t sram6_sd_slp                     : 1 ;
        volatile uint32_t reg_dcdc_switch_mode             : 1 ;
        volatile uint32_t unused0                          : 12;
    }f;
}aon2_ctrl_REG_power_seq_signal_ctrl1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t dly_dcdcen_slp2act               : 2 ;
        volatile uint32_t dly_flashv33en_slp2act           : 2 ;
        volatile uint32_t dly_aonshort_slp2act             : 2 ;
        volatile uint32_t dly_pllen_slp2act                : 2 ;
        volatile uint32_t dly_rcen_slp2act                 : 2 ;
        volatile uint32_t dly_sys_cg_slp2act               : 2 ;
        volatile uint32_t dly_sys_rstn_slp2act             : 2 ;
        volatile uint32_t dly_lle_pd_slp2act               : 2 ;
        volatile uint32_t dly_lle_iso_slp2act              : 2 ;
        volatile uint32_t dly_lle_cg_slp2act               : 3 ;
        volatile uint32_t dly_lle_rstn_slp2act             : 3 ;
        volatile uint32_t dly_flashv33en_act2slp           : 3 ;
        volatile uint32_t unused1                          : 5 ;
    }f;
}aon2_ctrl_REG_power_seq_dly_ctrl0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t dly_lle_rstn_act2slp             : 3 ;
        volatile uint32_t dly_lle_cg_act2slp               : 3 ;
        volatile uint32_t dly_lle_iso_act2slp              : 3 ;
        volatile uint32_t dly_sys_rstn_act2slp             : 3 ;
        volatile uint32_t dly_sys_cg_act2slp               : 3 ;
        volatile uint32_t dly_sys_iso_act2slp              : 3 ;
        volatile uint32_t dly_seq_xo_en_act2slp            : 3 ;
        volatile uint32_t dly_isob_dig2rf_act2slp          : 3 ;
        volatile uint32_t dly_pllen_act2slp                : 3 ;
        volatile uint32_t dly_memen_act2slp                : 3 ;
        volatile uint32_t unused2                          : 2 ;
    }f;
}aon2_ctrl_REG_power_seq_dly_ctrl1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tbcu_cnt_lock                    : 1 ;
        volatile uint32_t short_time_valid                 : 1 ;
        volatile uint32_t us_time_valid                    : 1 ;
        volatile uint32_t wkup_int_msk                     : 1 ;
        volatile uint32_t short_time_int_msk               : 1 ;
        volatile uint32_t us_time_int_msk                  : 1 ;
        volatile uint32_t wkup_int_clr                     : 1 ;
        volatile uint32_t short_time_int_clr               : 1 ;
        volatile uint32_t us_time_int_clr                  : 1 ;
        volatile uint32_t wkup_int_stat                    : 1 ;
        volatile uint32_t short_time_int_stat              : 1 ;
        volatile uint32_t us_time_int_stat                 : 1 ;
        volatile uint32_t wkup_orig_int_stat               : 1 ;
        volatile uint32_t short_time_orig_int_stat         : 1 ;
        volatile uint32_t us_time_orig_int_stat            : 1 ;
        volatile uint32_t clk_lle_tbcu_mode                : 1 ;
        volatile uint32_t clk_lle_tbcu_en                  : 1 ;
        volatile uint32_t calib_mode                       : 2 ;
        volatile uint32_t unused3                          : 13;
    }f;
}aon2_ctrl_REG_TBCU_CTRL;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t bts_lock_cnt_lsb                 : 32;
    }f;
}aon2_ctrl_REG_LLE_TBCU_LOCK_BASETSCNT_LSB;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t bts_lock_cnt_hsb                 : 8 ;
        volatile uint32_t unused4                          : 24;
    }f;
}aon2_ctrl_REG_LLE_TBCU_LOCK_BASETSCNT_HSB;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sts_lock_cnt                     : 10;
        volatile uint32_t unused5                          : 22;
    }f;
}aon2_ctrl_REG_LLE_TBCU_LOCK_SUBTSCNT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t short_time                       : 32;
    }f;
}aon2_ctrl_REG_LLE_TBCU_SHORT_TIME;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t us_base_time_lsb                 : 32;
    }f;
}aon2_ctrl_REG_LLE_TBCU_US_TIME_L;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t us_base_time_hsb                 : 8 ;
        volatile uint32_t us_sub_time                      : 10;
        volatile uint32_t unused6                          : 14;
    }f;
}aon2_ctrl_REG_LLE_TBCU_US_TIME_H;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t unused7                          : 5 ;
        volatile uint32_t rf_seq_isobrtc                   : 1 ;
        volatile uint32_t reg_rstn_global_soft             : 1 ;
        volatile uint32_t unused8                          : 1 ;
        volatile uint32_t reg_rstn_tbcu_soft               : 1 ;
        volatile uint32_t unused9                          : 1 ;
        volatile uint32_t reg_rstn_aon_ctrl_soft           : 1 ;
        volatile uint32_t unused10                         : 1 ;
        volatile uint32_t reg_rstn_glc_soft                : 1 ;
        volatile uint32_t reg_bypass_wdt_aon2              : 1 ;
        volatile uint32_t reg_bypass_wdt_aon1              : 1 ;
        volatile uint32_t reg_bypass_wdt_sys               : 1 ;
        volatile uint32_t reg_bypass_wdt_por_cpu           : 1 ;
        volatile uint32_t unused11                         : 2 ;
        volatile uint32_t reg_bypass_pmu_bod               : 1 ;
        volatile uint32_t reg_en_clk_tbcu                  : 1 ;
        volatile uint32_t reg_en_clk_glc                   : 1 ;
        volatile uint32_t unused12                         : 10;
    }f;
}aon2_ctrl_REG_pwr_ctrl0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t unused13                         : 1 ;
        volatile uint32_t io_ie_aon_4to1                   : 4 ;
        volatile uint32_t unused14                         : 2 ;
        volatile uint32_t io_ie_aon_20to7                  : 14;
        volatile uint32_t unused15                         : 3 ;
        volatile uint32_t io_ie_aon_31to24                 : 8 ;
    }f;
}aon2_ctrl_REG_aon1_reg4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t unused16                         : 2 ;
        volatile uint32_t io_ie_aon_35to34                 : 2 ;
        volatile uint32_t unused17                         : 28;
    }f;
}aon2_ctrl_REG_aon1_reg6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t unused18                         : 1 ;
        volatile uint32_t io_pe_aon_4to1                   : 4 ;
        volatile uint32_t unused19                         : 2 ;
        volatile uint32_t io_pe_aon_20to7                  : 14;
        volatile uint32_t unused20                         : 3 ;
        volatile uint32_t io_pe_aon_31to24                 : 8 ;
    }f;
}aon2_ctrl_REG_aon1_reg7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t unused21                         : 2 ;
        volatile uint32_t io_pe_aon_35to34                 : 2 ;
        volatile uint32_t unused22                         : 28;
    }f;
}aon2_ctrl_REG_aon1_reg8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t unused23                         : 1 ;
        volatile uint32_t io_ps_aon_4to1                   : 4 ;
        volatile uint32_t unused24                         : 2 ;
        volatile uint32_t io_ps_aon_20to7                  : 14;
        volatile uint32_t unused25                         : 3 ;
        volatile uint32_t io_ps_aon_31to24                 : 8 ;
    }f;
}aon2_ctrl_REG_aon1_reg9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t unused26                         : 2 ;
        volatile uint32_t io_ps_aon_35to34                 : 2 ;
        volatile uint32_t unused27                         : 28;
    }f;
}aon2_ctrl_REG_aon1_reg10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t aon1_rtc_cnt_lsb                 : 32;
    }f;
}aon2_ctrl_REG_aon1_reg_rd11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t aon1_rtc_cnt_msb                 : 11;
        volatile uint32_t unused28                         : 21;
    }f;
}aon2_ctrl_REG_aon1_reg_rd12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t cnt_slp                          : 32;
    }f;
}aon2_ctrl_REG_aon1_reg_rd13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t boot_force                       : 1 ;
        volatile uint32_t boot_power_up                    : 1 ;
        volatile uint32_t unused29                         : 1 ;
        volatile uint32_t unused30                         : 1 ;
        volatile uint32_t unused31                         : 1 ;
        volatile uint32_t unused32                         : 1 ;
        volatile uint32_t unused33                         : 1 ;
        volatile uint32_t unused34                         : 1 ;
        volatile uint32_t pmu_pdr                          : 1 ;
        volatile uint32_t pmu_pvd                          : 1 ;
        volatile uint32_t unused35                         : 1 ;
        volatile uint32_t unused36                         : 1 ;
        volatile uint32_t power_cs                         : 4 ;
        volatile uint32_t unused37                         : 3 ;
        volatile uint32_t aon1_reg_latch_en                : 1 ;
        volatile uint32_t unused38                         : 1 ;
        volatile uint32_t unused39                         : 11;
    }f;
}aon2_ctrl_REG_pwr_ctrl_status0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_wakeup_pol_31to0             : 32;
    }f;
}aon2_ctrl_REG_sys_wakeup_pol0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_wakeup_pol_msb               : 4 ;
        volatile uint32_t unused40                         : 3 ;
        volatile uint32_t reg_wakeup_pol_lle               : 1 ;
        volatile uint32_t unused41                         : 24;
    }f;
}aon2_ctrl_REG_sys_wakeup_pol1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_wakeup_en_31to0              : 32;
    }f;
}aon2_ctrl_REG_sys_wakeup_en0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_wakeup_en_msb                : 4 ;
        volatile uint32_t unused42                         : 3 ;
        volatile uint32_t reg_wakeup_en_lle                : 1 ;
        volatile uint32_t unused43                         : 24;
    }f;
}aon2_ctrl_REG_sys_wakeup_en1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_wakeup_mode_0                : 32;
    }f;
}aon2_ctrl_REG_sys_wakeup_mode0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_wakeup_mode_1                : 32;
    }f;
}aon2_ctrl_REG_sys_wakeup_mode1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t reg_wakeup_mode_2                : 8 ;
        volatile uint32_t unused44                         : 6 ;
        volatile uint32_t reg_wakeup_mode_lle              : 2 ;
        volatile uint32_t unused45                         : 16;
    }f;
}aon2_ctrl_REG_sys_wakeup_mode2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t aon2_wk_source                   : 2 ;
        volatile uint32_t aon2_io_wk_source                : 8 ;
        volatile uint32_t unused46                         : 22;
    }f;
}aon2_ctrl_REG_aon2_wk_source;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t aon2_io_aon_i_low                : 32;
    }f;
}aon2_ctrl_REG_aon2_io_aon_i_low;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t aon2_io_aon_i_high               : 4 ;
        volatile uint32_t unused47                         : 28;
    }f;
}aon2_ctrl_REG_aon2_io_aon_i_high;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sw_cact2slp_p                    : 1 ;
        volatile uint32_t sw_cact2fact_p                   : 1 ;
        volatile uint32_t sw_fact2lact_p                   : 1 ;
        volatile uint32_t aon2_sleep_cnt_start_p           : 1 ;
        volatile uint32_t aon2_sleep_cnt_clr_p             : 1 ;
        volatile uint32_t unused48                         : 1 ;
        volatile uint32_t unused49                         : 1 ;
        volatile uint32_t unused50                         : 1 ;
        volatile uint32_t aon2_sleep_time_tgt_valid        : 1 ;
        volatile uint32_t fact2slp_fast                    : 1 ;
        volatile uint32_t sel_sys_llepd                    : 1 ;
        volatile uint32_t unused51                         : 1 ;
        volatile uint32_t unused52                         : 1 ;
        volatile uint32_t unused53                         : 1 ;
        volatile uint32_t io_latch                         : 1 ;
        volatile uint32_t io_ds                            : 1 ;
        volatile uint32_t aon2_wk_source_en_p              : 1 ;
        volatile uint32_t reg_rcmfd_cg_mode                : 1 ;
        volatile uint32_t reg_rcmfd_cg                     : 1 ;
        volatile uint32_t reg_slp_ctrl                     : 1 ;
        volatile uint32_t unused54                         : 1 ;
        volatile uint32_t lp_start                         : 1 ;
        volatile uint32_t sw_fact2cact_p                   : 1 ;
        volatile uint32_t unused55                         : 9 ;
    }f;
}aon2_ctrl_REG_aon2_sleep_ctrl_1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t aon2_sleep_cnt                   : 32;
    }f;
}aon2_ctrl_REG_aon2_sleep_cnt_rd;

typedef struct
{
volatile aon2_ctrl_REG_power_seq_signal_ctrl0                        power_seq_signal_ctrl0        ; //0x0
volatile aon2_ctrl_REG_power_seq_signal_ctrl1                        power_seq_signal_ctrl1        ; //0x4
volatile aon2_ctrl_REG_power_seq_dly_ctrl0                           power_seq_dly_ctrl0           ; //0x8
volatile aon2_ctrl_REG_power_seq_dly_ctrl1                           power_seq_dly_ctrl1           ; //0xC
volatile aon2_ctrl_REG_TBCU_CTRL                                     TBCU_CTRL                     ; //0x10
volatile aon2_ctrl_REG_LLE_TBCU_LOCK_BASETSCNT_LSB                   LLE_TBCU_LOCK_BASETSCNT_LSB   ; //0x14
volatile aon2_ctrl_REG_LLE_TBCU_LOCK_BASETSCNT_HSB                   LLE_TBCU_LOCK_BASETSCNT_HSB   ; //0x18
volatile aon2_ctrl_REG_LLE_TBCU_LOCK_SUBTSCNT                        LLE_TBCU_LOCK_SUBTSCNT        ; //0x1C
volatile aon2_ctrl_REG_LLE_TBCU_SHORT_TIME                           LLE_TBCU_SHORT_TIME           ; //0x20
volatile aon2_ctrl_REG_LLE_TBCU_US_TIME_L                            LLE_TBCU_US_TIME_L            ; //0x24
volatile aon2_ctrl_REG_LLE_TBCU_US_TIME_H                            LLE_TBCU_US_TIME_H            ; //0x28
volatile aon2_ctrl_REG_pwr_ctrl0                                     pwr_ctrl0                     ; //0x2C
volatile aon2_ctrl_REG_aon1_reg4                                     aon1_reg4                     ; //0x30
volatile aon2_ctrl_REG_aon1_reg6                                     aon1_reg6                     ; //0x34
volatile aon2_ctrl_REG_aon1_reg7                                     aon1_reg7                     ; //0x38
volatile aon2_ctrl_REG_aon1_reg8                                     aon1_reg8                     ; //0x3C
volatile aon2_ctrl_REG_aon1_reg9                                     aon1_reg9                     ; //0x40
volatile aon2_ctrl_REG_aon1_reg10                                    aon1_reg10                    ; //0x44
volatile aon2_ctrl_REG_aon1_reg_rd11                                 aon1_reg_rd11                 ; //0x48
volatile aon2_ctrl_REG_aon1_reg_rd12                                 aon1_reg_rd12                 ; //0x4C
volatile aon2_ctrl_REG_aon1_reg_rd13                                 aon1_reg_rd13                 ; //0x50
volatile aon2_ctrl_REG_pwr_ctrl_status0                              pwr_ctrl_status0              ; //0x54
volatile aon2_ctrl_REG_sys_wakeup_pol0                               sys_wakeup_pol0               ; //0x58
volatile aon2_ctrl_REG_sys_wakeup_pol1                               sys_wakeup_pol1               ; //0x5C
volatile aon2_ctrl_REG_sys_wakeup_en0                                sys_wakeup_en0                ; //0x60
volatile aon2_ctrl_REG_sys_wakeup_en1                                sys_wakeup_en1                ; //0x64
volatile aon2_ctrl_REG_sys_wakeup_mode0                              sys_wakeup_mode0              ; //0x68
volatile aon2_ctrl_REG_sys_wakeup_mode1                              sys_wakeup_mode1              ; //0x6C
volatile aon2_ctrl_REG_sys_wakeup_mode2                              sys_wakeup_mode2              ; //0x70
volatile aon2_ctrl_REG_aon2_wk_source                                aon2_wk_source                ; //0x74
volatile aon2_ctrl_REG_aon2_io_aon_i_low                             aon2_io_aon_i_low             ; //0x78
volatile aon2_ctrl_REG_aon2_io_aon_i_high                            aon2_io_aon_i_high            ; //0x7C
volatile uint32_t                                                    null_reg0                     ; //0x80
volatile aon2_ctrl_REG_aon2_sleep_ctrl_1                             aon2_sleep_ctrl_1             ; //0x84
volatile aon2_ctrl_REG_aon2_sleep_cnt_rd                             aon2_sleep_cnt_rd             ; //0x88
}aon2_ctrl_REG_H;

#endif //aon2_ctrl_REG__H
