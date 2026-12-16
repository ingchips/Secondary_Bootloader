// ----------------------------------------------------------------------------
// Copyright Message                                                           
// ----------------------------------------------------------------------------
//                                                                             
// INGCHIPS confidential and proprietary.                                      
// COPYRIGHT (c) 2018 by INGCHIPS                                              
//                                                                             
// All rights are reserved. Reproduction in whole or in part is                
// prohibited without the written consent of the copyright owner.              
//                                                                             
// ----------------------------------------------------------------------------
// Design Information                                                          
// ----------------------------------------------------------------------------
//                                                                             
// File         : ingsim_common.c
//                                                                             
// Author       : Lujie JI
//                                                                             
// Organisation : INGCHIPS                                                     
//                                                                             
// Date         :                    
//                                                                             
// Revision     :                                                              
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
// 2025/08/04 Lujie JI        v1.0.0    Create
// 2025/08/13 Lujie JI        v1.0.1    add LLE functions
// 2025/08/15 Lujie JI        v1.0.2    add LLECalibration
//                                      change SetSlpWkupSource, SetDpslpWkupSource
//                                      delete SetSlpWkupSourceEn, SetDpslpWkupSourceEn
// 2025/08/19 Lujie JI        v1.0.3    refresh ROM code map
// ========== =============== ========= =======================================

#ifndef ESB_COMMON__C
#define ESB_COMMON__C

#include "ingval_soc.h"
#include "esb_common.h"

const uint32_t CommonLibVersion = 0x01000300;
const uint32_t CommonLibDate    = 0x20250819;

////////////////////////////////////////
//  Version
////////////////////////////////////////
/*
void PrintCommonLibVersion(void)
{
  printf("CommonLib Version v%0d.%0d.%0d\n", CommonLibVersion>>24, (CommonLibVersion&0x00ff0000)>>16, CommonLibVersion&0xffff);
  printf("CommonLib Date %x\n", CommonLibDate);
}
*/
////////////////////////////////////////
//  CM3
////////////////////////////////////////
#include "cm3.h"
//void NVIC_SetVectorTable(int NVIC_VectTab, int Offset)
//{ 
//    /* Check the parameters */ 
//    SCB->VTOR = NVIC_VectTab | (Offset & (int)0xFFFFFF80);
//}

void NVIC_ClearPendingIRQ(IRQn_Type IRQn)
{
    NVIC->ICPR[((int)(IRQn) >> 5)] = (1 << ((int)(IRQn) & 0x1F)); /* Clear pending interrupt */
}

void NVIC_EnableIRQ(IRQn_Type IRQn)
{
    NVIC->ISER[((int)(IRQn) >> 5)] = (1 << ((int)(IRQn) & 0x1F)); /* enable interrupt */
}

void NVIC_DisableIRQ(IRQn_Type IRQn)
{
    NVIC->ICER[((int)(IRQn) >> 5)] = (1UL << ((int)(IRQn) & 0x1F)); /* disable interrupt */
}

void NVIC_SystemReset(void)
{
    __asm volatile ("dsb 0xF");
    
    SCB->AIRCR  = ((0x5FA << SCB_AIRCR_VECTKEY_Pos)      |
                   (SCB->AIRCR & SCB_AIRCR_PRIGROUP_Msk) |
                   SCB_AIRCR_SYSRESETREQ_Msk);                   /* Keep priority group unchanged */
    __asm volatile ("dsb 0xF");
    while(1);                                                    /* wait until reset */
}

__inline void NVIC_SetPriorityGrouping(uint32_t PriorityGroup)
{
    uint32_t tmp;
    
    tmp &= ~((uint32_t)0x700);               
    tmp |= ((PriorityGroup & 0x7) << 8);
    tmp = 0x05FA0000 | tmp;
    SCB->AIRCR = tmp;
}
////////////////////////////////////////
//  Clock
////////////////////////////////////////
/*
void PllOpen(void)
{
    aon1_ctrl_reg->pll_ctrl_reg.f.pll_en = 0x1;
    while(sys_ctrl_reg->pll_ctrl_reg.f.pll_lock_reg==0x0);
}

void PllClose(void)
{
    aon1_ctrl_reg->pll_ctrl_reg.f.pll_en = 0x0;
    while(sys_ctrl_reg->pll_ctrl_reg.f.pll_lock_reg==0x1);
}

void OSC32KOpen(void)
{
    aon1_ctrl_reg->aon1_reg0.f.int_reg_io_osc_en = 0x1;
}

void OSC32KClose(void)
{
    aon1_ctrl_reg->aon1_reg0.f.int_reg_io_osc_en = 0x0;
}

void RC16MOpen(void)
{
    aon1_ctrl_reg->PMU_CFG3.f.rc16m_en = 0x1;
}

void RC16MClose(void)
{
    aon1_ctrl_reg->PMU_CFG3.f.rc16m_en = 0x0;
}

void RC2MSWOpen(void)
{
    if(aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en_mode == 1){
        aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en = 0x1;
        aon1_ctrl_reg->aon1_reg4.f.reg_rcmfd_clk_en = 0x1;
    }
    else{
        aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en = 0x1;
        aon1_ctrl_reg->aon1_reg4.f.reg_rcmfd_clk_en = 0x1;
        aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en_mode = 0x1;
    }
}

void RC2MSWClose(void)
{
    if(aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en_mode == 1){
        aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en = 0x0;
        aon1_ctrl_reg->aon1_reg4.f.reg_rcmfd_clk_en = 0x0;
    }
    else{
        aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en = 0x0;
        aon1_ctrl_reg->aon1_reg4.f.reg_rcmfd_clk_en = 0x0;
        aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en_mode = 0x1;
    }
}

void RC2MHWCtrl(void)
{
    if(aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en_mode == 1){
        aon1_ctrl_reg->aon1_reg0.f.reg_rcmfd_en_mode = 0x0;
        if(aon1_ctrl_reg->aon1_reg4.f.reg_rcmfd_clk_en == 0x0){
            aon1_ctrl_reg->aon1_reg4.f.reg_rcmfd_clk_en = 0x1;
        }
    }
}

void ClkRFRCnSel(uint8_t Sel)
{
    uint8_t pll_en;
    uint8_t sel_hclk;
    uint8_t sel_clk_flash;

    if(aon1_ctrl_reg->aon1_reg4.f.reg_sel_clkrf_rcn_sys != Sel){
        pll_en = aon1_ctrl_reg->pll_ctrl_reg.f.pll_en;
        sel_hclk = aon1_ctrl_reg->aon1_reg5.f.sel_hclk;
        sel_clk_flash = aon1_ctrl_reg->aon1_reg5.f.sel_clk_flash;

        aon1_ctrl_reg->aon1_reg5.f.sel_hclk = 0x0;
        aon1_ctrl_reg->aon1_reg5.f.sel_clk_flash = 0x0;
        PllClose();

        if(Sel==0x0){
            aon1_ctrl_reg->PMU_CFG3.f.rc16m_en = 0x1;
            aon1_ctrl_reg->aon1_reg4.f.reg_sel_clkrf_rcn_sys = Sel;
        }
        else if(Sel==0x1){
            aon1_ctrl_reg->aon1_reg4.f.reg_sel_clkrf_rcn_sys = Sel;
            aon1_ctrl_reg->PMU_CFG3.f.rc16m_en = 0x0;
        }

        if(pll_en==0x1) {
            PllOpen();
        }
        aon1_ctrl_reg->aon1_reg5.f.sel_hclk = sel_hclk;
        aon1_ctrl_reg->aon1_reg5.f.sel_clk_flash = sel_clk_flash;

    }
}

void HCLKConfig(uint8_t Sel, uint8_t Denom)
{
    if((aon1_ctrl_reg->aon1_reg5.f.sel_hclk!= Sel) || (aon1_ctrl_reg->aon1_reg5.f.div_hclk_denom != Denom)){
        if(Sel==0x0){
            aon1_ctrl_reg->aon1_reg5.f.sel_hclk = 0x0;
            aon1_ctrl_reg->aon1_reg5.f.div_hclk_denom = Denom;
            aon1_ctrl_reg->aon1_reg5.f.div_hclk_update = 1;
            aon1_ctrl_reg->aon1_dly_ctrl1.f.dly_sys_pd_slp2act = 1;
        }
        else if(Sel==0x1){
            aon1_ctrl_reg->aon1_reg5.f.div_hclk_denom = Denom;
            aon1_ctrl_reg->aon1_reg5.f.div_hclk_update = 1;
            aon1_ctrl_reg->aon1_reg5.f.sel_hclk = 0x1;
            aon1_ctrl_reg->aon1_dly_ctrl1.f.dly_sys_pd_slp2act = 5;//wait pll lock
        }
    }
}

void FlashCLKConfig(uint8_t Sel, uint8_t Denom)
{
    if((aon1_ctrl_reg->aon1_reg5.f.sel_clk_flash!= Sel) || (aon1_ctrl_reg->aon1_reg5.f.div_flash_denom != Denom)){
        if(Sel==0x0){
            aon1_ctrl_reg->aon1_reg5.f.sel_clk_flash = 0x0;
            aon1_ctrl_reg->aon1_reg5.f.div_flash_denom = Denom;
            aon1_ctrl_reg->aon1_reg5.f.div_flash_update = 1;
        }
        else if(Sel==0x1){
            aon1_ctrl_reg->aon1_reg5.f.sel_clk_flash = 0x1;
            aon1_ctrl_reg->aon1_reg5.f.div_flash_denom = Denom;
            aon1_ctrl_reg->aon1_reg5.f.div_flash_update = 1;
        }
    }
}

void Sel32KSource(uint8_t Sel)
{
  if(Sel==0x0){
    aon1_ctrl_reg->aon1_reg0.f.int_reg_en_rc32k = 0x1;
    aon1_ctrl_reg->aon1_reg0.f.int_reg_sel_clk_32k_source = Sel;   
    while(sys_ctrl_reg->vld_clk_rd.f.vld_clk0_clk_32k_sw!=0x1);
    while(sys_ctrl_reg->vld_clk_rd.f.vld_clk1_clk_32k_sw!=0x0);
    aon1_ctrl_reg->aon1_reg0.f.int_reg_io_osc_en = 0x0;
  }
  else{
    aon1_ctrl_reg->aon1_reg0.f.int_reg_io_osc_en = 0x1;
    aon1_ctrl_reg->aon1_reg0.f.int_reg_sel_clk_32k_source = Sel;
    while(sys_ctrl_reg->vld_clk_rd.f.vld_clk0_clk_32k_sw!=0x0);
    while(sys_ctrl_reg->vld_clk_rd.f.vld_clk1_clk_32k_sw!=0x1);
    aon1_ctrl_reg->aon1_reg0.f.int_reg_en_rc32k = 0x0;
  }
}
*/
////////////////////////////////////////
//  IOMUX
////////////////////////////////////////
//FuncSel Map
#ifdef LE_DEBUG_IO
const uint16_t IOMUXFuncSelMap[42][10] = {
    0xFFFE,   0x557F,   0x4495,   0x40,     0x1004,   0xFF94,   0x1FFF,   0x100,    0x1C04,          0x27E, // IOMuxFuncSelMap_io0
    0xFFFE,   0xAABF,   0x892A,   0x80,     0x2008,   0xFF98,   0x2FFF,   0x200,    0x5C08,          0x27E, // IOMuxFuncSelMap_io1
    0xFFFE,   0x557F,   0x245,    0x101,    0x4010,   0xFF90,   0x4FFF,   0x400,    0x9C10,          0x2FE, // IOMuxFuncSelMap_io2
    0xFFFE,   0xAABF,   0x49A,    0x202,    0x8020,   0xFFD0,   0x8FFF,   0x800,    0x3C20,          0x37E, // IOMuxFuncSelMap_io3
    0xFFFF,   0x557F,   0x1925,   0x404,    0x40,     0xFFB5,   0xFFF,    0x1001,   0x1C40,          0x27E, // IOMuxFuncSelMap_io4
    0xFFFE,   0xAABF,   0x324A,   0x808,    0x80,     0xFF9A,   0xFFF,    0x2002,   0x1C80,          0x27F, // IOMuxFuncSelMap_io5
    0xFFFE,   0x557F,   0x495,    0x1010,   0x1100,   0xFF90,   0xFFF,    0x4004,   0x1D00,          0x2FE, // IOMuxFuncSelMap_io6
    0xFFFE,   0xAABF,   0x192A,   0x2020,   0x2200,   0xFF90,   0xFFF,    0x8008,   0x5E00,          0x37E, // IOMuxFuncSelMap_io7
    0xFFFE,   0x557F,   0x5245,   0x4000,   0x4400,   0xFF94,   0xFFF,    0x10,     0x9C05,          0x27E, // IOMuxFuncSelMap_io8
    0xFFFE,   0xAABF,   0x949A,   0x8000,   0x8800,   0xFF98,   0xFFF,    0x20,     0x3C0A,          0x27E, // IOMuxFuncSelMap_io9
    0xFFFE,   0x557F,   0x1925,   0x1,      0x1,      0xFF91,   0xFFF,    0x40,     0x1C10,          0x2FE, // IOMuxFuncSelMap_io10
    0xFFFE,   0xAABF,   0x24A,    0x2,      0x2,      0xFF92,   0xFFF,    0x80,     0x1C20,          0x37F, // IOMuxFuncSelMap_io11
    0xFFFE,   0x557F,   0x2495,   0x44,     0x1004,   0xFF94,   0x1FFF,   0x100,    0x1C40,          0x27E, // IOMuxFuncSelMap_io12
    0xFFFE,   0xAABF,   0x292A,   0x88,     0x2008,   0xFF98,   0x2FFF,   0x200,    0x5C80,          0x27E, // IOMuxFuncSelMap_io13
    0xFFFE,   0x557F,   0x2245,   0x110,    0x4010,   0xFF90,   0x4FFF,   0x400,    0x9D00,          0x2FE, // IOMuxFuncSelMap_io14
    0xFFFE,   0xAABF,   0x249A,   0x220,    0x8020,   0xFF90,   0x8FFF,   0x800,    0x1E00,          0x37E, // IOMuxFuncSelMap_io15
    0xFFFE,   0x557F,   0x6925,   0x400,    0x40,     0xFF95,   0xFFF,    0x1001,   0x1C04,          0x27E, // IOMuxFuncSelMap_io16
    0xFFFE,   0xAABF,   0x824A,   0x800,    0x80,     0xFF9A,   0xFFF,    0x2002,   0x1C08,          0x27F, // IOMuxFuncSelMap_io17
    0xFFFE,   0xAABF,   0x490,    0x1001,   0x1100,   0xFF90,   0xFFF,    0x4004,   0x1C10,          0x2FE, // IOMuxFuncSelMap_io18
    0xFFFE,   0x557F,   0x920,    0x2002,   0x2200,   0xFF90,   0xFFF,    0x8008,   0x5C20,          0x37E, // IOMuxFuncSelMap_io19
    0xFFFE,   0xAABF,   0x2240,   0x4004,   0x4400,   0xFF94,   0xFFF,    0x10,     0x9C41,          0x27E, // IOMuxFuncSelMap_io20
    0xFFFE,   0x557F,   0x3495,   0x8008,   0x8800,   0xFF98,   0xFFF,    0x20,     0x1C82,          0x27E, // IOMuxFuncSelMap_io21
    0xFFFE,   0xAABF,   0x392A,   0x10,     0x1,      0xFF91,   0xFFF,    0x40,     0x1D00,          0x2FE, // IOMuxFuncSelMap_io22
    0xE202,   0x5553,   0x3445,   0x20,     0x2,      0x8082,   0x8F8,    0x80,     0x200,           0x155, // IOMuxFuncSelMap_io23
    0xE404,   0xAAA5,   0x499A,   0x40,     0x4,      0x104,    0x1379,   0x100,    0x4,             0x22A, // IOMuxFuncSelMap_io24
    0xE808,   0x5549,   0x8225,   0x80,     0x8,      0x218,    0x247A,   0x200,    0x8,             0x54, // IOMuxFuncSelMap_io25
    0xF010,   0xAA93,   0x44A,    0x101,    0x10,     0x400,    0x48FC,   0x400,    0x10,            0xAA, // IOMuxFuncSelMap_io26
    0xE020,   0x5565,   0x995,    0x202,    0x20,     0x800,    0x8378,   0x800,    0x20,            0x154, // IOMuxFuncSelMap_io27
    0x0,      0xAA80,   0xA,      0x404,    0x40,     0x0,      0x0,      0x1001,   0x40,            0x0, // IOMuxFuncSelMap_io28
    0x0,      0x5540,   0x5,      0x808,    0x80,     0x0,      0x0,      0x2002,   0x80,            0x0, // IOMuxFuncSelMap_io29
    0xE040,   0xAA89,   0x122A,   0x1010,   0x100,    0x1004,   0x478,    0x4004,   0x100,           0x22A, // IOMuxFuncSelMap_io30
    0xE080,   0x5553,   0x445,    0x2020,   0x200,    0x2008,   0x8F8,    0x8008,   0x200,           0x54, // IOMuxFuncSelMap_io31
    0xE100,   0xAAA5,   0x499A,   0x4000,   0x400,    0x4010,   0x378,    0x10,     0x5,             0xAA, // IOMuxFuncSelMap_io32
    0x0,      0x5540,   0x8005,   0x8000,   0x800,    0x0,      0x0,      0x20,     0xA,             0x0, // IOMuxFuncSelMap_io33
    0x0,      0xAA80,   0xA,      0x1,      0x1,      0x0,      0x0,      0x40,     0x10,            0x0, // IOMuxFuncSelMap_io34
    0x0,      0x5540,   0x5,      0x2,      0x2,      0x0,      0x0,      0x80,     0x20,            0x0, // IOMuxFuncSelMap_io35
    0x4,      0x0,      0x0,      0x0,      0x0,      0x100,    0x0,      0x0,      0x0,             0x0, // IOMuxFuncSelMap_io36
    0x2,      0x0,      0x0,      0x0,      0x0,      0x80,     0x0,      0x0,      0x0,             0x0, // IOMuxFuncSelMap_io37
    0x8,      0x0,      0x0,      0x0,      0x0,      0x200,    0x0,      0x0,      0x0,             0x0, // IOMuxFuncSelMap_io38
    0x10,     0x0,      0x0,      0x0,      0x0,      0x400,    0x0,      0x0,      0x0,             0x0, // IOMuxFuncSelMap_io39
    0x20,     0x0,      0x0,      0x0,      0x0,      0x800,    0x0,      0x0,      0x0,             0x0, // IOMuxFuncSelMap_io40
    0x40,     0x0,      0x0,      0x0,      0x0,      0x1000,   0x0,      0x0,      0x0,             0x0, // IOMuxFuncSelMap_io41
};
#endif

/*
// IO OutputSel Map
const uint16_t IOMUXOutputSelMap_swdo[3]                               = {        0x10,     0x0,             0x0,};
const uint16_t IOMUXOutputSelMap_spi0_clk_out[3]                       = {        0xFFFF,   0xFF,            0x20,};
const uint16_t IOMUXOutputSelMap_spi0_csn_out[3]                       = {        0xFFFF,   0x17F,           0x10,};
const uint16_t IOMUXOutputSelMap_spi0_hold_out[3]                      = {        0xFFFF,   0x27F,           0x40,};
const uint16_t IOMUXOutputSelMap_spi0_wp_out[3]                        = {        0xFFFF,   0x47F,           0x80,};
const uint16_t IOMUXOutputSelMap_spi0_miso_out[3]                      = {        0xFFFF,   0x87F,           0x100,};
const uint16_t IOMUXOutputSelMap_spi0_mosi_out[3]                      = {        0xFFFF,   0x407F,          0x200,};
const uint16_t IOMUXOutputSelMap_spi1_clk_out[3]                       = {        0xFFFF,   0x807F,          0x0,};
const uint16_t IOMUXOutputSelMap_spi1_csn_out[3]                       = {        0xFFFF,   0x7F,            0x1,};
const uint16_t IOMUXOutputSelMap_spi1_miso_out[3]                      = {        0xFFFF,   0xFF,            0x0,};
const uint16_t IOMUXOutputSelMap_spi1_mosi_out[3]                      = {        0xFFFF,   0x17F,           0x0,};
const uint16_t IOMUXOutputSelMap_spi1_hold_out[3]                      = {        0xFFFF,   0x27F,           0x0,};
const uint16_t IOMUXOutputSelMap_spi1_wp_out[3]                        = {        0xFFFF,   0x47F,           0x0,};
const uint16_t IOMUXOutputSelMap_uart0_txd[3]                          = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXOutputSelMap_uart0_rts[3]                          = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXOutputSelMap_uart1_txd[3]                          = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXOutputSelMap_uart1_rts[3]                          = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXOutputSelMap_i2c0_scl_o[3]                         = {        0xFFFF,   0x84FF,          0x0,};
const uint16_t IOMUXOutputSelMap_i2c0_sda_o[3]                         = {        0xFFFF,   0x97F,           0x1,};
const uint16_t IOMUXOutputSelMap_i2s_bclk_o[3]                         = {        0xFFFF,   0x427F,          0x0,};
const uint16_t IOMUXOutputSelMap_i2s_lrclk_o[3]                        = {        0xFFFF,   0x84FF,          0x0,};
const uint16_t IOMUXOutputSelMap_i2s_dout[3]                           = {        0xFFFF,   0x97F,           0x1,};
const uint16_t IOMUXOutputSelMap_pwm_0a[3]                             = {        0x5555,   0xAAA9,          0xA,};
const uint16_t IOMUXOutputSelMap_pwm_0b[3]                             = {        0xAAAA,   0x5556,          0x5,};
const uint16_t IOMUXOutputSelMap_pwm_1a[3]                             = {        0x5555,   0xAAA9,          0xA,};
const uint16_t IOMUXOutputSelMap_pwm_1b[3]                             = {        0xAAAA,   0x5556,          0x5,};
const uint16_t IOMUXOutputSelMap_pwm_2a[3]                             = {        0x5555,   0xAAA9,          0xA,};
const uint16_t IOMUXOutputSelMap_pwm_2b[3]                             = {        0xAAAA,   0x5556,          0x5,};
const uint16_t IOMUXOutputSelMap_pwm_3a[3]                             = {        0x5555,   0xAAA9,          0xA,};
const uint16_t IOMUXOutputSelMap_pwm_3b[3]                             = {        0xAAAA,   0x5556,          0x5,};
const uint16_t IOMUXOutputSelMap_pwm_4a[3]                             = {        0x5555,   0xAAA9,          0xA,};
const uint16_t IOMUXOutputSelMap_pwm_4b[3]                             = {        0xAAAA,   0x5556,          0x5,};
const uint16_t IOMUXOutputSelMap_pwm_5a[3]                             = {        0x5555,   0xAAA1,          0xA,};
const uint16_t IOMUXOutputSelMap_pwm_5b[3]                             = {        0xAAAA,   0x5542,          0x5,};
const uint16_t IOMUXOutputSelMap_pwm_6a[3]                             = {        0x5555,   0xAAA1,          0xA,};
const uint16_t IOMUXOutputSelMap_pwm_6b[3]                             = {        0xAAAA,   0x5542,          0x5,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw0[3]                        = {        0x9249,   0x924,           0x1,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw1[3]                        = {        0x2492,   0x4249,          0x0,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw2[3]                        = {        0x4924,   0x8492,          0x0,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw3[3]                        = {        0x9249,   0x924,           0x1,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw4[3]                        = {        0x2492,   0x949,           0x1,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw5[3]                        = {        0x4924,   0x4212,          0x0,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw6[3]                        = {        0x9249,   0x84A4,          0x0,};
const uint16_t IOMUXOutputSelMap_lle_ant_sw7[3]                        = {        0x2492,   0x949,           0x1,};
const uint16_t IOMUXOutputSelMap_lle_pa_txen[3]                        = {        0x7B0,    0x40E0,          0x0,};
const uint16_t IOMUXOutputSelMap_lle_pa_rxen[3]                        = {        0xF020,   0xF1,            0x0,};
const uint16_t IOMUXOutputSelMap_key_out_row_0[3]                      = {        0x101,    0x101,           0x1,};
const uint16_t IOMUXOutputSelMap_key_out_row_1[3]                      = {        0x202,    0x202,           0x2,};
const uint16_t IOMUXOutputSelMap_key_out_row_2[3]                      = {        0x404,    0x404,           0x4,};
const uint16_t IOMUXOutputSelMap_key_out_row_3[3]                      = {        0x808,    0x808,           0x8,};
const uint16_t IOMUXOutputSelMap_key_out_row_4[3]                      = {        0x1010,   0x1010,          0x0,};
const uint16_t IOMUXOutputSelMap_key_out_row_5[3]                      = {        0x2020,   0x2020,          0x0,};
const uint16_t IOMUXOutputSelMap_key_out_row_6[3]                      = {        0x4040,   0x4040,          0x0,};
const uint16_t IOMUXOutputSelMap_key_out_row_7[3]                      = {        0x8080,   0x8080,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_0[3]                   = {        0x1001,   0x100,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_1[3]                   = {        0x2002,   0x200,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_2[3]                   = {        0x4004,   0x400,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_3[3]                   = {        0x8008,   0x800,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_4[3]                   = {        0x10,     0x1001,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_5[3]                   = {        0x20,     0x2002,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_6[3]                   = {        0x40,     0x4004,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_7[3]                   = {        0x80,     0x8008,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_8[3]                   = {        0x100,    0x10,            0x1,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_9[3]                   = {        0x200,    0x20,            0x2,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_10[3]                  = {        0x400,    0x40,            0x4,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_11[3]                  = {        0x800,    0x80,            0x8,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_12[3]                  = {        0x1001,   0x100,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_13[3]                  = {        0x2002,   0x200,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_14[3]                  = {        0x4004,   0x400,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_15[3]                  = {        0x8008,   0x800,           0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_16[3]                  = {        0x10,     0x1001,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_17[3]                  = {        0x20,     0x2002,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_18[3]                  = {        0x40,     0x4004,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_19[3]                  = {        0x80,     0x8008,          0x0,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_20[3]                  = {        0x100,    0x10,            0x1,};
const uint16_t IOMUXOutputSelMap_key_in_col_out_21[3]                  = {        0x200,    0x20,            0x2,};
const uint16_t IOMUXOutputSelMap_qdec_timer_ext_out_a0[3]              = {        0x1041,   0x4,             0x0,};
const uint16_t IOMUXOutputSelMap_qdec_timer_ext_out_a1[3]              = {        0x2082,   0x8,             0x0,};
const uint16_t IOMUXOutputSelMap_qdec_timer_ext_out_a2[3]              = {        0x4104,   0x10,            0x0,};
const uint16_t IOMUXOutputSelMap_qdec_timer_ext_out_b0[3]              = {        0x8208,   0x20,            0x0,};
const uint16_t IOMUXOutputSelMap_qdec_timer_ext_out_b1[3]              = {        0x410,    0x41,            0x0,};
const uint16_t IOMUXOutputSelMap_qdec_timer_ext_out_b2[3]              = {        0x820,    0x82,            0x0,};
const uint16_t IOMUXOutputSelMap_uart0_sirout[3]                       = {        0x1111,   0x4111,          0x0,};
const uint16_t IOMUXOutputSelMap_uart1_sirout[3]                       = {        0x2222,   0x8222,          0x0,};
const uint16_t IOMUXOutputSelMap_dmic_clk[3]                           = {        0xFFFF,   0x27F,           0x1,};

// IO InputSel Map
const uint16_t IOMUXInputSelMap_sw_tms[3]                              = {        0x10,     0x0,             0x0,};
const uint16_t IOMUXInputSelMap_sw_tck[3]                              = {        0x8,      0x0,             0x0,};
const uint16_t IOMUXInputSelMap_spi0_clk_in[3]                         = {        0xFFFF,   0xFF,            0x20,};
const uint16_t IOMUXInputSelMap_spi0_csn_in[3]                         = {        0xFFFF,   0x17F,           0x10,};
const uint16_t IOMUXInputSelMap_spi0_hold_in[3]                        = {        0xFFFF,   0x27F,           0x40,};
const uint16_t IOMUXInputSelMap_spi0_wp_in[3]                          = {        0xFFFF,   0x47F,           0x80,};
const uint16_t IOMUXInputSelMap_spi0_miso_in[3]                        = {        0xFFFF,   0x87F,           0x100,};
const uint16_t IOMUXInputSelMap_spi0_mosi_in[3]                        = {        0xFFFF,   0x407F,          0x200,};
const uint16_t IOMUXInputSelMap_spi1_clk_in[3]                         = {        0xFFFF,   0x807F,          0x0,};
const uint16_t IOMUXInputSelMap_spi1_csn_in[3]                         = {        0xFFFF,   0x7F,            0x1,};
const uint16_t IOMUXInputSelMap_spi1_miso_in[3]                        = {        0xFFFF,   0xFF,            0x0,};
const uint16_t IOMUXInputSelMap_spi1_mosi_in[3]                        = {        0xFFFF,   0x17F,           0x0,};
const uint16_t IOMUXInputSelMap_spi1_hold_in[3]                        = {        0xFFFF,   0x27F,           0x0,};
const uint16_t IOMUXInputSelMap_spi1_wp_in[3]                          = {        0xFFFF,   0x47F,           0x0,};
const uint16_t IOMUXInputSelMap_uart0_rxd[3]                           = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXInputSelMap_uart0_cts[3]                           = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXInputSelMap_uart1_rxd[3]                           = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXInputSelMap_uart1_cts[3]                           = {        0xFFFF,   0xCFFF,          0x1,};
const uint16_t IOMUXInputSelMap_i2c0_scl_i[3]                          = {        0xFFFF,   0x84FF,          0x0,};
const uint16_t IOMUXInputSelMap_i2c0_sda_i[3]                          = {        0xFFFF,   0x97F,           0x1,};
const uint16_t IOMUXInputSelMap_i2s_bclk_i[3]                          = {        0xFFFF,   0x97F,           0x1,};
const uint16_t IOMUXInputSelMap_i2s_lrclk_i[3]                         = {        0xFFFF,   0x427F,          0x0,};
const uint16_t IOMUXInputSelMap_i2s_din[3]                             = {        0xFFFF,   0x84FF,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_0[3]                        = {        0x1001,   0x100,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_1[3]                        = {        0x2002,   0x200,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_2[3]                        = {        0x4004,   0x400,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_3[3]                        = {        0x8008,   0x800,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_4[3]                        = {        0x10,     0x1001,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_5[3]                        = {        0x20,     0x2002,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_6[3]                        = {        0x40,     0x4004,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_7[3]                        = {        0x80,     0x8008,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_8[3]                        = {        0x100,    0x10,            0x1,};
const uint16_t IOMUXInputSelMap_key_in_col_9[3]                        = {        0x200,    0x20,            0x2,};
const uint16_t IOMUXInputSelMap_key_in_col_10[3]                       = {        0x400,    0x40,            0x4,};
const uint16_t IOMUXInputSelMap_key_in_col_11[3]                       = {        0x800,    0x80,            0x8,};
const uint16_t IOMUXInputSelMap_key_in_col_12[3]                       = {        0x1001,   0x100,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_13[3]                       = {        0x2002,   0x200,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_14[3]                       = {        0x4004,   0x400,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_15[3]                       = {        0x8008,   0x800,           0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_16[3]                       = {        0x10,     0x1001,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_17[3]                       = {        0x20,     0x2002,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_18[3]                       = {        0x40,     0x4004,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_19[3]                       = {        0x80,     0x8008,          0x0,};
const uint16_t IOMUXInputSelMap_key_in_col_20[3]                       = {        0x100,    0x10,            0x1,};
const uint16_t IOMUXInputSelMap_key_in_col_21[3]                       = {        0x200,    0x20,            0x2,};
const uint16_t IOMUXInputSelMap_key_out_row_in_0[3]                    = {        0x101,    0x101,           0x1,};
const uint16_t IOMUXInputSelMap_key_out_row_in_1[3]                    = {        0x202,    0x202,           0x2,};
const uint16_t IOMUXInputSelMap_key_out_row_in_2[3]                    = {        0x404,    0x404,           0x4,};
const uint16_t IOMUXInputSelMap_key_out_row_in_3[3]                    = {        0x808,    0x808,           0x8,};
const uint16_t IOMUXInputSelMap_key_out_row_in_4[3]                    = {        0x1010,   0x1010,          0x0,};
const uint16_t IOMUXInputSelMap_key_out_row_in_5[3]                    = {        0x2020,   0x2020,          0x0,};
const uint16_t IOMUXInputSelMap_key_out_row_in_6[3]                    = {        0x4040,   0x4040,          0x0,};
const uint16_t IOMUXInputSelMap_key_out_row_in_7[3]                    = {        0x8080,   0x8080,          0x0,};
const uint16_t IOMUXInputSelMap_qdec_phasea[3]                         = {        0xFFFF,   0x7F,            0x0,};
const uint16_t IOMUXInputSelMap_qdec_phaseb[3]                         = {        0xFFFF,   0x7F,            0x0,};
const uint16_t IOMUXInputSelMap_qdec_index[3]                          = {        0xFFFF,   0x7F,            0x0,};
const uint16_t IOMUXInputSelMap_qdec_ext_in_clk[3]                     = {        0x208,    0x0,             0x0,};
const uint16_t IOMUXInputSelMap_qdec_timer_ext_in_a1[3]                = {        0x2082,   0x8,             0x0,};
const uint16_t IOMUXInputSelMap_qdec_timer_ext_in_a2[3]                = {        0x4104,   0x10,            0x0,};
const uint16_t IOMUXInputSelMap_qdec_timer_ext_in_b2[3]                = {        0x820,    0x82,            0x0,};
const uint16_t IOMUXInputSelMap_p_cap_in0[3]                           = {        0xFFFF,   0x457F,          0x1,};
const uint16_t IOMUXInputSelMap_p_cap_in1[3]                           = {        0xFFFF,   0x8AFF,          0x0,};
const uint16_t IOMUXInputSelMap_p_cap_in2[3]                           = {        0xFFFF,   0x457F,          0x1,};
const uint16_t IOMUXInputSelMap_p_cap_in3[3]                           = {        0xFFFF,   0x8AFF,          0x0,};
const uint16_t IOMUXInputSelMap_p_cap_in4[3]                           = {        0xFFFF,   0x457F,          0x1,};
const uint16_t IOMUXInputSelMap_p_cap_in5[3]                           = {        0xFFFF,   0x8AFF,          0x0,};
const uint16_t IOMUXInputSelMap_uart0_sirin[3]                         = {        0x4444,   0x444,           0x1,};
const uint16_t IOMUXInputSelMap_uart1_sirin[3]                         = {        0x8888,   0x888,           0x0,};
const uint16_t IOMUXInputSelMap_dimc_dat[3]                            = {        0xFFFF,   0x417F,          0x0,};

void ClearIOMUXFuncSel(void)
{
    io_mux_ctrl_reg->io_mux_out_ctrl0.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl1.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl2.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl3.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl4.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl5.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl6.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl7.r = 0x0;
    io_mux_ctrl_reg->io_mux_out_ctrl8.r = 0x0;
}

void ClearIOMUXInputSel(void)
{
    io_mux_ctrl_reg->io_mux_in_ctrl0.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl1.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl2.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl3.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl4.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl5.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl6.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl9.r = 0xffffffff;
    io_mux_ctrl_reg->io_mux_in_ctrl10.r = 0xffffffff;
}
*/

#ifdef LE_DEBUG_IO
void SetGPIOFuncSel(uint8_t GPIOIdx, E_IOMUXFuncSel FuncSel)
{
    uint8_t i,j;
    uint8_t Flag;
    uint16_t Sel;

    Sel = 0;
    Flag = 0;

    if(FuncSel == IOMUXFuncSel_gpio){
        Sel = 0;
    }
    else if(FuncSel == IOMUXFuncSel_dbg){
        Sel = 1;
    }
    else{
        Sel = 2;
        for(i=0; i<10; i++){
            for(j=0; j<16; j++){
                if(((IOMUXFuncSelMap[GPIOIdx][i]>>j) & 0x1)==0x1) {
                    if(FuncSel == (i*16+j+2)) {
                        Flag = 1;
                        break;
                    }
                    Sel++;
                }
            }
            if(Flag==1){
                break;
            }
        }
    }

    switch (GPIOIdx) {
        case 0  : io_mux_ctrl_reg->io_mux_out_ctrl0.f.io0_func_sel  = Sel; break;
        case 1  : io_mux_ctrl_reg->io_mux_out_ctrl0.f.io1_func_sel  = Sel; break;
        case 2  : io_mux_ctrl_reg->io_mux_out_ctrl0.f.io2_func_sel  = Sel; break;
        case 3  : io_mux_ctrl_reg->io_mux_out_ctrl0.f.io3_func_sel  = Sel; break;
        case 4  : io_mux_ctrl_reg->io_mux_out_ctrl1.f.io4_func_sel  = Sel; break;
        case 5  : io_mux_ctrl_reg->io_mux_out_ctrl1.f.io5_func_sel  = Sel; break;
        case 6  : io_mux_ctrl_reg->io_mux_out_ctrl1.f.io6_func_sel  = Sel; break;
        case 7  : io_mux_ctrl_reg->io_mux_out_ctrl1.f.io7_func_sel  = Sel; break;
        case 8  : io_mux_ctrl_reg->io_mux_out_ctrl2.f.io8_func_sel  = Sel; break;
        case 9  : io_mux_ctrl_reg->io_mux_out_ctrl2.f.io9_func_sel  = Sel; break;
        case 10 : io_mux_ctrl_reg->io_mux_out_ctrl2.f.io10_func_sel = Sel; break;
        case 11 : io_mux_ctrl_reg->io_mux_out_ctrl2.f.io11_func_sel = Sel; break;
        case 12 : io_mux_ctrl_reg->io_mux_out_ctrl3.f.io12_func_sel = Sel; break;
        case 13 : io_mux_ctrl_reg->io_mux_out_ctrl3.f.io13_func_sel = Sel; break;
        case 14 : io_mux_ctrl_reg->io_mux_out_ctrl3.f.io14_func_sel = Sel; break;
        case 15 : io_mux_ctrl_reg->io_mux_out_ctrl3.f.io15_func_sel = Sel; break;
        case 16 : io_mux_ctrl_reg->io_mux_out_ctrl4.f.io16_func_sel = Sel; break;
        case 17 : io_mux_ctrl_reg->io_mux_out_ctrl4.f.io17_func_sel = Sel; break;
        case 18 : io_mux_ctrl_reg->io_mux_out_ctrl4.f.io18_func_sel = Sel; break;
        case 19 : io_mux_ctrl_reg->io_mux_out_ctrl4.f.io19_func_sel = Sel; break;
        case 20 : io_mux_ctrl_reg->io_mux_out_ctrl5.f.io20_func_sel = Sel; break;
        case 21 : io_mux_ctrl_reg->io_mux_out_ctrl5.f.io21_func_sel = Sel; break;
        case 22 : io_mux_ctrl_reg->io_mux_out_ctrl5.f.io22_func_sel = Sel; break;
        case 23 : io_mux_ctrl_reg->io_mux_out_ctrl5.f.io23_func_sel = Sel; break;
        case 24 : io_mux_ctrl_reg->io_mux_out_ctrl6.f.io24_func_sel = Sel; break;
        case 25 : io_mux_ctrl_reg->io_mux_out_ctrl6.f.io25_func_sel = Sel; break;
        case 26 : io_mux_ctrl_reg->io_mux_out_ctrl6.f.io26_func_sel = Sel; break;
        case 27 : io_mux_ctrl_reg->io_mux_out_ctrl6.f.io27_func_sel = Sel; break;
        case 28 : io_mux_ctrl_reg->io_mux_out_ctrl6.f.io28_func_sel = Sel; break;
        case 29 : io_mux_ctrl_reg->io_mux_out_ctrl6.f.io29_func_sel = Sel; break;
        case 30 : io_mux_ctrl_reg->io_mux_out_ctrl7.f.io30_func_sel = Sel; break;
        case 31 : io_mux_ctrl_reg->io_mux_out_ctrl7.f.io31_func_sel = Sel; break;
        case 32 : io_mux_ctrl_reg->io_mux_out_ctrl7.f.io32_func_sel = Sel; break;
        case 33 : io_mux_ctrl_reg->io_mux_out_ctrl7.f.io33_func_sel = Sel; break;
        case 34 : io_mux_ctrl_reg->io_mux_out_ctrl7.f.io34_func_sel = Sel; break;
        case 35 : io_mux_ctrl_reg->io_mux_out_ctrl7.f.io35_func_sel = Sel; break;
        case 36 : io_mux_ctrl_reg->io_mux_out_ctrl8.f.io36_func_sel = Sel; break;
        case 37 : io_mux_ctrl_reg->io_mux_out_ctrl8.f.io37_func_sel = Sel; break;
        case 38 : io_mux_ctrl_reg->io_mux_out_ctrl8.f.io38_func_sel = Sel; break;
        case 39 : io_mux_ctrl_reg->io_mux_out_ctrl8.f.io39_func_sel = Sel; break;
        case 40 : io_mux_ctrl_reg->io_mux_out_ctrl8.f.io40_func_sel = Sel; break;
        case 41 : io_mux_ctrl_reg->io_mux_out_ctrl8.f.io41_func_sel = Sel; break;
        default: break;
    }
}
#endif

/*
uint8_t GetIOMUXInputSel(const uint16_t Map[3], uint8_t PINIdx)
{
    uint8_t i,j;
    uint8_t Sel;
    Sel = 0;
    for(i=0; i<3; i++) {
        for(j=0; j<16; j++) {
            if(((Map[i]>>j)&0x1)==0x1){
                if((i*16+j)==PINIdx){
                    return Sel;
                }
                Sel++;
            }
        }
    }
    return 0x1f;
}

void IOMUXPullUp(uint8_t PINIdx)
{
    if(PINIdx<32){
        io_mux_ctrl_reg->io_ps_ctrl0.r = io_mux_ctrl_reg->io_ps_ctrl0.r | (0x1<<PINIdx);
        io_mux_ctrl_reg->io_pe_ctrl0.r = io_mux_ctrl_reg->io_pe_ctrl0.r | (0x1<<PINIdx);
    }
    else{
        io_mux_ctrl_reg->io_ps_ctrl1.r = io_mux_ctrl_reg->io_ps_ctrl1.r | (0x1<<(PINIdx-32));
        io_mux_ctrl_reg->io_pe_ctrl1.r = io_mux_ctrl_reg->io_pe_ctrl1.r | (0x1<<(PINIdx-32));
    }
}

void IOMUXPullDown(uint8_t PINIdx)
{
    if(PINIdx<32){
        io_mux_ctrl_reg->io_ps_ctrl0.r = io_mux_ctrl_reg->io_ps_ctrl0.r & (~(0x1<<PINIdx));
        io_mux_ctrl_reg->io_pe_ctrl0.r = io_mux_ctrl_reg->io_pe_ctrl0.r | (0x1<<PINIdx);
    }
    else{
        io_mux_ctrl_reg->io_ps_ctrl1.r = io_mux_ctrl_reg->io_ps_ctrl1.r & (~(0x1<<(PINIdx-32)));
        io_mux_ctrl_reg->io_pe_ctrl1.r = io_mux_ctrl_reg->io_pe_ctrl1.r | (0x1<<(PINIdx-32));
    }
}
*/
/*
void SetAnaPIN(uint8_t PINIdx)
{
  //set OE/IE = 0
  if(PINIdx<21){
    gpio0_reg->ChannelDir.r = gpio0_reg->ChannelDir.r & (~(0x1<<PINIdx));
    gpio0_reg->IOIE.r = gpio0_reg->IOIE.r & (~(0x1<<PINIdx));
  }
  else{
    gpio1_reg->ChannelDir.r = gpio1_reg->ChannelDir.r & (~(0x1<<(PINIdx-21)));
  }

  //set PE/AON_IE/AON_PE = 0
  if(PINIdx<32){
    io_mux_ctrl_reg->io_pe_ctrl0.r = io_mux_ctrl_reg->io_pe_ctrl0.r & (~(0x1<<PINIdx));
    aon2_ctrl_reg->aon1_reg4.r = aon2_ctrl_reg->aon1_reg4.r & (~(0x1<<PINIdx));//AON_IE
    aon2_ctrl_reg->aon1_reg7.r = aon2_ctrl_reg->aon1_reg7.r & (~(0x1<<PINIdx));//AON_PE
  }
  else{
    io_mux_ctrl_reg->io_pe_ctrl1.r = io_mux_ctrl_reg->io_pe_ctrl1.r & (~(0x1<<(PINIdx-32)));
    aon2_ctrl_reg->aon1_reg6.r = aon2_ctrl_reg->aon1_reg6.r & (~(0x1<<(PINIdx-32)));//AON_IE
    aon2_ctrl_reg->aon1_reg8.r = aon2_ctrl_reg->aon1_reg8.r & (~(0x1<<(PINIdx-32)));//AON_PE
  }
  SetGPIOFuncSel(PINIdx, IOMUXFuncSel_gpio);
}

void SetUart0PIN(uint8_t TxPIN, uint8_t RxPIN)
{
    SetGPIOFuncSel(TxPIN,  IOMUXFuncSel_uart0_txd);
    SetGPIOFuncSel(RxPIN,  IOMUXFuncSel_uart0_rxd);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.uart0_rxd_sel = GetIOMUXInputSel(IOMUXInputSelMap_uart0_rxd, RxPIN);
}

void SetUart1PIN(uint8_t TxPIN, uint8_t RxPIN)
{
    SetGPIOFuncSel(TxPIN,  IOMUXFuncSel_uart1_txd);
    SetGPIOFuncSel(RxPIN,  IOMUXFuncSel_uart1_rxd);
    io_mux_ctrl_reg->io_mux_in_ctrl4.f.uart1_rxd_sel = GetIOMUXInputSel(IOMUXInputSelMap_uart1_rxd, RxPIN);
}

void SetUart0PINFlowCtrl(uint8_t TxPIN, uint8_t RxPIN, uint8_t RTSPIN, uint8_t CTSPIN)
{
    SetGPIOFuncSel(TxPIN,  IOMUXFuncSel_uart0_txd);
    SetGPIOFuncSel(RxPIN,  IOMUXFuncSel_uart0_rxd);
    SetGPIOFuncSel(RTSPIN, IOMUXFuncSel_uart0_rts);
    SetGPIOFuncSel(CTSPIN, IOMUXFuncSel_uart0_cts);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.uart0_rxd_sel = GetIOMUXInputSel(IOMUXInputSelMap_uart0_rxd, RxPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.uart0_cts_sel = GetIOMUXInputSel(IOMUXInputSelMap_uart0_cts, CTSPIN);
}

void SetUart1PINFlowCtrl(uint8_t TxPIN, uint8_t RxPIN, uint8_t RTSPIN, uint8_t CTSPIN)
{
    SetGPIOFuncSel(TxPIN,  IOMUXFuncSel_uart1_txd);
    SetGPIOFuncSel(RxPIN,  IOMUXFuncSel_uart1_rxd);
    SetGPIOFuncSel(RTSPIN, IOMUXFuncSel_uart1_rts);
    SetGPIOFuncSel(CTSPIN, IOMUXFuncSel_uart1_cts);
    io_mux_ctrl_reg->io_mux_in_ctrl4.f.uart1_rxd_sel = GetIOMUXInputSel(IOMUXInputSelMap_uart1_rxd, RxPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl4.f.uart1_cts_sel = GetIOMUXInputSel(IOMUXInputSelMap_uart1_cts, CTSPIN);
}

void SetI2C0PIN(uint8_t SclPIN, uint8_t SdaPIN)
{
    IOMUXPullUp(SclPIN);
    IOMUXPullUp(SdaPIN);
    SetGPIOFuncSel(SclPIN,  IOMUXFuncSel_i2c0_scl_o);
    SetGPIOFuncSel(SdaPIN,  IOMUXFuncSel_i2c0_sda_o);
    io_mux_ctrl_reg->io_mux_in_ctrl4.f.i2c0_scl_i_sel = GetIOMUXInputSel(IOMUXInputSelMap_i2c0_scl_i, SclPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl4.f.i2c0_sda_i_sel = GetIOMUXInputSel(IOMUXInputSelMap_i2c0_sda_i, SdaPIN);
}

void SetKeyScannerPINRow(uint32_t RowIdx, uint32_t PINIdx)
{
    if(PINIdx<32) {
        io_mux_ctrl_reg->io_pu_sel_ctrl0.r |= 0x1<<PINIdx;
    }
    else {
        io_mux_ctrl_reg->io_pu_sel_ctrl1.r |= 0x1<<(PINIdx-32);
    }
    SetGPIOFuncSel(PINIdx, (E_IOMUXFuncSel)(IOMUXFuncSel_key_out_row_0+RowIdx));
    switch (RowIdx)
    {
    case 0 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_out_row_in_0_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_0, PINIdx); break;
    case 1 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_out_row_in_1_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_1, PINIdx); break;
    case 2 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_out_row_in_2_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_2, PINIdx); break;
    case 3 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_out_row_in_3_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_3, PINIdx); break;
    case 4 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_out_row_in_4_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_4, PINIdx); break;
    case 5 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_out_row_in_5_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_5, PINIdx); break;
    case 6 : io_mux_ctrl_reg->io_mux_in_ctrl7.f.key_out_row_in_6_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_6, PINIdx); break;
    case 7 : io_mux_ctrl_reg->io_mux_in_ctrl7.f.key_out_row_in_7_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_out_row_in_7, PINIdx); break;
    default: break;
    }
}

void SetKeyScannerPINCol(uint32_t ColIdx, uint32_t PINIdx)
{
    if(PINIdx<32) {
        io_mux_ctrl_reg->io_pu_sel_ctrl0.r |= 0x1<<PINIdx;
    }
    else {
        io_mux_ctrl_reg->io_pu_sel_ctrl1.r |= 0x1<<(PINIdx-32);
    }
    SetGPIOFuncSel(PINIdx, (E_IOMUXFuncSel)(IOMUXFuncSel_key_in_col_out_0+ColIdx));
    switch (ColIdx)
    {
    case 0  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_0_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_0 , PINIdx); break;
    case 1  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_1_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_1 , PINIdx); break;
    case 2  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_2_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_2 , PINIdx); break;
    case 3  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_3_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_3 , PINIdx); break;
    case 4  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_4_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_4 , PINIdx); break;
    case 5  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_5_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_5 , PINIdx); break;
    case 6  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_6_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_6 , PINIdx); break;
    case 7  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_7_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_7 , PINIdx); break;
    case 8  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_8_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_8 , PINIdx); break;
    case 9  : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_9_sel  = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_9 , PINIdx); break;
    case 10 : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_10_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_10, PINIdx); break;
    case 11 : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_11_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_11, PINIdx); break;
    case 12 : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_12_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_12, PINIdx); break;
    case 13 : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_13_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_13, PINIdx); break;
    case 14 : io_mux_ctrl_reg->io_mux_in_ctrl5.f.key_in_col_14_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_14, PINIdx); break;
    case 15 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_in_col_15_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_15, PINIdx); break;
    case 16 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_in_col_16_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_16, PINIdx); break;
    case 17 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_in_col_17_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_17, PINIdx); break;
    case 18 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_in_col_18_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_18, PINIdx); break;
    case 19 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_in_col_19_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_19, PINIdx); break;
    case 20 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_in_col_20_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_20, PINIdx); break;
    case 21 : io_mux_ctrl_reg->io_mux_in_ctrl6.f.key_in_col_21_sel = GetIOMUXInputSel(IOMUXInputSelMap_key_in_col_21, PINIdx); break;
    default: break;
    }
}

void SetQSPIPIN(uint8_t CSPIN, uint8_t CLKPIN, uint8_t MOSIPIN, uint8_t MISOPIN, uint8_t WPPIN, uint8_t HOLDPIN)
{
    SetGPIOFuncSel(CSPIN  , IOMUXFuncSel_spi0_csn_out);
    SetGPIOFuncSel(CLKPIN , IOMUXFuncSel_spi0_clk_out);
    SetGPIOFuncSel(MOSIPIN, IOMUXFuncSel_spi0_mosi_out);
    SetGPIOFuncSel(MISOPIN, IOMUXFuncSel_spi0_miso_out);
    SetGPIOFuncSel(WPPIN  , IOMUXFuncSel_spi0_wp_out);
    SetGPIOFuncSel(HOLDPIN, IOMUXFuncSel_spi0_hold_out);
    io_mux_ctrl_reg->io_mux_in_ctrl0.f.spi0_csn_in_sel  = GetIOMUXInputSel(IOMUXInputSelMap_spi0_csn_in , CSPIN  );
    io_mux_ctrl_reg->io_mux_in_ctrl0.f.spi0_clk_in_sel  = GetIOMUXInputSel(IOMUXInputSelMap_spi0_clk_in , CLKPIN );
    io_mux_ctrl_reg->io_mux_in_ctrl1.f.spi0_mosi_in_sel = GetIOMUXInputSel(IOMUXInputSelMap_spi0_mosi_in, MOSIPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl1.f.spi0_miso_in_sel = GetIOMUXInputSel(IOMUXInputSelMap_spi0_miso_in, MISOPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl1.f.spi0_wp_in_sel   = GetIOMUXInputSel(IOMUXInputSelMap_spi0_wp_in  , WPPIN  );
    io_mux_ctrl_reg->io_mux_in_ctrl0.f.spi0_hold_in_sel = GetIOMUXInputSel(IOMUXInputSelMap_spi0_hold_in, HOLDPIN);
}

void SetAPBSPIPIN(uint8_t CSPIN, uint8_t CLKPIN, uint8_t MOSIPIN, uint8_t MISOPIN, uint8_t WPPIN, uint8_t HOLDPIN)
{
    SetGPIOFuncSel(CSPIN  , IOMUXFuncSel_spi1_csn_out);
    SetGPIOFuncSel(CLKPIN , IOMUXFuncSel_spi1_clk_out);
    SetGPIOFuncSel(MOSIPIN, IOMUXFuncSel_spi1_mosi_out);
    SetGPIOFuncSel(MISOPIN, IOMUXFuncSel_spi1_miso_out);
    SetGPIOFuncSel(WPPIN  , IOMUXFuncSel_spi1_wp_out);
    SetGPIOFuncSel(HOLDPIN, IOMUXFuncSel_spi1_hold_out);
    io_mux_ctrl_reg->io_mux_in_ctrl1.f.spi1_csn_in_sel  = GetIOMUXInputSel(IOMUXInputSelMap_spi1_csn_in , CSPIN  );
    io_mux_ctrl_reg->io_mux_in_ctrl1.f.spi1_clk_in_sel  = GetIOMUXInputSel(IOMUXInputSelMap_spi1_clk_in , CLKPIN );
    io_mux_ctrl_reg->io_mux_in_ctrl2.f.spi1_mosi_in_sel = GetIOMUXInputSel(IOMUXInputSelMap_spi1_mosi_in, MOSIPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl2.f.spi1_miso_in_sel = GetIOMUXInputSel(IOMUXInputSelMap_spi1_miso_in, MISOPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl2.f.spi1_wp_in_sel   = GetIOMUXInputSel(IOMUXInputSelMap_spi1_wp_in  , WPPIN  );
    io_mux_ctrl_reg->io_mux_in_ctrl2.f.spi1_hold_in_sel = GetIOMUXInputSel(IOMUXInputSelMap_spi1_hold_in, HOLDPIN);
}

void SetI2SPINMaster(uint8_t BClkPIN, uint8_t LrClkPIN, uint8_t DinPIN, uint8_t DoutPIN)
{
    SetGPIOFuncSel(BClkPIN,  IOMUXFuncSel_i2s_bclk_o);
    SetGPIOFuncSel(LrClkPIN, IOMUXFuncSel_i2s_lrclk_o);
    SetGPIOFuncSel(DinPIN,   IOMUXFuncSel_i2s_din);
    SetGPIOFuncSel(DoutPIN,  IOMUXFuncSel_i2s_dout);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.i2s_bclk_i_sel  = GetIOMUXInputSel(IOMUXInputSelMap_i2s_bclk_i , BClkPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.i2s_lrclk_i_sel = GetIOMUXInputSel(IOMUXInputSelMap_i2s_lrclk_i, LrClkPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.i2s_din_sel     = GetIOMUXInputSel(IOMUXInputSelMap_i2s_din    , DinPIN);
}

void SetI2SPINSlave(uint8_t BClkPIN, uint8_t LrClkPIN, uint8_t DinPIN, uint8_t DoutPIN)
{
    SetGPIOFuncSel(BClkPIN,  IOMUXFuncSel_i2s_bclk_i);
    SetGPIOFuncSel(LrClkPIN, IOMUXFuncSel_i2s_lrclk_i);
    SetGPIOFuncSel(DinPIN,   IOMUXFuncSel_i2s_din);
    SetGPIOFuncSel(DoutPIN,  IOMUXFuncSel_i2s_dout);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.i2s_bclk_i_sel  = GetIOMUXInputSel(IOMUXInputSelMap_i2s_bclk_i , BClkPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.i2s_lrclk_i_sel = GetIOMUXInputSel(IOMUXInputSelMap_i2s_lrclk_i, LrClkPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl3.f.i2s_din_sel     = GetIOMUXInputSel(IOMUXInputSelMap_i2s_din    , DinPIN);
}

void SetSWPIN(uint8_t SWCLKPIN, uint8_t SWDIOPIN)
{
    IOMUXPullUp(SWCLKPIN);
    IOMUXPullUp(SWDIOPIN);
    SetGPIOFuncSel(SWCLKPIN,  IOMUXFuncSel_sw_tck);
    SetGPIOFuncSel(SWDIOPIN,  IOMUXFuncSel_swdo);
    io_mux_ctrl_reg->io_mux_in_ctrl0.f.sw_tck_sel = GetIOMUXInputSel(IOMUXInputSelMap_sw_tck, SWCLKPIN);
    io_mux_ctrl_reg->io_mux_in_ctrl0.f.sw_tms_sel = GetIOMUXInputSel(IOMUXInputSelMap_sw_tms, SWDIOPIN);
}

void SetLLEAntPIN(uint8_t PINNum, uint32_t AntPIN[8])
{
    uint8_t i;
    for(i=0; i<PINNum; i++){
        SetGPIOFuncSel(AntPIN[i], (E_IOMUXFuncSel)(IOMUXFuncSel_lle_ant_sw0+i));
    }
}

void SetSlpWkupSource(uint8_t Idx, uint8_t Pol, uint8_t Mode)
{
  //set pull
  if(Pol==0x0){
    IOMUXPullDown(Idx);
  }
  else{
    IOMUXPullUp(Idx);
  }
  
  //set gpio input
  if(Idx<21){
    gpio0_reg->ChannelDir.r = gpio0_reg->ChannelDir.r & (~(0x1<<Idx));
    gpio0_reg->IOIE.r = gpio0_reg->IOIE.r | (0x1<<Idx);
  }
  else{
    gpio1_reg->ChannelDir.r = gpio1_reg->ChannelDir.r & (~(0x1<<(Idx-21)));
    gpio1_reg->IOIE.r = gpio1_reg->IOIE.r | (0x1<<(Idx-21));
  }
  SetGPIOFuncSel(Idx, IOMUXFuncSel_gpio);
  
  //set PAD AON
  if(Idx<32){
    aon2_ctrl_reg->sys_wakeup_pol0.r = aon2_ctrl_reg->sys_wakeup_pol0.r & (~(0x1<<Idx)) | (Pol<<Idx);
    if((Mode==0x0) || (Mode==0x1) || (Mode==0x3)){
      if(Pol==0x0){
        aon2_ctrl_reg->aon1_reg9.r = aon2_ctrl_reg->aon1_reg9.r & (~(0x1<<Idx));
      }
      else if(Pol==0x1){
        aon2_ctrl_reg->aon1_reg9.r = aon2_ctrl_reg->aon1_reg9.r | (0x1<<Idx);
      }
    }
    else{
      if(Pol==0x0){
        aon2_ctrl_reg->aon1_reg9.r = aon2_ctrl_reg->aon1_reg9.r | (0x1<<Idx);
      }
      else if(Pol==0x1){
        aon2_ctrl_reg->aon1_reg9.r = aon2_ctrl_reg->aon1_reg9.r & (~(0x1<<Idx));
      }
    }
    aon2_ctrl_reg->aon1_reg7.r = aon2_ctrl_reg->aon1_reg7.r | (0x1<<Idx);
    aon2_ctrl_reg->aon1_reg4.r = aon2_ctrl_reg->aon1_reg4.r | (0x1<<Idx);
    aon2_ctrl_reg->sys_wakeup_en0.r = aon2_ctrl_reg->sys_wakeup_en0.r | (0x1<<Idx);
  }
  else{
    aon2_ctrl_reg->sys_wakeup_pol1.r = aon2_ctrl_reg->sys_wakeup_pol1.r & (~(0x1<<(Idx-32))) | (Pol<<(Idx-32));
    if((Mode==0x0) || (Mode==0x1) || (Mode==0x3)){
      if(Pol==0x0){
        aon2_ctrl_reg->aon1_reg10.r = aon2_ctrl_reg->aon1_reg10.r & (~(0x1<<(Idx-32)));
      }
      else if(Pol==0x1){
        aon2_ctrl_reg->aon1_reg10.r = aon2_ctrl_reg->aon1_reg10.r | (0x1<<(Idx-32));
      }
    }
    else{
      if(Pol==0x0){
        aon2_ctrl_reg->aon1_reg10.r = aon2_ctrl_reg->aon1_reg10.r | (0x1<<(Idx-32));
      }
      else if(Pol==0x1){
        aon2_ctrl_reg->aon1_reg10.r = aon2_ctrl_reg->aon1_reg10.r & (~(0x1<<(Idx-32)));
      }
    }
    aon2_ctrl_reg->aon1_reg8.r = aon2_ctrl_reg->aon1_reg8.r | (0x1<<(Idx-32));
    aon2_ctrl_reg->aon1_reg6.r = aon2_ctrl_reg->aon1_reg6.r | (0x1<<(Idx-32));
    aon2_ctrl_reg->sys_wakeup_en1.r = aon2_ctrl_reg->sys_wakeup_en1.r | (0x1<<(Idx-32));
  }
}

void SetDpslpWkupSource(uint8_t Idx, uint8_t Pol)
{
  //set pull
  if(Pol==0x0){
    IOMUXPullDown(Idx);
  }
  else{
    IOMUXPullUp(Idx);
  }

  //set gpio input
  if(Idx<21) {
    gpio0_reg->ChannelDir.r = gpio0_reg->ChannelDir.r & (~(0x1<<Idx));
    gpio0_reg->IOIE.r = gpio0_reg->IOIE.r | (0x1<<Idx);
  }
  else{
    gpio1_reg->ChannelDir.r = gpio1_reg->ChannelDir.r & (~(0x1<<(Idx-21)));
    gpio1_reg->IOIE.r = gpio1_reg->IOIE.r | (0x1<<(Idx-21));
  }
  SetGPIOFuncSel(Idx, IOMUXFuncSel_gpio);

  aon1_ctrl_reg->aon1_reg4.f.int_reg_ext_int_pol = Pol;
  aon1_ctrl_reg->aon1_reg4.f.int_reg_ext_int_en = 0x1;
}

void SetGpioInput(uint8_t GPIOIdx)
{
  if(GPIOIdx<21){
    gpio0_reg->ChannelDir.r = gpio0_reg->ChannelDir.r&(~(0x1<<GPIOIdx));
    gpio0_reg->IOIE.r = gpio0_reg->IOIE.r | (0x1<<GPIOIdx);
  }
  else{
    gpio1_reg->ChannelDir.r = gpio1_reg->ChannelDir.r&(~(0x1<<(GPIOIdx-21)));
    gpio1_reg->IOIE.r = gpio1_reg->IOIE.r | (0x1<<(GPIOIdx-21));
  }
}

void SetGpioOutput(uint8_t GPIOIdx)
{
  if(GPIOIdx<21){
    gpio0_reg->ChannelDir.r = gpio0_reg->ChannelDir.r | (0x1<<GPIOIdx);
    gpio0_reg->IOIE.r = gpio0_reg->IOIE.r & (~(0x1<<GPIOIdx));
  }
  else{
    gpio1_reg->ChannelDir.r = gpio1_reg->ChannelDir.r | (0x1<<(GPIOIdx-21));
    gpio1_reg->IOIE.r = gpio1_reg->IOIE.r & (~(0x1<<(GPIOIdx-21)));
  }
}

void SetGpioOutputValue(uint8_t GPIOIdx, uint8_t Value)
{
  if(Value==0x1){
    if(GPIOIdx<21){
      gpio0_reg->DoutSet.r = 0x1<<GPIOIdx;
    }
    else{
      gpio1_reg->DoutSet.r = 0x1<<(GPIOIdx-21);
    }
  }
  else if(Value==0x0){
    if(GPIOIdx<21){
      gpio0_reg->DoutClear.r = 0x1<<GPIOIdx;
    }
    else{
      gpio1_reg->DoutClear.r = 0x1<<(GPIOIdx-21);
    }
  }
}

uint8_t GetGpioInputValue(uint8_t GPIOIdx)
{
  if(GPIOIdx<21){
    return (gpio0_reg->DataIn.r>>GPIOIdx)&0x1;
  }
  else {
    return (gpio1_reg->DataIn.r>>(GPIOIdx-21))&0x1;
  }
}
*/

////////////////////////////////////////
//  Cache
////////////////////////////////////////
/*
void CacheEnable(void)
{
    cache_ctrl_reg->enable.f.blk_cache_en1 = 0x1;
}

void CacheDisable(void)
{
    cache_ctrl_reg->enable.f.blk_cache_en1 = 0x0;
    while(cache_ctrl_reg->cache_sts0.f.cache_st!=0x0);
}

void CacheFlush(void)
{
    cache_ctrl_reg->cmd_cfg2.r = (1UL<<31) | 0x4;
    while(cache_ctrl_reg->cache_sts0.f.cmd_st!=0x0);
}

void CacheIni(void)
{
    CacheFlush();
    CacheEnable();
}
*/
////////////////////////////////////////
//  PAD
////////////////////////////////////////
/*
void Aon1IOLatch(void)
{
    aon1_ctrl_reg->aon1_reg4.f.reg_aon1_io_latch = 0x1;
    while(aon2_ctrl_reg->pwr_ctrl_status0.f.aon1_reg_latch_en == 0x0);
}

void Aon1IORelease(void)
{
    aon1_ctrl_reg->aon1_reg4.f.reg_aon1_io_latch = 0x0;
    while(aon2_ctrl_reg->pwr_ctrl_status0.f.aon1_reg_latch_en == 0x1);
}

void Aon2IORetentionRelease(void)
{
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_ds = 0x0;
    nop(10);
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_latch = 0x0;
    nop(10);
}

void Aon2IORetention(void)
{
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_latch = 0x1;
    nop(10);
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_ds = 0x1;
    nop(10);
}

void Aon2IOHighZRelease(void)
{
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_latch = 0x0;
    nop(10);
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_ds = 0x0;
    nop(10);
}

void Aon2IOHighZ(void)
{
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_ds = 0x1;
    nop(10);
    aon2_ctrl_reg->aon2_sleep_ctrl_1.f.io_latch = 0x1;
    nop(10);
}
*/

////////////////////////////////////////
//  UART
////////////////////////////////////////
/*
void UartInit(volatile UART_REG_H* uart_reg, uint32_t FlowCtrl, uint32_t ClkFreq, uint32_t BaudRate)
{
    uint32_t BaudRateDiv;
    uint32_t BaudIntDiv;
    uint32_t BaudFracDiv;

    BaudRateDiv = (ClkFreq<<3)/BaudRate;
    BaudIntDiv = BaudRateDiv>>7;
    BaudRateDiv -= (BaudIntDiv << 7);
    BaudFracDiv =  (BaudRateDiv + 1) / 2;

    uart_reg->UARTIMSC.f.RXIM = 0x1;
    uart_reg->UARTIMSC.f.TXIM = 0x1;
    uart_reg->UARTIBRD.f.BAUD_DIVINT = BaudIntDiv;
    uart_reg->UARTFBRD.f.BAUD_DIVFRAC = BaudFracDiv;
    uart_reg->UARTLCR_H.f.FEN = 0x1;
    uart_reg->UARTLCR_H.f.WLEN = 0x3;
    uart_reg->UARTIFLS.f.TXIFLSEL = 0x0;
    uart_reg->UARTIFLS.f.RXIFLSEL = 0x1;
    if(FlowCtrl&0x1){
        uart_reg->UARTCR.f.RTSEn = 0x1;
        uart_reg->UARTCR.f.CTSEn = 0x1;
    }
    uart_reg->UARTCR.f.UARTEN = 0x1;
    uart_reg->UARTCR.f.TXE = 0x1;
    uart_reg->UARTCR.f.RXE = 0x1;
}

void UartTx(volatile UART_REG_H* uart_reg, uint8_t ch)
{
  while(uart_reg->UARTFR.f.TXFF == 1);
  uart_reg->UARTDR.f.DATA = ch;
}

uint8_t UartRx(volatile UART_REG_H* uart_reg)
{
  while(uart_reg->UARTFR.f.RXFE == 1);
  return (uint8_t)uart_reg->UARTDR.f.DATA;
}

char UartString[100];
char* UartRxString(volatile UART_REG_H* uart_reg)
{
  uint8_t i;
  i=0;
  while(1){
    UartString[i] = UartRx(uart_reg);
    if(UartString[i] == '\n'){
      break;
    }
    i++;
  }
  return UartString;
}

void WaitKeyboard(void)
{
  printf("\n");
  printf("Press keyboard to Continue");
  printf("\n");
  UartRx(uart0_reg);
}
*/
////////////////////////////////////////
//  TIMER
////////////////////////////////////////
void DelayS(volatile TIMER_REG_H* timer_reg, uint32_t Freq, uint32_t Cnt)
{
  timer_reg->ChEn.r = 0x0;
  timer_reg->Ch0Ctrl.r = (0x1<<3) | 0x1;//ChMode 32-bit timer, ChClk APB clock
  timer_reg->Ch0Reload.r = Cnt * Freq;
  timer_reg->IntEn.r = 0x1;
  timer_reg->ChEn.r = 0x1;
  while(timer_reg->IntSt.r==0x0);
  timer_reg->ChEn.r = 0x0;
  timer_reg->IntSt.r = 0x1;
}

void DelayMS(volatile TIMER_REG_H* timer_reg, uint32_t Freq, uint32_t Cnt)
{
  timer_reg->ChEn.r = 0x0;
  timer_reg->Ch0Ctrl.r = (0x1<<3) | 0x1;//ChMode 32-bit timer, ChClk APB clock
  timer_reg->Ch0Reload.r = Cnt * (Freq/1000);
  timer_reg->IntEn.r = 0x1;
  timer_reg->ChEn.r = 0x1;
  while(timer_reg->IntSt.r==0x0);
  timer_reg->ChEn.r = 0x0;
  timer_reg->IntSt.r = 0x1;
}

void DelayUS(volatile TIMER_REG_H* timer_reg, uint32_t Freq, uint32_t Cnt)
{
  timer_reg->ChEn.r = 0x0;
  timer_reg->Ch0Ctrl.r = (0x1<<3) | 0x1;//ChMode 32-bit timer, ChClk APB clock
  timer_reg->Ch0Reload.r = Cnt * (Freq/1000000);
  timer_reg->IntEn.r = 0x1;
  timer_reg->ChEn.r = 0x1;
  while(timer_reg->IntSt.r==0x0);
  timer_reg->ChEn.r = 0x0;
  timer_reg->IntSt.r = 0x1;
}

////////////////////////////////////////
//  LLE
////////////////////////////////////////
void LLE_RF_INI_COM(uint32_t *mem_ini, uint32_t len)
{
    uint32_t i;

    for(i=0; i<len; i++){
        w32(INGSIMD_A_LLE_MEM0_BASE+4*i, mem_ini[i]);
    }
    lle_reg->LLE_GLB_CTRL.f.ble_ena = 0x1;
    lle_reg->LLE_INT_MASK.f.rf_ini_int_msk = 0x0;
    lle_reg->LLE_RF_CFG0.f.sw_init_rf_start = 0x1;
    while(lle_reg->LLE_ORIGINT_STAT.f.rf_ini_orig_int_stat==0x0);
    lle_reg->LLE_INT_CLR.f.rf_ini_int_clr = 0x1;
}

void CalCarryTime(uint32_t Delay, uint64_t *Base, uint32_t *Sub)
{
    if(Delay<*Sub){
        *Sub = *Sub-Delay;
    }
    else if(Delay>=*Sub){
        *Base = *Base+((Delay-*Sub)/625)+1;
        *Sub = 625-((Delay-*Sub)%625);
    }
}

void LLEStartEvt(uint32_t EcptBaseAddr, uint32_t Delay)
{
    uint64_t Base;
    uint32_t Sub;
    uint32_t *pBase;

    pBase = (uint32_t *)&Base;
    aon2_ctrl_reg->TBCU_CTRL.f.tbcu_cnt_lock = 0x1;
    while(aon2_ctrl_reg->TBCU_CTRL.f.tbcu_cnt_lock == 0x1);
  
    pBase[0] = aon2_ctrl_reg->LLE_TBCU_LOCK_BASETSCNT_LSB.r;
    pBase[1] = aon2_ctrl_reg->LLE_TBCU_LOCK_BASETSCNT_HSB.r;
    Sub = aon2_ctrl_reg->LLE_TBCU_LOCK_SUBTSCNT.r;
    CalCarryTime(Delay, &Base, &Sub);

    lle_reg->LLE_ECPT_LOC_0.f.evt_ecpt_loc_0 = EcptBaseAddr;
    lle_reg->LLE_ECPT_CARRY_TIME_L_0.r = Base&0xffffffff;
    lle_reg->LLE_ECPT_CARRY_TIME_H_0.f.evt_carry_base_time_h_0 = Base>>32;
    w32(EcptBaseAddr+0x24, (625-Sub)<<16);
    lle_reg->LLE_ECPT_START_0.f.evt_start_0 = 0x1;
}

uint32_t LLECalibration(uint8_t CalibMode)
{
  long long Freq;
  
  aon2_ctrl_reg->TBCU_CTRL.f.calib_mode = CalibMode;
  lle_reg->LLE_TBCU_CALIB.f.calib_ena = 0x1;
  while(lle_reg->LLE_TBCU_CALIB.f.calib_stat==0x1);
  nop(1000); //delay at least 2 32K cycle
  Freq = 65536000000/sys_ctrl_reg->lle_tbcu_sleep_inc.r;
  return (uint32_t)Freq;
}

////////////////////////////////////////
//  MISC
////////////////////////////////////////
/*
void BootRegConfig_JumpAddrOffset(uint32_t JumpAddrOffset)
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & (~0x3ffff)) | ((JumpAddrOffset&0x3ffff)>>1);
}

void BootRegConfig_JumpLoc(uint8_t JumpLoc)
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & (~(0x3<<18))) | (JumpLoc&0x3);
}

void BootRegConfig_WDTEn(uint8_t WDTEn)
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & (~(0x1<<22))) | (WDTEn&0x1);
}

void BootRegConfig_SmpDly(uint8_t SmpDly)
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & (~(0x7<<23))) | (SmpDly&0x7);
}

void BootRegConfig_CacheFlushDis(uint8_t CacheFlushDis)
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & (~(0x1<<26))) | (CacheFlushDis&0x1);
}

void BootRegConfig_CacheDis(uint8_t CacheDis)
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & (~(0x1<<27))) | (CacheDis&0x1);
}

void BootRegConfig_FlashMode(uint8_t FlashMode)
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & (~(0x7<<28))) | (FlashMode&0x7);
}

void BootRegConfig(uint32_t JumpAddrOffset ,
                   uint8_t  JumpLoc        ,
                   uint8_t  WDTEn          ,
                   uint8_t  SmpDly         ,
                   uint8_t  CacheFlushDis  ,
                   uint8_t  CacheDis       ,
                   uint8_t  FlashMode      
                  )
{
  aon1_ctrl_reg->aon1_boot.r = (aon1_ctrl_reg->aon1_boot.r & 0x800000000) | //lock
                               ((JumpAddrOffset>>1)&0x3ffff) |
                               ((JumpLoc       & 0x3) << 18) |
                               ((WDTEn         & 0x1) << 22) |
                               ((SmpDly        & 0x7) << 23) |
                               ((CacheFlushDis & 0x1) << 26) |
                               ((CacheDis      & 0x1) << 27) |
                               ((FlashMode     & 0x7) << 28);
}
*/

void nop(uint32_t n)
{
  uint32_t i;
  for(i=0;i<n;i++){
    __asm volatile ("nop");
  }
}

/*
typedef  void (*pFunction)(void);
//void jump(int addr)
//{
//  uint32_t J;
//  register uint32_t __regMainStackPointer     __asm("msp");
//  __regMainStackPointer = *(uint32_t*)(addr);
//  J =  *(uint32_t*) (addr + 4);
//  ((pFunction)(J))();
//  while(1);
//}

uint32_t ReadTrng(uint8_t rate)
{
  uint32_t data;
  sys_ctrl_reg->cgu_cfg3.f.apb_clk_trng_gate = 0x1;
  trng_reg->TRNG_CONFIG.f.rate_osc = rate-1;
  trng_reg->TRNG_DATA_CTRL.f.data_mode = 0x2;
  trng_reg->TRNG_DATA_CTRL.f.data_val = 0x0;
  trng_reg->TRNG_CONFIG.f.int_mask = 0x1;
  trng_reg->TRNG_CONFIG.f.ena_gen = 0x1;
  while(trng_reg->TRNG_DATA_CTRL.f.data_val==0x0);
  trng_reg->TRNG_CONFIG.f.ena_gen = 0x0;
  data = trng_reg->TRNG_DATA.r;
  sys_ctrl_reg->cgu_cfg3.f.apb_clk_trng_gate = 0x0;
  return data;
}
*/
///////////////////
// printf           
///////////////////
#ifdef __GNUC__
/* With GCC/RAISONANCE, small printf (option LD Linker->Libraries->Small printf
     set to 'Yes') calls __io_putchar() */
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */

// polling
void sendchar(volatile UART_REG_H* pBase, uint8_t ch)
{
	while(pBase->UARTFR.f.TXFF == 1);
	pBase->UARTDR.f.DATA = ch;

}

//��ʹ�ð�����ģʽ
#if 0 //���û����Σ�����Ҫ��targetѡ����ѡ��ʹ��USE microLIB
#pragma import(__use_no_semihosting)
struct __FILE  
{  
	int handle;  
};  
FILE __stdout;  

_sys_exit(int x)  
{  
	x = x;  
}
#endif

PUTCHAR_PROTOTYPE
{
// 	/* Place your implementation of fputc here */
// 	/* e.g. write a character to the USART */
// 	//USART_SendData(USART1,(u8)ch);
#if(USE_UART1)
sendchar(uart1_reg, (uint8_t)ch);
#else
sendchar(uart0_reg, (uint8_t)ch);
#endif

// 	/* Loop until the end of transmission */
// 	//while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);

 	return ch;
}

#endif
