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
// File         : ingasdm_reg.h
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
#ifndef INGASDM_REG__H
#define INGASDM_REG__H

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_dig_en                      : 1 ;
        volatile uint32_t asdm_dig_l_en                    : 1 ;
        volatile uint32_t asdm_posedge_sample              : 1 ;
        volatile uint32_t asdm_hpf_en                      : 1 ;
        volatile uint32_t asdm_hpf_fb_dis                  : 1 ;
        volatile uint32_t asdm_l_inv                       : 1 ;
        volatile uint32_t asdm_dmic_sel                    : 1 ;
        volatile uint32_t asdm_downsample_sel              : 1 ;
        volatile uint32_t unused0                          : 24;
    }f;
}ingasdm_REG_ASDM_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_sr                          : 9 ;
        volatile uint32_t asdm_sr_update                   : 1 ;
        volatile uint32_t unused1                          : 22;
    }f;
}ingasdm_REG_ASDM_SR_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_clr                         : 1 ;
        volatile uint32_t unused2                          : 31;
    }f;
}ingasdm_REG_ASDM_CLR_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_mute_l                      : 1 ;
        volatile uint32_t asdm_fadedis_l                   : 1 ;
        volatile uint32_t asdm_vol_step                    : 8 ;
        volatile uint32_t asdm_volzero_flag_l              : 1 ;
        volatile uint32_t unused3                          : 21;
    }f;
}ingasdm_REG_ASDM_MUTE_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_vol_l                       : 14;
        volatile uint32_t unused4                          : 18;
    }f;
}ingasdm_REG_ASDM_VOL_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_dout                        : 32;
    }f;
}ingasdm_REG_ASDM_DOUT_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_hpf_coef                    : 12;
        volatile uint32_t unused5                          : 20;
    }f;
}ingasdm_REG_ASDM_HPF_COEF_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_rx_flg                      : 1 ;
        volatile uint32_t asdm_rx_flg_clr                  : 1 ;
        volatile uint32_t unused6                          : 30;
    }f;
}ingasdm_REG_ASDM_RX_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_agc_sel                     : 1 ;
        volatile uint32_t asdm_max_level                   : 5 ;
        volatile uint32_t unused7                          : 26;
    }f;
}ingasdm_REG_ASDM_AGC_CTRL0_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_frame_time                  : 12;
        volatile uint32_t unused8                          : 20;
    }f;
}ingasdm_REG_ASDM_AGC_CTRL1_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_noise_th                    : 5 ;
        volatile uint32_t asdm_noise_mode                  : 1 ;
        volatile uint32_t asdm_noise_gt_en                 : 1 ;
        volatile uint32_t asdm_noise_gt_mode               : 1 ;
        volatile uint32_t asdm_noise_hold                  : 5 ;
        volatile uint32_t unused9                          : 19;
    }f;
}ingasdm_REG_ASDM_AGC_CTRL2_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t asdm_agc_mute                    : 1 ;
        volatile uint32_t unused10                         : 31;
    }f;
}ingasdm_REG_ASDM_AGC_ST_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t ASDM_L_DEM                       : 1 ;
        volatile uint32_t ASDM_L_IBSEL_BUF                 : 3 ;
        volatile uint32_t ASDM_L_IBSEL_CMP                 : 3 ;
        volatile uint32_t ASDM_L_IBSEL_OTA1                : 3 ;
        volatile uint32_t ASDM_L_IBSEL_OTA2                : 3 ;
        volatile uint32_t ASDM_L_PD                        : 1 ;
        volatile uint32_t unused11                         : 18;
    }f;
}ingasdm_REG_ASDM_ANA_CTRL0_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t ASDM_PGA_EN_IBIAS                : 1 ;
        volatile uint32_t unused12                         : 31;
    }f;
}ingasdm_REG_ASDM_PGA_EN_IBIAS_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t PGA_L_GAINBOOST_SEL              : 2 ;
        volatile uint32_t PGA_L_IBIAS_SEL                  : 3 ;
        volatile uint32_t PGA_L_MUTE                       : 1 ;
        volatile uint32_t PGA_L_MODE                       : 1 ;
        volatile uint32_t PGA_L_PD                         : 1 ;
        volatile uint32_t PGA_L_RINSHORT_MIC               : 1 ;
        volatile uint32_t PGA_L_HPM                        : 1 ;
        volatile uint32_t unused13                         : 22;
    }f;
}ingasdm_REG_PGA_L_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t PGA_L_VOL_MIC                    : 6 ;
        volatile uint32_t unused14                         : 26;
    }f;
}ingasdm_REG_PGA_L_VOL_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t MICBIAS_EN                       : 1 ;
        volatile uint32_t MICBIAS_BIAS_SEL                 : 2 ;
        volatile uint32_t MICBIAS_VSEL                     : 1 ;
        volatile uint32_t unused15                         : 28;
    }f;
}ingasdm_REG_MICBIAS_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t vld_asdm_ana_clk                 : 1 ;
        volatile uint32_t vld_asdm_ana_clk_n               : 1 ;
        volatile uint32_t vld_scan_clk                     : 1 ;
        volatile uint32_t vld_clk_div_p                    : 1 ;
        volatile uint32_t vld_clk_odd                      : 1 ;
        volatile uint32_t vld_clk_out_tmp                  : 1 ;
        volatile uint32_t vld_u_asdm_clkdiv_scan_clk       : 1 ;
        volatile uint32_t unused16                         : 1 ;
        volatile uint32_t cic_din_l_bypass                 : 1 ;
        volatile uint32_t cic_din_l_clk_sample_posedge     : 1 ;
        volatile uint32_t unused17                         : 6 ;
        volatile uint32_t clk_gate_ctrl                    : 12;
        volatile uint32_t unused18                         : 4 ;
    }f;
}ingasdm_REG_CKGT_CTRL_ADDR;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t fifo_full                        : 1 ;
        volatile uint32_t fifo_empty                       : 1 ;
        volatile uint32_t fifo_clear                       : 1 ;
        volatile uint32_t fifo_en                          : 1 ;
        volatile uint32_t unused19                         : 4 ;
        volatile uint32_t fifo_count                       : 3 ;
        volatile uint32_t unused20                         : 1 ;
        volatile uint32_t fifo_depth                       : 3 ;
        volatile uint32_t unused21                         : 1 ;
        volatile uint32_t int_rx_flg_en                    : 1 ;
        volatile uint32_t int_fifo_full_en                 : 1 ;
        volatile uint32_t int_fifo_empty_en                : 1 ;
        volatile uint32_t fifo_trig                        : 3 ;
        volatile uint32_t unused22                         : 10;
    }f;
}ingasdm_REG_FIFO_ADDR;

typedef struct
{
volatile ingasdm_REG_ASDM_CTRL_ADDR                                  ASDM_CTRL_ADDR                ; //0x0
volatile ingasdm_REG_ASDM_SR_ADDR                                    ASDM_SR_ADDR                  ; //0x4
volatile ingasdm_REG_ASDM_CLR_ADDR                                   ASDM_CLR_ADDR                 ; //0x8
volatile ingasdm_REG_ASDM_MUTE_CTRL_ADDR                             ASDM_MUTE_CTRL_ADDR           ; //0xC
volatile ingasdm_REG_ASDM_VOL_CTRL_ADDR                              ASDM_VOL_CTRL_ADDR            ; //0x10
volatile ingasdm_REG_ASDM_DOUT_ADDR                                  ASDM_DOUT_ADDR                ; //0x14
volatile ingasdm_REG_ASDM_HPF_COEF_ADDR                              ASDM_HPF_COEF_ADDR            ; //0x18
volatile ingasdm_REG_ASDM_RX_CTRL_ADDR                               ASDM_RX_CTRL_ADDR             ; //0x1C
volatile ingasdm_REG_ASDM_AGC_CTRL0_ADDR                             ASDM_AGC_CTRL0_ADDR           ; //0x20
volatile ingasdm_REG_ASDM_AGC_CTRL1_ADDR                             ASDM_AGC_CTRL1_ADDR           ; //0x24
volatile ingasdm_REG_ASDM_AGC_CTRL2_ADDR                             ASDM_AGC_CTRL2_ADDR           ; //0x28
volatile ingasdm_REG_ASDM_AGC_ST_ADDR                                ASDM_AGC_ST_ADDR              ; //0x2C
volatile ingasdm_REG_ASDM_ANA_CTRL0_ADDR                             ASDM_ANA_CTRL0_ADDR           ; //0x30
volatile ingasdm_REG_ASDM_PGA_EN_IBIAS_ADDR                          ASDM_PGA_EN_IBIAS_ADDR        ; //0x34
volatile uint32_t                                                    null_reg0                     ; //0x38
volatile ingasdm_REG_PGA_L_CTRL_ADDR                                 PGA_L_CTRL_ADDR               ; //0x3C
volatile ingasdm_REG_PGA_L_VOL_CTRL_ADDR                             PGA_L_VOL_CTRL_ADDR           ; //0x40
volatile ingasdm_REG_MICBIAS_CTRL_ADDR                               MICBIAS_CTRL_ADDR             ; //0x44
volatile ingasdm_REG_CKGT_CTRL_ADDR                                  CKGT_CTRL_ADDR                ; //0x48
volatile ingasdm_REG_FIFO_ADDR                                       FIFO_ADDR                     ; //0x4C
}ingasdm_REG_H;

#endif //ingasdm_REG__H
