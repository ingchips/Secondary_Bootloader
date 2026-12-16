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
// File         : rtimer_reg.h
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
#ifndef RTIMER_REG__H
#define RTIMER_REG__H

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t Counter                          : 32;
    }f;
}rTIMER_REG_TMR_CNT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t Compare                          : 32;
    }f;
}rTIMER_REG_TMR_CMP;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t EN                               : 1 ;
        volatile uint32_t CC                               : 1 ;
        volatile uint32_t OM                               : 2 ;
        volatile uint32_t IE                               : 1 ;
        volatile uint32_t EE                               : 1 ;
        volatile uint32_t IS                               : 1 ;
        volatile uint32_t ES                               : 1 ;
        volatile uint32_t unused0                          : 7 ;
        volatile uint32_t HE                               : 1 ;
        volatile uint32_t unused1                          : 16;
    }f;
}rTIMER_REG_TMR_CTL;

typedef struct
{
volatile rTIMER_REG_TMR_CNT                                          TMR_CNT                       ; //0x0
volatile rTIMER_REG_TMR_CMP                                          TMR_CMP                       ; //0x4
volatile rTIMER_REG_TMR_CTL                                          TMR_CTL                       ; //0x8
}rTIMER_REG_H;

#endif //rTIMER_REG__H
