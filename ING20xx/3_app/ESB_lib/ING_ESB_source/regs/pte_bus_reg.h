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
// File         : pte_bus_reg.h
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
#ifndef PTE_BUS_REG__H
#define PTE_BUS_REG__H

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_task0                      : 1 ;
        volatile uint32_t unused0                          : 31;
    }f;
}pte_bus_REG_REG_P1_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_task1                      : 1 ;
        volatile uint32_t unused1                          : 31;
    }f;
}pte_bus_REG_REG_P1_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_task2                      : 1 ;
        volatile uint32_t unused2                          : 31;
    }f;
}pte_bus_REG_REG_P1_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_task3                      : 1 ;
        volatile uint32_t unused3                          : 31;
    }f;
}pte_bus_REG_REG_P1_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_task4                      : 1 ;
        volatile uint32_t unused4                          : 31;
    }f;
}pte_bus_REG_REG_P1_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_task5                      : 1 ;
        volatile uint32_t unused5                          : 31;
    }f;
}pte_bus_REG_REG_P1_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_sub_task0_chidx            : 4 ;
        volatile uint32_t unused6                          : 27;
        volatile uint32_t peri1_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P1_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_sub_task1_chidx            : 4 ;
        volatile uint32_t unused7                          : 27;
        volatile uint32_t peri1_sub_task1_en               : 1 ;
    }f;
}pte_bus_REG_REG_P1_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_sub_task2_chidx            : 4 ;
        volatile uint32_t unused8                          : 27;
        volatile uint32_t peri1_sub_task2_en               : 1 ;
    }f;
}pte_bus_REG_REG_P1_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_sub_task3_chidx            : 4 ;
        volatile uint32_t unused9                          : 27;
        volatile uint32_t peri1_sub_task3_en               : 1 ;
    }f;
}pte_bus_REG_REG_P1_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_sub_task4_chidx            : 4 ;
        volatile uint32_t unused10                         : 27;
        volatile uint32_t peri1_sub_task4_en               : 1 ;
    }f;
}pte_bus_REG_REG_P1_SUB_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_sub_task5_chidx            : 4 ;
        volatile uint32_t unused11                         : 27;
        volatile uint32_t peri1_sub_task5_en               : 1 ;
    }f;
}pte_bus_REG_REG_P1_SUB_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_event0                     : 1 ;
        volatile uint32_t peri1_event1                     : 1 ;
        volatile uint32_t peri1_event2                     : 1 ;
        volatile uint32_t unused12                         : 29;
    }f;
}pte_bus_REG_REG_P1_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_pub_event0_chidx           : 4 ;
        volatile uint32_t unused13                         : 27;
        volatile uint32_t peri1_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P1_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_pub_event1_chidx           : 4 ;
        volatile uint32_t unused14                         : 27;
        volatile uint32_t peri1_pub_event1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P1_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri1_pub_event2_chidx           : 4 ;
        volatile uint32_t unused15                         : 27;
        volatile uint32_t peri1_pub_event2_en              : 1 ;
    }f;
}pte_bus_REG_REG_P1_PUB_EVENT2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_event0                     : 1 ;
        volatile uint32_t peri2_event1                     : 1 ;
        volatile uint32_t peri2_event2                     : 1 ;
        volatile uint32_t peri2_event3                     : 1 ;
        volatile uint32_t peri2_event4                     : 1 ;
        volatile uint32_t peri2_event5                     : 1 ;
        volatile uint32_t peri2_event6                     : 1 ;
        volatile uint32_t peri2_event7                     : 1 ;
        volatile uint32_t unused16                         : 24;
    }f;
}pte_bus_REG_REG_P2_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event0_chidx           : 4 ;
        volatile uint32_t unused17                         : 27;
        volatile uint32_t peri2_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event1_chidx           : 4 ;
        volatile uint32_t unused18                         : 27;
        volatile uint32_t peri2_pub_event1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event2_chidx           : 4 ;
        volatile uint32_t unused19                         : 27;
        volatile uint32_t peri2_pub_event2_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event3_chidx           : 4 ;
        volatile uint32_t unused20                         : 27;
        volatile uint32_t peri2_pub_event3_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event4_chidx           : 4 ;
        volatile uint32_t unused21                         : 27;
        volatile uint32_t peri2_pub_event4_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event5_chidx           : 4 ;
        volatile uint32_t unused22                         : 27;
        volatile uint32_t peri2_pub_event5_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event6_chidx           : 4 ;
        volatile uint32_t unused23                         : 27;
        volatile uint32_t peri2_pub_event6_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri2_pub_event7_chidx           : 4 ;
        volatile uint32_t unused24                         : 27;
        volatile uint32_t peri2_pub_event7_en              : 1 ;
    }f;
}pte_bus_REG_REG_P2_PUB_EVENT7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task0                      : 1 ;
        volatile uint32_t unused25                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task1                      : 1 ;
        volatile uint32_t unused26                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task2                      : 1 ;
        volatile uint32_t unused27                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task3                      : 1 ;
        volatile uint32_t unused28                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task4                      : 1 ;
        volatile uint32_t unused29                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task5                      : 1 ;
        volatile uint32_t unused30                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task6                      : 1 ;
        volatile uint32_t unused31                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task7                      : 1 ;
        volatile uint32_t unused32                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task8                      : 1 ;
        volatile uint32_t unused33                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task9                      : 1 ;
        volatile uint32_t unused34                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task10                     : 1 ;
        volatile uint32_t unused35                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task11                     : 1 ;
        volatile uint32_t unused36                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task12                     : 1 ;
        volatile uint32_t unused37                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task13                     : 1 ;
        volatile uint32_t unused38                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task14                     : 1 ;
        volatile uint32_t unused39                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task15                     : 1 ;
        volatile uint32_t unused40                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task16                     : 1 ;
        volatile uint32_t unused41                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK16;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task17                     : 1 ;
        volatile uint32_t unused42                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK17;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task18                     : 1 ;
        volatile uint32_t unused43                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK18;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task19                     : 1 ;
        volatile uint32_t unused44                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK19;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task20                     : 1 ;
        volatile uint32_t unused45                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK20;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task21                     : 1 ;
        volatile uint32_t unused46                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK21;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task22                     : 1 ;
        volatile uint32_t unused47                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK22;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_task23                     : 1 ;
        volatile uint32_t unused48                         : 31;
    }f;
}pte_bus_REG_REG_P3_TASK23;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task0_chidx            : 4 ;
        volatile uint32_t unused49                         : 27;
        volatile uint32_t peri3_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task1_chidx            : 4 ;
        volatile uint32_t unused50                         : 27;
        volatile uint32_t peri3_sub_task1_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task2_chidx            : 4 ;
        volatile uint32_t unused51                         : 27;
        volatile uint32_t peri3_sub_task2_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task3_chidx            : 4 ;
        volatile uint32_t unused52                         : 27;
        volatile uint32_t peri3_sub_task3_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task4_chidx            : 4 ;
        volatile uint32_t unused53                         : 27;
        volatile uint32_t peri3_sub_task4_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task5_chidx            : 4 ;
        volatile uint32_t unused54                         : 27;
        volatile uint32_t peri3_sub_task5_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task6_chidx            : 4 ;
        volatile uint32_t unused55                         : 27;
        volatile uint32_t peri3_sub_task6_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task7_chidx            : 4 ;
        volatile uint32_t unused56                         : 27;
        volatile uint32_t peri3_sub_task7_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task8_chidx            : 4 ;
        volatile uint32_t unused57                         : 27;
        volatile uint32_t peri3_sub_task8_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task9_chidx            : 4 ;
        volatile uint32_t unused58                         : 27;
        volatile uint32_t peri3_sub_task9_en               : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task10_chidx           : 4 ;
        volatile uint32_t unused59                         : 27;
        volatile uint32_t peri3_sub_task10_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task11_chidx           : 4 ;
        volatile uint32_t unused60                         : 27;
        volatile uint32_t peri3_sub_task11_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task12_chidx           : 4 ;
        volatile uint32_t unused61                         : 27;
        volatile uint32_t peri3_sub_task12_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task13_chidx           : 4 ;
        volatile uint32_t unused62                         : 27;
        volatile uint32_t peri3_sub_task13_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task14_chidx           : 4 ;
        volatile uint32_t unused63                         : 27;
        volatile uint32_t peri3_sub_task14_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task15_chidx           : 4 ;
        volatile uint32_t unused64                         : 27;
        volatile uint32_t peri3_sub_task15_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task16_chidx           : 4 ;
        volatile uint32_t unused65                         : 27;
        volatile uint32_t peri3_sub_task16_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK16;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task17_chidx           : 4 ;
        volatile uint32_t unused66                         : 27;
        volatile uint32_t peri3_sub_task17_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK17;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task18_chidx           : 4 ;
        volatile uint32_t unused67                         : 27;
        volatile uint32_t peri3_sub_task18_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK18;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task19_chidx           : 4 ;
        volatile uint32_t unused68                         : 27;
        volatile uint32_t peri3_sub_task19_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK19;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task20_chidx           : 4 ;
        volatile uint32_t unused69                         : 27;
        volatile uint32_t peri3_sub_task20_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK20;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task21_chidx           : 4 ;
        volatile uint32_t unused70                         : 27;
        volatile uint32_t peri3_sub_task21_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK21;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task22_chidx           : 4 ;
        volatile uint32_t unused71                         : 27;
        volatile uint32_t peri3_sub_task22_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK22;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_sub_task23_chidx           : 4 ;
        volatile uint32_t unused72                         : 27;
        volatile uint32_t peri3_sub_task23_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_SUB_TASK23;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_event0                     : 1 ;
        volatile uint32_t peri3_event1                     : 1 ;
        volatile uint32_t peri3_event2                     : 1 ;
        volatile uint32_t peri3_event3                     : 1 ;
        volatile uint32_t peri3_event4                     : 1 ;
        volatile uint32_t peri3_event5                     : 1 ;
        volatile uint32_t peri3_event6                     : 1 ;
        volatile uint32_t peri3_event7                     : 1 ;
        volatile uint32_t unused73                         : 24;
    }f;
}pte_bus_REG_REG_P3_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event0_chidx           : 4 ;
        volatile uint32_t unused74                         : 27;
        volatile uint32_t peri3_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event1_chidx           : 4 ;
        volatile uint32_t unused75                         : 27;
        volatile uint32_t peri3_pub_event1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event2_chidx           : 4 ;
        volatile uint32_t unused76                         : 27;
        volatile uint32_t peri3_pub_event2_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event3_chidx           : 4 ;
        volatile uint32_t unused77                         : 27;
        volatile uint32_t peri3_pub_event3_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event4_chidx           : 4 ;
        volatile uint32_t unused78                         : 27;
        volatile uint32_t peri3_pub_event4_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event5_chidx           : 4 ;
        volatile uint32_t unused79                         : 27;
        volatile uint32_t peri3_pub_event5_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event6_chidx           : 4 ;
        volatile uint32_t unused80                         : 27;
        volatile uint32_t peri3_pub_event6_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri3_pub_event7_chidx           : 4 ;
        volatile uint32_t unused81                         : 27;
        volatile uint32_t peri3_pub_event7_en              : 1 ;
    }f;
}pte_bus_REG_REG_P3_PUB_EVENT7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task0                      : 1 ;
        volatile uint32_t unused82                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task1                      : 1 ;
        volatile uint32_t unused83                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task2                      : 1 ;
        volatile uint32_t unused84                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task3                      : 1 ;
        volatile uint32_t unused85                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task4                      : 1 ;
        volatile uint32_t unused86                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task5                      : 1 ;
        volatile uint32_t unused87                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task6                      : 1 ;
        volatile uint32_t unused88                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task7                      : 1 ;
        volatile uint32_t unused89                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task8                      : 1 ;
        volatile uint32_t unused90                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task9                      : 1 ;
        volatile uint32_t unused91                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task10                     : 1 ;
        volatile uint32_t unused92                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task11                     : 1 ;
        volatile uint32_t unused93                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task12                     : 1 ;
        volatile uint32_t unused94                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task13                     : 1 ;
        volatile uint32_t unused95                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task14                     : 1 ;
        volatile uint32_t unused96                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_task15                     : 1 ;
        volatile uint32_t unused97                         : 31;
    }f;
}pte_bus_REG_REG_P4_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task0_chidx            : 4 ;
        volatile uint32_t unused98                         : 27;
        volatile uint32_t peri4_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task1_chidx            : 4 ;
        volatile uint32_t unused99                         : 27;
        volatile uint32_t peri4_sub_task1_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task2_chidx            : 4 ;
        volatile uint32_t unused100                        : 27;
        volatile uint32_t peri4_sub_task2_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task3_chidx            : 4 ;
        volatile uint32_t unused101                        : 27;
        volatile uint32_t peri4_sub_task3_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task4_chidx            : 4 ;
        volatile uint32_t unused102                        : 27;
        volatile uint32_t peri4_sub_task4_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task5_chidx            : 4 ;
        volatile uint32_t unused103                        : 27;
        volatile uint32_t peri4_sub_task5_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task6_chidx            : 4 ;
        volatile uint32_t unused104                        : 27;
        volatile uint32_t peri4_sub_task6_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task7_chidx            : 4 ;
        volatile uint32_t unused105                        : 27;
        volatile uint32_t peri4_sub_task7_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task8_chidx            : 4 ;
        volatile uint32_t unused106                        : 27;
        volatile uint32_t peri4_sub_task8_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task9_chidx            : 4 ;
        volatile uint32_t unused107                        : 27;
        volatile uint32_t peri4_sub_task9_en               : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task10_chidx           : 4 ;
        volatile uint32_t unused108                        : 27;
        volatile uint32_t peri4_sub_task10_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task11_chidx           : 4 ;
        volatile uint32_t unused109                        : 27;
        volatile uint32_t peri4_sub_task11_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task12_chidx           : 4 ;
        volatile uint32_t unused110                        : 27;
        volatile uint32_t peri4_sub_task12_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task13_chidx           : 4 ;
        volatile uint32_t unused111                        : 27;
        volatile uint32_t peri4_sub_task13_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task14_chidx           : 4 ;
        volatile uint32_t unused112                        : 27;
        volatile uint32_t peri4_sub_task14_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_sub_task15_chidx           : 4 ;
        volatile uint32_t unused113                        : 27;
        volatile uint32_t peri4_sub_task15_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_SUB_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_event0                     : 1 ;
        volatile uint32_t peri4_event1                     : 1 ;
        volatile uint32_t peri4_event2                     : 1 ;
        volatile uint32_t peri4_event3                     : 1 ;
        volatile uint32_t peri4_event4                     : 1 ;
        volatile uint32_t peri4_event5                     : 1 ;
        volatile uint32_t peri4_event6                     : 1 ;
        volatile uint32_t peri4_event7                     : 1 ;
        volatile uint32_t unused114                        : 24;
    }f;
}pte_bus_REG_REG_P4_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event0_chidx           : 4 ;
        volatile uint32_t unused115                        : 27;
        volatile uint32_t peri4_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event1_chidx           : 4 ;
        volatile uint32_t unused116                        : 27;
        volatile uint32_t peri4_pub_event1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event2_chidx           : 4 ;
        volatile uint32_t unused117                        : 27;
        volatile uint32_t peri4_pub_event2_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event3_chidx           : 4 ;
        volatile uint32_t unused118                        : 27;
        volatile uint32_t peri4_pub_event3_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event4_chidx           : 4 ;
        volatile uint32_t unused119                        : 27;
        volatile uint32_t peri4_pub_event4_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event5_chidx           : 4 ;
        volatile uint32_t unused120                        : 27;
        volatile uint32_t peri4_pub_event5_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event6_chidx           : 4 ;
        volatile uint32_t unused121                        : 27;
        volatile uint32_t peri4_pub_event6_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri4_pub_event7_chidx           : 4 ;
        volatile uint32_t unused122                        : 27;
        volatile uint32_t peri4_pub_event7_en              : 1 ;
    }f;
}pte_bus_REG_REG_P4_PUB_EVENT7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri5_task0                      : 1 ;
        volatile uint32_t unused123                        : 31;
    }f;
}pte_bus_REG_REG_P5_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri5_task1                      : 1 ;
        volatile uint32_t unused124                        : 31;
    }f;
}pte_bus_REG_REG_P5_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri5_sub_task0_chidx            : 4 ;
        volatile uint32_t unused125                        : 27;
        volatile uint32_t peri5_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P5_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri5_sub_task1_chidx            : 4 ;
        volatile uint32_t unused126                        : 27;
        volatile uint32_t peri5_sub_task1_en               : 1 ;
    }f;
}pte_bus_REG_REG_P5_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri5_event0                     : 1 ;
        volatile uint32_t unused127                        : 31;
    }f;
}pte_bus_REG_REG_P5_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri5_pub_event0_chidx           : 4 ;
        volatile uint32_t unused128                        : 27;
        volatile uint32_t peri5_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P5_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri6_task0                      : 1 ;
        volatile uint32_t unused129                        : 31;
    }f;
}pte_bus_REG_REG_P6_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri6_sub_task0_chidx            : 4 ;
        volatile uint32_t unused130                        : 27;
        volatile uint32_t peri6_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P6_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri6_event0                     : 1 ;
        volatile uint32_t unused131                        : 31;
    }f;
}pte_bus_REG_REG_P6_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri6_pub_event0_chidx           : 4 ;
        volatile uint32_t unused132                        : 27;
        volatile uint32_t peri6_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P6_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_task0                      : 1 ;
        volatile uint32_t unused133                        : 31;
    }f;
}pte_bus_REG_REG_P7_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_task1                      : 1 ;
        volatile uint32_t unused134                        : 31;
    }f;
}pte_bus_REG_REG_P7_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_task2                      : 1 ;
        volatile uint32_t unused135                        : 31;
    }f;
}pte_bus_REG_REG_P7_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_sub_task0_chidx            : 4 ;
        volatile uint32_t unused136                        : 27;
        volatile uint32_t peri7_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P7_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_sub_task1_chidx            : 4 ;
        volatile uint32_t unused137                        : 27;
        volatile uint32_t peri7_sub_task1_en               : 1 ;
    }f;
}pte_bus_REG_REG_P7_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_sub_task2_chidx            : 4 ;
        volatile uint32_t unused138                        : 27;
        volatile uint32_t peri7_sub_task2_en               : 1 ;
    }f;
}pte_bus_REG_REG_P7_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_event0                     : 1 ;
        volatile uint32_t peri7_event1                     : 1 ;
        volatile uint32_t unused139                        : 30;
    }f;
}pte_bus_REG_REG_P7_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_pub_event0_chidx           : 4 ;
        volatile uint32_t unused140                        : 27;
        volatile uint32_t peri7_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P7_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri7_pub_event1_chidx           : 4 ;
        volatile uint32_t unused141                        : 27;
        volatile uint32_t peri7_pub_event1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P7_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_task0                      : 1 ;
        volatile uint32_t unused142                        : 31;
    }f;
}pte_bus_REG_REG_P8_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_task1                      : 1 ;
        volatile uint32_t unused143                        : 31;
    }f;
}pte_bus_REG_REG_P8_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_task2                      : 1 ;
        volatile uint32_t unused144                        : 31;
    }f;
}pte_bus_REG_REG_P8_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_task3                      : 1 ;
        volatile uint32_t unused145                        : 31;
    }f;
}pte_bus_REG_REG_P8_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_sub_task0_chidx            : 4 ;
        volatile uint32_t unused146                        : 27;
        volatile uint32_t peri8_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P8_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_sub_task1_chidx            : 4 ;
        volatile uint32_t unused147                        : 27;
        volatile uint32_t peri8_sub_task1_en               : 1 ;
    }f;
}pte_bus_REG_REG_P8_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_sub_task2_chidx            : 4 ;
        volatile uint32_t unused148                        : 27;
        volatile uint32_t peri8_sub_task2_en               : 1 ;
    }f;
}pte_bus_REG_REG_P8_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_sub_task3_chidx            : 4 ;
        volatile uint32_t unused149                        : 27;
        volatile uint32_t peri8_sub_task3_en               : 1 ;
    }f;
}pte_bus_REG_REG_P8_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_event0                     : 1 ;
        volatile uint32_t peri8_event1                     : 1 ;
        volatile uint32_t unused150                        : 30;
    }f;
}pte_bus_REG_REG_P8_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_pub_event0_chidx           : 4 ;
        volatile uint32_t unused151                        : 27;
        volatile uint32_t peri8_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P8_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri8_pub_event1_chidx           : 4 ;
        volatile uint32_t unused152                        : 27;
        volatile uint32_t peri8_pub_event1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P8_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_task0                      : 1 ;
        volatile uint32_t unused153                        : 31;
    }f;
}pte_bus_REG_REG_P9_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_task1                      : 1 ;
        volatile uint32_t unused154                        : 31;
    }f;
}pte_bus_REG_REG_P9_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_task2                      : 1 ;
        volatile uint32_t unused155                        : 31;
    }f;
}pte_bus_REG_REG_P9_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_task3                      : 1 ;
        volatile uint32_t unused156                        : 31;
    }f;
}pte_bus_REG_REG_P9_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_sub_task0_chidx            : 4 ;
        volatile uint32_t unused157                        : 27;
        volatile uint32_t peri9_sub_task0_en               : 1 ;
    }f;
}pte_bus_REG_REG_P9_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_sub_task1_chidx            : 4 ;
        volatile uint32_t unused158                        : 27;
        volatile uint32_t peri9_sub_task1_en               : 1 ;
    }f;
}pte_bus_REG_REG_P9_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_sub_task2_chidx            : 4 ;
        volatile uint32_t unused159                        : 27;
        volatile uint32_t peri9_sub_task2_en               : 1 ;
    }f;
}pte_bus_REG_REG_P9_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_sub_task3_chidx            : 4 ;
        volatile uint32_t unused160                        : 27;
        volatile uint32_t peri9_sub_task3_en               : 1 ;
    }f;
}pte_bus_REG_REG_P9_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_event0                     : 1 ;
        volatile uint32_t peri9_event1                     : 1 ;
        volatile uint32_t unused161                        : 30;
    }f;
}pte_bus_REG_REG_P9_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_pub_event0_chidx           : 4 ;
        volatile uint32_t unused162                        : 27;
        volatile uint32_t peri9_pub_event0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P9_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri9_pub_event1_chidx           : 4 ;
        volatile uint32_t unused163                        : 27;
        volatile uint32_t peri9_pub_event1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P9_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri10_task0                     : 1 ;
        volatile uint32_t unused164                        : 31;
    }f;
}pte_bus_REG_REG_P10_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri10_task1                     : 1 ;
        volatile uint32_t unused165                        : 31;
    }f;
}pte_bus_REG_REG_P10_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri10_sub_task0_chidx           : 4 ;
        volatile uint32_t unused166                        : 27;
        volatile uint32_t peri10_sub_task0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P10_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri10_sub_task1_chidx           : 4 ;
        volatile uint32_t unused167                        : 27;
        volatile uint32_t peri10_sub_task1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P10_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri10_event0                    : 1 ;
        volatile uint32_t unused168                        : 31;
    }f;
}pte_bus_REG_REG_P10_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri10_pub_event0_chidx          : 4 ;
        volatile uint32_t unused169                        : 27;
        volatile uint32_t peri10_pub_event0_en             : 1 ;
    }f;
}pte_bus_REG_REG_P10_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task0                     : 1 ;
        volatile uint32_t unused170                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task1                     : 1 ;
        volatile uint32_t unused171                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task2                     : 1 ;
        volatile uint32_t unused172                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task3                     : 1 ;
        volatile uint32_t unused173                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task4                     : 1 ;
        volatile uint32_t unused174                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task5                     : 1 ;
        volatile uint32_t unused175                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task6                     : 1 ;
        volatile uint32_t unused176                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task7                     : 1 ;
        volatile uint32_t unused177                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task8                     : 1 ;
        volatile uint32_t unused178                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task9                     : 1 ;
        volatile uint32_t unused179                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task10                    : 1 ;
        volatile uint32_t unused180                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task11                    : 1 ;
        volatile uint32_t unused181                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task12                    : 1 ;
        volatile uint32_t unused182                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task13                    : 1 ;
        volatile uint32_t unused183                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task14                    : 1 ;
        volatile uint32_t unused184                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task15                    : 1 ;
        volatile uint32_t unused185                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task16                    : 1 ;
        volatile uint32_t unused186                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK16;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task17                    : 1 ;
        volatile uint32_t unused187                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK17;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task18                    : 1 ;
        volatile uint32_t unused188                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK18;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task19                    : 1 ;
        volatile uint32_t unused189                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK19;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_task20                    : 1 ;
        volatile uint32_t unused190                        : 31;
    }f;
}pte_bus_REG_REG_P11_TASK20;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task0_chidx           : 4 ;
        volatile uint32_t unused191                        : 27;
        volatile uint32_t peri11_sub_task0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task1_chidx           : 4 ;
        volatile uint32_t unused192                        : 27;
        volatile uint32_t peri11_sub_task1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task2_chidx           : 4 ;
        volatile uint32_t unused193                        : 27;
        volatile uint32_t peri11_sub_task2_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task3_chidx           : 4 ;
        volatile uint32_t unused194                        : 27;
        volatile uint32_t peri11_sub_task3_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task4_chidx           : 4 ;
        volatile uint32_t unused195                        : 27;
        volatile uint32_t peri11_sub_task4_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task5_chidx           : 4 ;
        volatile uint32_t unused196                        : 27;
        volatile uint32_t peri11_sub_task5_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task6_chidx           : 4 ;
        volatile uint32_t unused197                        : 27;
        volatile uint32_t peri11_sub_task6_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task7_chidx           : 4 ;
        volatile uint32_t unused198                        : 27;
        volatile uint32_t peri11_sub_task7_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task8_chidx           : 4 ;
        volatile uint32_t unused199                        : 27;
        volatile uint32_t peri11_sub_task8_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task9_chidx           : 4 ;
        volatile uint32_t unused200                        : 27;
        volatile uint32_t peri11_sub_task9_en              : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task10_chidx          : 4 ;
        volatile uint32_t unused201                        : 27;
        volatile uint32_t peri11_sub_task10_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task11_chidx          : 4 ;
        volatile uint32_t unused202                        : 27;
        volatile uint32_t peri11_sub_task11_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task12_chidx          : 4 ;
        volatile uint32_t unused203                        : 27;
        volatile uint32_t peri11_sub_task12_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task13_chidx          : 4 ;
        volatile uint32_t unused204                        : 27;
        volatile uint32_t peri11_sub_task13_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task14_chidx          : 4 ;
        volatile uint32_t unused205                        : 27;
        volatile uint32_t peri11_sub_task14_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task15_chidx          : 4 ;
        volatile uint32_t unused206                        : 27;
        volatile uint32_t peri11_sub_task15_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task16_chidx          : 4 ;
        volatile uint32_t unused207                        : 27;
        volatile uint32_t peri11_sub_task16_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK16;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task17_chidx          : 4 ;
        volatile uint32_t unused208                        : 27;
        volatile uint32_t peri11_sub_task17_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK17;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task18_chidx          : 4 ;
        volatile uint32_t unused209                        : 27;
        volatile uint32_t peri11_sub_task18_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK18;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task19_chidx          : 4 ;
        volatile uint32_t unused210                        : 27;
        volatile uint32_t peri11_sub_task19_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK19;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_sub_task20_chidx          : 4 ;
        volatile uint32_t unused211                        : 27;
        volatile uint32_t peri11_sub_task20_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_SUB_TASK20;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_event0                    : 1 ;
        volatile uint32_t peri11_event1                    : 1 ;
        volatile uint32_t peri11_event2                    : 1 ;
        volatile uint32_t peri11_event3                    : 1 ;
        volatile uint32_t peri11_event4                    : 1 ;
        volatile uint32_t peri11_event5                    : 1 ;
        volatile uint32_t peri11_event6                    : 1 ;
        volatile uint32_t peri11_event7                    : 1 ;
        volatile uint32_t peri11_event8                    : 1 ;
        volatile uint32_t unused212                        : 23;
    }f;
}pte_bus_REG_REG_P11_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event0_chidx          : 4 ;
        volatile uint32_t unused213                        : 27;
        volatile uint32_t peri11_pub_event0_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event1_chidx          : 4 ;
        volatile uint32_t unused214                        : 27;
        volatile uint32_t peri11_pub_event1_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event2_chidx          : 4 ;
        volatile uint32_t unused215                        : 27;
        volatile uint32_t peri11_pub_event2_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event3_chidx          : 4 ;
        volatile uint32_t unused216                        : 27;
        volatile uint32_t peri11_pub_event3_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event4_chidx          : 4 ;
        volatile uint32_t unused217                        : 27;
        volatile uint32_t peri11_pub_event4_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event5_chidx          : 4 ;
        volatile uint32_t unused218                        : 27;
        volatile uint32_t peri11_pub_event5_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event6_chidx          : 4 ;
        volatile uint32_t unused219                        : 27;
        volatile uint32_t peri11_pub_event6_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event7_chidx          : 4 ;
        volatile uint32_t unused220                        : 27;
        volatile uint32_t peri11_pub_event7_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri11_pub_event8_chidx          : 4 ;
        volatile uint32_t unused221                        : 27;
        volatile uint32_t peri11_pub_event8_en             : 1 ;
    }f;
}pte_bus_REG_REG_P11_PUB_EVENT8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task0                     : 1 ;
        volatile uint32_t unused222                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task1                     : 1 ;
        volatile uint32_t unused223                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task2                     : 1 ;
        volatile uint32_t unused224                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task3                     : 1 ;
        volatile uint32_t unused225                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task4                     : 1 ;
        volatile uint32_t unused226                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task5                     : 1 ;
        volatile uint32_t unused227                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task6                     : 1 ;
        volatile uint32_t unused228                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task7                     : 1 ;
        volatile uint32_t unused229                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task8                     : 1 ;
        volatile uint32_t unused230                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task9                     : 1 ;
        volatile uint32_t unused231                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task10                    : 1 ;
        volatile uint32_t unused232                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task11                    : 1 ;
        volatile uint32_t unused233                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task12                    : 1 ;
        volatile uint32_t unused234                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task13                    : 1 ;
        volatile uint32_t unused235                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task14                    : 1 ;
        volatile uint32_t unused236                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_task15                    : 1 ;
        volatile uint32_t unused237                        : 31;
    }f;
}pte_bus_REG_REG_P12_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task0_chidx           : 4 ;
        volatile uint32_t unused238                        : 27;
        volatile uint32_t peri12_sub_task0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task1_chidx           : 4 ;
        volatile uint32_t unused239                        : 27;
        volatile uint32_t peri12_sub_task1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task2_chidx           : 4 ;
        volatile uint32_t unused240                        : 27;
        volatile uint32_t peri12_sub_task2_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task3_chidx           : 4 ;
        volatile uint32_t unused241                        : 27;
        volatile uint32_t peri12_sub_task3_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task4_chidx           : 4 ;
        volatile uint32_t unused242                        : 27;
        volatile uint32_t peri12_sub_task4_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task5_chidx           : 4 ;
        volatile uint32_t unused243                        : 27;
        volatile uint32_t peri12_sub_task5_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task6_chidx           : 4 ;
        volatile uint32_t unused244                        : 27;
        volatile uint32_t peri12_sub_task6_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task7_chidx           : 4 ;
        volatile uint32_t unused245                        : 27;
        volatile uint32_t peri12_sub_task7_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task8_chidx           : 4 ;
        volatile uint32_t unused246                        : 27;
        volatile uint32_t peri12_sub_task8_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK8;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task9_chidx           : 4 ;
        volatile uint32_t unused247                        : 27;
        volatile uint32_t peri12_sub_task9_en              : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK9;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task10_chidx          : 4 ;
        volatile uint32_t unused248                        : 27;
        volatile uint32_t peri12_sub_task10_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK10;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task11_chidx          : 4 ;
        volatile uint32_t unused249                        : 27;
        volatile uint32_t peri12_sub_task11_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK11;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task12_chidx          : 4 ;
        volatile uint32_t unused250                        : 27;
        volatile uint32_t peri12_sub_task12_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK12;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task13_chidx          : 4 ;
        volatile uint32_t unused251                        : 27;
        volatile uint32_t peri12_sub_task13_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK13;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task14_chidx          : 4 ;
        volatile uint32_t unused252                        : 27;
        volatile uint32_t peri12_sub_task14_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK14;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_sub_task15_chidx          : 4 ;
        volatile uint32_t unused253                        : 27;
        volatile uint32_t peri12_sub_task15_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_SUB_TASK15;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_event0                    : 1 ;
        volatile uint32_t peri12_event1                    : 1 ;
        volatile uint32_t peri12_event2                    : 1 ;
        volatile uint32_t peri12_event3                    : 1 ;
        volatile uint32_t peri12_event4                    : 1 ;
        volatile uint32_t peri12_event5                    : 1 ;
        volatile uint32_t peri12_event6                    : 1 ;
        volatile uint32_t peri12_event7                    : 1 ;
        volatile uint32_t unused254                        : 24;
    }f;
}pte_bus_REG_REG_P12_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event0_chidx          : 4 ;
        volatile uint32_t unused255                        : 27;
        volatile uint32_t peri12_pub_event0_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event1_chidx          : 4 ;
        volatile uint32_t unused256                        : 27;
        volatile uint32_t peri12_pub_event1_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event2_chidx          : 4 ;
        volatile uint32_t unused257                        : 27;
        volatile uint32_t peri12_pub_event2_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event3_chidx          : 4 ;
        volatile uint32_t unused258                        : 27;
        volatile uint32_t peri12_pub_event3_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event4_chidx          : 4 ;
        volatile uint32_t unused259                        : 27;
        volatile uint32_t peri12_pub_event4_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT4;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event5_chidx          : 4 ;
        volatile uint32_t unused260                        : 27;
        volatile uint32_t peri12_pub_event5_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT5;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event6_chidx          : 4 ;
        volatile uint32_t unused261                        : 27;
        volatile uint32_t peri12_pub_event6_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT6;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri12_pub_event7_chidx          : 4 ;
        volatile uint32_t unused262                        : 27;
        volatile uint32_t peri12_pub_event7_en             : 1 ;
    }f;
}pte_bus_REG_REG_P12_PUB_EVENT7;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_task0                     : 1 ;
        volatile uint32_t unused263                        : 31;
    }f;
}pte_bus_REG_REG_P13_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_task1                     : 1 ;
        volatile uint32_t unused264                        : 31;
    }f;
}pte_bus_REG_REG_P13_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_task2                     : 1 ;
        volatile uint32_t unused265                        : 31;
    }f;
}pte_bus_REG_REG_P13_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_task3                     : 1 ;
        volatile uint32_t unused266                        : 31;
    }f;
}pte_bus_REG_REG_P13_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_sub_task0_chidx           : 4 ;
        volatile uint32_t unused267                        : 27;
        volatile uint32_t peri13_sub_task0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P13_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_sub_task1_chidx           : 4 ;
        volatile uint32_t unused268                        : 27;
        volatile uint32_t peri13_sub_task1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P13_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_sub_task2_chidx           : 4 ;
        volatile uint32_t unused269                        : 27;
        volatile uint32_t peri13_sub_task2_en              : 1 ;
    }f;
}pte_bus_REG_REG_P13_SUB_TASK2;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri13_sub_task3_chidx           : 4 ;
        volatile uint32_t unused270                        : 27;
        volatile uint32_t peri13_sub_task3_en              : 1 ;
    }f;
}pte_bus_REG_REG_P13_SUB_TASK3;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri14_task0                     : 1 ;
        volatile uint32_t unused271                        : 31;
    }f;
}pte_bus_REG_REG_P14_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri14_sub_task0_chidx           : 4 ;
        volatile uint32_t unused272                        : 27;
        volatile uint32_t peri14_sub_task0_en              : 1 ;
    }f;
}pte_bus_REG_REG_P14_SUB_TASK0;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri14_task1                     : 1 ;
        volatile uint32_t unused273                        : 31;
    }f;
}pte_bus_REG_REG_P14_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri14_sub_task1_chidx           : 4 ;
        volatile uint32_t unused274                        : 27;
        volatile uint32_t peri14_sub_task1_en              : 1 ;
    }f;
}pte_bus_REG_REG_P14_SUB_TASK1;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri14_event0                    : 1 ;
        volatile uint32_t unused275                        : 31;
    }f;
}pte_bus_REG_REG_P14_EVENT;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t peri14_pub_event0_chidx          : 4 ;
        volatile uint32_t unused276                        : 27;
        volatile uint32_t peri14_pub_event0_en             : 1 ;
    }f;
}pte_bus_REG_REG_P14_PUB_EVENT0;

typedef struct
{
volatile pte_bus_REG_REG_P1_TASK0                                    REG_P1_TASK0                  ; //0x0
volatile pte_bus_REG_REG_P1_TASK1                                    REG_P1_TASK1                  ; //0x4
volatile pte_bus_REG_REG_P1_TASK2                                    REG_P1_TASK2                  ; //0x8
volatile pte_bus_REG_REG_P1_TASK3                                    REG_P1_TASK3                  ; //0xC
volatile pte_bus_REG_REG_P1_TASK4                                    REG_P1_TASK4                  ; //0x10
volatile pte_bus_REG_REG_P1_TASK5                                    REG_P1_TASK5                  ; //0x14
volatile uint32_t                                                    null_reg0                     ; //0x18
volatile uint32_t                                                    null_reg1                     ; //0x1C
volatile pte_bus_REG_REG_P1_SUB_TASK0                                REG_P1_SUB_TASK0              ; //0x20
volatile pte_bus_REG_REG_P1_SUB_TASK1                                REG_P1_SUB_TASK1              ; //0x24
volatile pte_bus_REG_REG_P1_SUB_TASK2                                REG_P1_SUB_TASK2              ; //0x28
volatile pte_bus_REG_REG_P1_SUB_TASK3                                REG_P1_SUB_TASK3              ; //0x2C
volatile pte_bus_REG_REG_P1_SUB_TASK4                                REG_P1_SUB_TASK4              ; //0x30
volatile pte_bus_REG_REG_P1_SUB_TASK5                                REG_P1_SUB_TASK5              ; //0x34
volatile uint32_t                                                    null_reg2                     ; //0x38
volatile uint32_t                                                    null_reg3                     ; //0x3C
volatile pte_bus_REG_REG_P1_EVENT                                    REG_P1_EVENT                  ; //0x40
volatile pte_bus_REG_REG_P1_PUB_EVENT0                               REG_P1_PUB_EVENT0             ; //0x44
volatile pte_bus_REG_REG_P1_PUB_EVENT1                               REG_P1_PUB_EVENT1             ; //0x48
volatile pte_bus_REG_REG_P1_PUB_EVENT2                               REG_P1_PUB_EVENT2             ; //0x4C
volatile pte_bus_REG_REG_P2_EVENT                                    REG_P2_EVENT                  ; //0x50
volatile pte_bus_REG_REG_P2_PUB_EVENT0                               REG_P2_PUB_EVENT0             ; //0x54
volatile pte_bus_REG_REG_P2_PUB_EVENT1                               REG_P2_PUB_EVENT1             ; //0x58
volatile pte_bus_REG_REG_P2_PUB_EVENT2                               REG_P2_PUB_EVENT2             ; //0x5C
volatile pte_bus_REG_REG_P2_PUB_EVENT3                               REG_P2_PUB_EVENT3             ; //0x60
volatile pte_bus_REG_REG_P2_PUB_EVENT4                               REG_P2_PUB_EVENT4             ; //0x64
volatile pte_bus_REG_REG_P2_PUB_EVENT5                               REG_P2_PUB_EVENT5             ; //0x68
volatile pte_bus_REG_REG_P2_PUB_EVENT6                               REG_P2_PUB_EVENT6             ; //0x6C
volatile pte_bus_REG_REG_P2_PUB_EVENT7                               REG_P2_PUB_EVENT7             ; //0x70
volatile uint32_t                                                    null_reg4                     ; //0x74
volatile uint32_t                                                    null_reg5                     ; //0x78
volatile uint32_t                                                    null_reg6                     ; //0x7C
volatile pte_bus_REG_REG_P3_TASK0                                    REG_P3_TASK0                  ; //0x80
volatile pte_bus_REG_REG_P3_TASK1                                    REG_P3_TASK1                  ; //0x84
volatile pte_bus_REG_REG_P3_TASK2                                    REG_P3_TASK2                  ; //0x88
volatile pte_bus_REG_REG_P3_TASK3                                    REG_P3_TASK3                  ; //0x8C
volatile pte_bus_REG_REG_P3_TASK4                                    REG_P3_TASK4                  ; //0x90
volatile pte_bus_REG_REG_P3_TASK5                                    REG_P3_TASK5                  ; //0x94
volatile pte_bus_REG_REG_P3_TASK6                                    REG_P3_TASK6                  ; //0x98
volatile pte_bus_REG_REG_P3_TASK7                                    REG_P3_TASK7                  ; //0x9C
volatile pte_bus_REG_REG_P3_TASK8                                    REG_P3_TASK8                  ; //0xA0
volatile pte_bus_REG_REG_P3_TASK9                                    REG_P3_TASK9                  ; //0xA4
volatile pte_bus_REG_REG_P3_TASK10                                   REG_P3_TASK10                 ; //0xA8
volatile pte_bus_REG_REG_P3_TASK11                                   REG_P3_TASK11                 ; //0xAC
volatile pte_bus_REG_REG_P3_TASK12                                   REG_P3_TASK12                 ; //0xB0
volatile pte_bus_REG_REG_P3_TASK13                                   REG_P3_TASK13                 ; //0xB4
volatile pte_bus_REG_REG_P3_TASK14                                   REG_P3_TASK14                 ; //0xB8
volatile pte_bus_REG_REG_P3_TASK15                                   REG_P3_TASK15                 ; //0xBC
volatile pte_bus_REG_REG_P3_TASK16                                   REG_P3_TASK16                 ; //0xC0
volatile pte_bus_REG_REG_P3_TASK17                                   REG_P3_TASK17                 ; //0xC4
volatile pte_bus_REG_REG_P3_TASK18                                   REG_P3_TASK18                 ; //0xC8
volatile pte_bus_REG_REG_P3_TASK19                                   REG_P3_TASK19                 ; //0xCC
volatile pte_bus_REG_REG_P3_TASK20                                   REG_P3_TASK20                 ; //0xD0
volatile pte_bus_REG_REG_P3_TASK21                                   REG_P3_TASK21                 ; //0xD4
volatile pte_bus_REG_REG_P3_TASK22                                   REG_P3_TASK22                 ; //0xD8
volatile pte_bus_REG_REG_P3_TASK23                                   REG_P3_TASK23                 ; //0xDC
volatile pte_bus_REG_REG_P3_SUB_TASK0                                REG_P3_SUB_TASK0              ; //0xE0
volatile pte_bus_REG_REG_P3_SUB_TASK1                                REG_P3_SUB_TASK1              ; //0xE4
volatile pte_bus_REG_REG_P3_SUB_TASK2                                REG_P3_SUB_TASK2              ; //0xE8
volatile pte_bus_REG_REG_P3_SUB_TASK3                                REG_P3_SUB_TASK3              ; //0xEC
volatile pte_bus_REG_REG_P3_SUB_TASK4                                REG_P3_SUB_TASK4              ; //0xF0
volatile pte_bus_REG_REG_P3_SUB_TASK5                                REG_P3_SUB_TASK5              ; //0xF4
volatile pte_bus_REG_REG_P3_SUB_TASK6                                REG_P3_SUB_TASK6              ; //0xF8
volatile pte_bus_REG_REG_P3_SUB_TASK7                                REG_P3_SUB_TASK7              ; //0xFC
volatile pte_bus_REG_REG_P3_SUB_TASK8                                REG_P3_SUB_TASK8              ; //0x100
volatile pte_bus_REG_REG_P3_SUB_TASK9                                REG_P3_SUB_TASK9              ; //0x104
volatile pte_bus_REG_REG_P3_SUB_TASK10                               REG_P3_SUB_TASK10             ; //0x108
volatile pte_bus_REG_REG_P3_SUB_TASK11                               REG_P3_SUB_TASK11             ; //0x10C
volatile pte_bus_REG_REG_P3_SUB_TASK12                               REG_P3_SUB_TASK12             ; //0x110
volatile pte_bus_REG_REG_P3_SUB_TASK13                               REG_P3_SUB_TASK13             ; //0x114
volatile pte_bus_REG_REG_P3_SUB_TASK14                               REG_P3_SUB_TASK14             ; //0x118
volatile pte_bus_REG_REG_P3_SUB_TASK15                               REG_P3_SUB_TASK15             ; //0x11C
volatile pte_bus_REG_REG_P3_SUB_TASK16                               REG_P3_SUB_TASK16             ; //0x120
volatile pte_bus_REG_REG_P3_SUB_TASK17                               REG_P3_SUB_TASK17             ; //0x124
volatile pte_bus_REG_REG_P3_SUB_TASK18                               REG_P3_SUB_TASK18             ; //0x128
volatile pte_bus_REG_REG_P3_SUB_TASK19                               REG_P3_SUB_TASK19             ; //0x12C
volatile pte_bus_REG_REG_P3_SUB_TASK20                               REG_P3_SUB_TASK20             ; //0x130
volatile pte_bus_REG_REG_P3_SUB_TASK21                               REG_P3_SUB_TASK21             ; //0x134
volatile pte_bus_REG_REG_P3_SUB_TASK22                               REG_P3_SUB_TASK22             ; //0x138
volatile pte_bus_REG_REG_P3_SUB_TASK23                               REG_P3_SUB_TASK23             ; //0x13C
volatile pte_bus_REG_REG_P3_EVENT                                    REG_P3_EVENT                  ; //0x140
volatile pte_bus_REG_REG_P3_PUB_EVENT0                               REG_P3_PUB_EVENT0             ; //0x144
volatile pte_bus_REG_REG_P3_PUB_EVENT1                               REG_P3_PUB_EVENT1             ; //0x148
volatile pte_bus_REG_REG_P3_PUB_EVENT2                               REG_P3_PUB_EVENT2             ; //0x14C
volatile pte_bus_REG_REG_P3_PUB_EVENT3                               REG_P3_PUB_EVENT3             ; //0x150
volatile pte_bus_REG_REG_P3_PUB_EVENT4                               REG_P3_PUB_EVENT4             ; //0x154
volatile pte_bus_REG_REG_P3_PUB_EVENT5                               REG_P3_PUB_EVENT5             ; //0x158
volatile pte_bus_REG_REG_P3_PUB_EVENT6                               REG_P3_PUB_EVENT6             ; //0x15C
volatile pte_bus_REG_REG_P3_PUB_EVENT7                               REG_P3_PUB_EVENT7             ; //0x160
volatile uint32_t                                                    null_reg7                     ; //0x164
volatile uint32_t                                                    null_reg8                     ; //0x168
volatile uint32_t                                                    null_reg9                     ; //0x16C
volatile pte_bus_REG_REG_P4_TASK0                                    REG_P4_TASK0                  ; //0x170
volatile pte_bus_REG_REG_P4_TASK1                                    REG_P4_TASK1                  ; //0x174
volatile pte_bus_REG_REG_P4_TASK2                                    REG_P4_TASK2                  ; //0x178
volatile pte_bus_REG_REG_P4_TASK3                                    REG_P4_TASK3                  ; //0x17C
volatile pte_bus_REG_REG_P4_TASK4                                    REG_P4_TASK4                  ; //0x180
volatile pte_bus_REG_REG_P4_TASK5                                    REG_P4_TASK5                  ; //0x184
volatile pte_bus_REG_REG_P4_TASK6                                    REG_P4_TASK6                  ; //0x188
volatile pte_bus_REG_REG_P4_TASK7                                    REG_P4_TASK7                  ; //0x18C
volatile pte_bus_REG_REG_P4_TASK8                                    REG_P4_TASK8                  ; //0x190
volatile pte_bus_REG_REG_P4_TASK9                                    REG_P4_TASK9                  ; //0x194
volatile pte_bus_REG_REG_P4_TASK10                                   REG_P4_TASK10                 ; //0x198
volatile pte_bus_REG_REG_P4_TASK11                                   REG_P4_TASK11                 ; //0x19C
volatile pte_bus_REG_REG_P4_TASK12                                   REG_P4_TASK12                 ; //0x1A0
volatile pte_bus_REG_REG_P4_TASK13                                   REG_P4_TASK13                 ; //0x1A4
volatile pte_bus_REG_REG_P4_TASK14                                   REG_P4_TASK14                 ; //0x1A8
volatile pte_bus_REG_REG_P4_TASK15                                   REG_P4_TASK15                 ; //0x1AC
volatile pte_bus_REG_REG_P4_SUB_TASK0                                REG_P4_SUB_TASK0              ; //0x1B0
volatile pte_bus_REG_REG_P4_SUB_TASK1                                REG_P4_SUB_TASK1              ; //0x1B4
volatile pte_bus_REG_REG_P4_SUB_TASK2                                REG_P4_SUB_TASK2              ; //0x1B8
volatile pte_bus_REG_REG_P4_SUB_TASK3                                REG_P4_SUB_TASK3              ; //0x1BC
volatile pte_bus_REG_REG_P4_SUB_TASK4                                REG_P4_SUB_TASK4              ; //0x1C0
volatile pte_bus_REG_REG_P4_SUB_TASK5                                REG_P4_SUB_TASK5              ; //0x1C4
volatile pte_bus_REG_REG_P4_SUB_TASK6                                REG_P4_SUB_TASK6              ; //0x1C8
volatile pte_bus_REG_REG_P4_SUB_TASK7                                REG_P4_SUB_TASK7              ; //0x1CC
volatile pte_bus_REG_REG_P4_SUB_TASK8                                REG_P4_SUB_TASK8              ; //0x1D0
volatile pte_bus_REG_REG_P4_SUB_TASK9                                REG_P4_SUB_TASK9              ; //0x1D4
volatile pte_bus_REG_REG_P4_SUB_TASK10                               REG_P4_SUB_TASK10             ; //0x1D8
volatile pte_bus_REG_REG_P4_SUB_TASK11                               REG_P4_SUB_TASK11             ; //0x1DC
volatile pte_bus_REG_REG_P4_SUB_TASK12                               REG_P4_SUB_TASK12             ; //0x1E0
volatile pte_bus_REG_REG_P4_SUB_TASK13                               REG_P4_SUB_TASK13             ; //0x1E4
volatile pte_bus_REG_REG_P4_SUB_TASK14                               REG_P4_SUB_TASK14             ; //0x1E8
volatile pte_bus_REG_REG_P4_SUB_TASK15                               REG_P4_SUB_TASK15             ; //0x1EC
volatile pte_bus_REG_REG_P4_EVENT                                    REG_P4_EVENT                  ; //0x1F0
volatile pte_bus_REG_REG_P4_PUB_EVENT0                               REG_P4_PUB_EVENT0             ; //0x1F4
volatile pte_bus_REG_REG_P4_PUB_EVENT1                               REG_P4_PUB_EVENT1             ; //0x1F8
volatile pte_bus_REG_REG_P4_PUB_EVENT2                               REG_P4_PUB_EVENT2             ; //0x1FC
volatile pte_bus_REG_REG_P4_PUB_EVENT3                               REG_P4_PUB_EVENT3             ; //0x200
volatile pte_bus_REG_REG_P4_PUB_EVENT4                               REG_P4_PUB_EVENT4             ; //0x204
volatile pte_bus_REG_REG_P4_PUB_EVENT5                               REG_P4_PUB_EVENT5             ; //0x208
volatile pte_bus_REG_REG_P4_PUB_EVENT6                               REG_P4_PUB_EVENT6             ; //0x20C
volatile pte_bus_REG_REG_P4_PUB_EVENT7                               REG_P4_PUB_EVENT7             ; //0x210
volatile uint32_t                                                    null_reg10                    ; //0x214
volatile uint32_t                                                    null_reg11                    ; //0x218
volatile uint32_t                                                    null_reg12                    ; //0x21C
volatile pte_bus_REG_REG_P5_TASK0                                    REG_P5_TASK0                  ; //0x220
volatile pte_bus_REG_REG_P5_TASK1                                    REG_P5_TASK1                  ; //0x224
volatile pte_bus_REG_REG_P5_SUB_TASK0                                REG_P5_SUB_TASK0              ; //0x228
volatile pte_bus_REG_REG_P5_SUB_TASK1                                REG_P5_SUB_TASK1              ; //0x22C
volatile pte_bus_REG_REG_P5_EVENT                                    REG_P5_EVENT                  ; //0x230
volatile pte_bus_REG_REG_P5_PUB_EVENT0                               REG_P5_PUB_EVENT0             ; //0x234
volatile uint32_t                                                    null_reg13                    ; //0x238
volatile uint32_t                                                    null_reg14                    ; //0x23C
volatile pte_bus_REG_REG_P6_TASK0                                    REG_P6_TASK0                  ; //0x240
volatile pte_bus_REG_REG_P6_SUB_TASK0                                REG_P6_SUB_TASK0              ; //0x244
volatile pte_bus_REG_REG_P6_EVENT                                    REG_P6_EVENT                  ; //0x248
volatile pte_bus_REG_REG_P6_PUB_EVENT0                               REG_P6_PUB_EVENT0             ; //0x24C
volatile pte_bus_REG_REG_P7_TASK0                                    REG_P7_TASK0                  ; //0x250
volatile pte_bus_REG_REG_P7_TASK1                                    REG_P7_TASK1                  ; //0x254
volatile pte_bus_REG_REG_P7_TASK2                                    REG_P7_TASK2                  ; //0x258
volatile uint32_t                                                    null_reg15                    ; //0x25C
volatile pte_bus_REG_REG_P7_SUB_TASK0                                REG_P7_SUB_TASK0              ; //0x260
volatile pte_bus_REG_REG_P7_SUB_TASK1                                REG_P7_SUB_TASK1              ; //0x264
volatile pte_bus_REG_REG_P7_SUB_TASK2                                REG_P7_SUB_TASK2              ; //0x268
volatile uint32_t                                                    null_reg16                    ; //0x26C
volatile pte_bus_REG_REG_P7_EVENT                                    REG_P7_EVENT                  ; //0x270
volatile pte_bus_REG_REG_P7_PUB_EVENT0                               REG_P7_PUB_EVENT0             ; //0x274
volatile pte_bus_REG_REG_P7_PUB_EVENT1                               REG_P7_PUB_EVENT1             ; //0x278
volatile uint32_t                                                    null_reg17                    ; //0x27C
volatile pte_bus_REG_REG_P8_TASK0                                    REG_P8_TASK0                  ; //0x280
volatile pte_bus_REG_REG_P8_TASK1                                    REG_P8_TASK1                  ; //0x284
volatile pte_bus_REG_REG_P8_TASK2                                    REG_P8_TASK2                  ; //0x288
volatile pte_bus_REG_REG_P8_TASK3                                    REG_P8_TASK3                  ; //0x28C
volatile pte_bus_REG_REG_P8_SUB_TASK0                                REG_P8_SUB_TASK0              ; //0x290
volatile pte_bus_REG_REG_P8_SUB_TASK1                                REG_P8_SUB_TASK1              ; //0x294
volatile pte_bus_REG_REG_P8_SUB_TASK2                                REG_P8_SUB_TASK2              ; //0x298
volatile pte_bus_REG_REG_P8_SUB_TASK3                                REG_P8_SUB_TASK3              ; //0x29C
volatile pte_bus_REG_REG_P8_EVENT                                    REG_P8_EVENT                  ; //0x2A0
volatile pte_bus_REG_REG_P8_PUB_EVENT0                               REG_P8_PUB_EVENT0             ; //0x2A4
volatile pte_bus_REG_REG_P8_PUB_EVENT1                               REG_P8_PUB_EVENT1             ; //0x2A8
volatile uint32_t                                                    null_reg18                    ; //0x2AC
volatile pte_bus_REG_REG_P9_TASK0                                    REG_P9_TASK0                  ; //0x2B0
volatile pte_bus_REG_REG_P9_TASK1                                    REG_P9_TASK1                  ; //0x2B4
volatile pte_bus_REG_REG_P9_TASK2                                    REG_P9_TASK2                  ; //0x2B8
volatile pte_bus_REG_REG_P9_TASK3                                    REG_P9_TASK3                  ; //0x2BC
volatile pte_bus_REG_REG_P9_SUB_TASK0                                REG_P9_SUB_TASK0              ; //0x2C0
volatile pte_bus_REG_REG_P9_SUB_TASK1                                REG_P9_SUB_TASK1              ; //0x2C4
volatile pte_bus_REG_REG_P9_SUB_TASK2                                REG_P9_SUB_TASK2              ; //0x2C8
volatile pte_bus_REG_REG_P9_SUB_TASK3                                REG_P9_SUB_TASK3              ; //0x2CC
volatile pte_bus_REG_REG_P9_EVENT                                    REG_P9_EVENT                  ; //0x2D0
volatile pte_bus_REG_REG_P9_PUB_EVENT0                               REG_P9_PUB_EVENT0             ; //0x2D4
volatile pte_bus_REG_REG_P9_PUB_EVENT1                               REG_P9_PUB_EVENT1             ; //0x2D8
volatile uint32_t                                                    null_reg19                    ; //0x2DC
volatile pte_bus_REG_REG_P10_TASK0                                   REG_P10_TASK0                 ; //0x2E0
volatile pte_bus_REG_REG_P10_TASK1                                   REG_P10_TASK1                 ; //0x2E4
volatile pte_bus_REG_REG_P10_SUB_TASK0                               REG_P10_SUB_TASK0             ; //0x2E8
volatile pte_bus_REG_REG_P10_SUB_TASK1                               REG_P10_SUB_TASK1             ; //0x2EC
volatile pte_bus_REG_REG_P10_EVENT                                   REG_P10_EVENT                 ; //0x2F0
volatile pte_bus_REG_REG_P10_PUB_EVENT0                              REG_P10_PUB_EVENT0            ; //0x2F4
volatile uint32_t                                                    null_reg20                    ; //0x2F8
volatile uint32_t                                                    null_reg21                    ; //0x2FC
volatile pte_bus_REG_REG_P11_TASK0                                   REG_P11_TASK0                 ; //0x300
volatile pte_bus_REG_REG_P11_TASK1                                   REG_P11_TASK1                 ; //0x304
volatile pte_bus_REG_REG_P11_TASK2                                   REG_P11_TASK2                 ; //0x308
volatile pte_bus_REG_REG_P11_TASK3                                   REG_P11_TASK3                 ; //0x30C
volatile pte_bus_REG_REG_P11_TASK4                                   REG_P11_TASK4                 ; //0x310
volatile pte_bus_REG_REG_P11_TASK5                                   REG_P11_TASK5                 ; //0x314
volatile pte_bus_REG_REG_P11_TASK6                                   REG_P11_TASK6                 ; //0x318
volatile pte_bus_REG_REG_P11_TASK7                                   REG_P11_TASK7                 ; //0x31C
volatile pte_bus_REG_REG_P11_TASK8                                   REG_P11_TASK8                 ; //0x320
volatile pte_bus_REG_REG_P11_TASK9                                   REG_P11_TASK9                 ; //0x324
volatile pte_bus_REG_REG_P11_TASK10                                  REG_P11_TASK10                ; //0x328
volatile pte_bus_REG_REG_P11_TASK11                                  REG_P11_TASK11                ; //0x32C
volatile pte_bus_REG_REG_P11_TASK12                                  REG_P11_TASK12                ; //0x330
volatile pte_bus_REG_REG_P11_TASK13                                  REG_P11_TASK13                ; //0x334
volatile pte_bus_REG_REG_P11_TASK14                                  REG_P11_TASK14                ; //0x338
volatile pte_bus_REG_REG_P11_TASK15                                  REG_P11_TASK15                ; //0x33C
volatile pte_bus_REG_REG_P11_TASK16                                  REG_P11_TASK16                ; //0x340
volatile pte_bus_REG_REG_P11_TASK17                                  REG_P11_TASK17                ; //0x344
volatile pte_bus_REG_REG_P11_TASK18                                  REG_P11_TASK18                ; //0x348
volatile pte_bus_REG_REG_P11_TASK19                                  REG_P11_TASK19                ; //0x34C
volatile pte_bus_REG_REG_P11_TASK20                                  REG_P11_TASK20                ; //0x350
volatile uint32_t                                                    null_reg22                    ; //0x354
volatile uint32_t                                                    null_reg23                    ; //0x358
volatile uint32_t                                                    null_reg24                    ; //0x35C
volatile pte_bus_REG_REG_P11_SUB_TASK0                               REG_P11_SUB_TASK0             ; //0x360
volatile pte_bus_REG_REG_P11_SUB_TASK1                               REG_P11_SUB_TASK1             ; //0x364
volatile pte_bus_REG_REG_P11_SUB_TASK2                               REG_P11_SUB_TASK2             ; //0x368
volatile pte_bus_REG_REG_P11_SUB_TASK3                               REG_P11_SUB_TASK3             ; //0x36C
volatile pte_bus_REG_REG_P11_SUB_TASK4                               REG_P11_SUB_TASK4             ; //0x370
volatile pte_bus_REG_REG_P11_SUB_TASK5                               REG_P11_SUB_TASK5             ; //0x374
volatile pte_bus_REG_REG_P11_SUB_TASK6                               REG_P11_SUB_TASK6             ; //0x378
volatile pte_bus_REG_REG_P11_SUB_TASK7                               REG_P11_SUB_TASK7             ; //0x37C
volatile pte_bus_REG_REG_P11_SUB_TASK8                               REG_P11_SUB_TASK8             ; //0x380
volatile pte_bus_REG_REG_P11_SUB_TASK9                               REG_P11_SUB_TASK9             ; //0x384
volatile pte_bus_REG_REG_P11_SUB_TASK10                              REG_P11_SUB_TASK10            ; //0x388
volatile pte_bus_REG_REG_P11_SUB_TASK11                              REG_P11_SUB_TASK11            ; //0x38C
volatile pte_bus_REG_REG_P11_SUB_TASK12                              REG_P11_SUB_TASK12            ; //0x390
volatile pte_bus_REG_REG_P11_SUB_TASK13                              REG_P11_SUB_TASK13            ; //0x394
volatile pte_bus_REG_REG_P11_SUB_TASK14                              REG_P11_SUB_TASK14            ; //0x398
volatile pte_bus_REG_REG_P11_SUB_TASK15                              REG_P11_SUB_TASK15            ; //0x39C
volatile pte_bus_REG_REG_P11_SUB_TASK16                              REG_P11_SUB_TASK16            ; //0x3A0
volatile pte_bus_REG_REG_P11_SUB_TASK17                              REG_P11_SUB_TASK17            ; //0x3A4
volatile pte_bus_REG_REG_P11_SUB_TASK18                              REG_P11_SUB_TASK18            ; //0x3A8
volatile pte_bus_REG_REG_P11_SUB_TASK19                              REG_P11_SUB_TASK19            ; //0x3AC
volatile pte_bus_REG_REG_P11_SUB_TASK20                              REG_P11_SUB_TASK20            ; //0x3B0
volatile uint32_t                                                    null_reg25                    ; //0x3B4
volatile uint32_t                                                    null_reg26                    ; //0x3B8
volatile uint32_t                                                    null_reg27                    ; //0x3BC
volatile pte_bus_REG_REG_P11_EVENT                                   REG_P11_EVENT                 ; //0x3C0
volatile pte_bus_REG_REG_P11_PUB_EVENT0                              REG_P11_PUB_EVENT0            ; //0x3C4
volatile pte_bus_REG_REG_P11_PUB_EVENT1                              REG_P11_PUB_EVENT1            ; //0x3C8
volatile pte_bus_REG_REG_P11_PUB_EVENT2                              REG_P11_PUB_EVENT2            ; //0x3CC
volatile pte_bus_REG_REG_P11_PUB_EVENT3                              REG_P11_PUB_EVENT3            ; //0x3D0
volatile pte_bus_REG_REG_P11_PUB_EVENT4                              REG_P11_PUB_EVENT4            ; //0x3D4
volatile pte_bus_REG_REG_P11_PUB_EVENT5                              REG_P11_PUB_EVENT5            ; //0x3D8
volatile pte_bus_REG_REG_P11_PUB_EVENT6                              REG_P11_PUB_EVENT6            ; //0x3DC
volatile pte_bus_REG_REG_P11_PUB_EVENT7                              REG_P11_PUB_EVENT7            ; //0x3E0
volatile pte_bus_REG_REG_P11_PUB_EVENT8                              REG_P11_PUB_EVENT8            ; //0x3E4
volatile uint32_t                                                    null_reg28                    ; //0x3E8
volatile uint32_t                                                    null_reg29                    ; //0x3EC
volatile pte_bus_REG_REG_P12_TASK0                                   REG_P12_TASK0                 ; //0x3F0
volatile pte_bus_REG_REG_P12_TASK1                                   REG_P12_TASK1                 ; //0x3F4
volatile pte_bus_REG_REG_P12_TASK2                                   REG_P12_TASK2                 ; //0x3F8
volatile pte_bus_REG_REG_P12_TASK3                                   REG_P12_TASK3                 ; //0x3FC
volatile pte_bus_REG_REG_P12_TASK4                                   REG_P12_TASK4                 ; //0x400
volatile pte_bus_REG_REG_P12_TASK5                                   REG_P12_TASK5                 ; //0x404
volatile pte_bus_REG_REG_P12_TASK6                                   REG_P12_TASK6                 ; //0x408
volatile pte_bus_REG_REG_P12_TASK7                                   REG_P12_TASK7                 ; //0x40C
volatile pte_bus_REG_REG_P12_TASK8                                   REG_P12_TASK8                 ; //0x410
volatile pte_bus_REG_REG_P12_TASK9                                   REG_P12_TASK9                 ; //0x414
volatile pte_bus_REG_REG_P12_TASK10                                  REG_P12_TASK10                ; //0x418
volatile pte_bus_REG_REG_P12_TASK11                                  REG_P12_TASK11                ; //0x41C
volatile pte_bus_REG_REG_P12_TASK12                                  REG_P12_TASK12                ; //0x420
volatile pte_bus_REG_REG_P12_TASK13                                  REG_P12_TASK13                ; //0x424
volatile pte_bus_REG_REG_P12_TASK14                                  REG_P12_TASK14                ; //0x428
volatile pte_bus_REG_REG_P12_TASK15                                  REG_P12_TASK15                ; //0x42C
volatile pte_bus_REG_REG_P12_SUB_TASK0                               REG_P12_SUB_TASK0             ; //0x430
volatile pte_bus_REG_REG_P12_SUB_TASK1                               REG_P12_SUB_TASK1             ; //0x434
volatile pte_bus_REG_REG_P12_SUB_TASK2                               REG_P12_SUB_TASK2             ; //0x438
volatile pte_bus_REG_REG_P12_SUB_TASK3                               REG_P12_SUB_TASK3             ; //0x43C
volatile pte_bus_REG_REG_P12_SUB_TASK4                               REG_P12_SUB_TASK4             ; //0x440
volatile pte_bus_REG_REG_P12_SUB_TASK5                               REG_P12_SUB_TASK5             ; //0x444
volatile pte_bus_REG_REG_P12_SUB_TASK6                               REG_P12_SUB_TASK6             ; //0x448
volatile pte_bus_REG_REG_P12_SUB_TASK7                               REG_P12_SUB_TASK7             ; //0x44C
volatile pte_bus_REG_REG_P12_SUB_TASK8                               REG_P12_SUB_TASK8             ; //0x450
volatile pte_bus_REG_REG_P12_SUB_TASK9                               REG_P12_SUB_TASK9             ; //0x454
volatile pte_bus_REG_REG_P12_SUB_TASK10                              REG_P12_SUB_TASK10            ; //0x458
volatile pte_bus_REG_REG_P12_SUB_TASK11                              REG_P12_SUB_TASK11            ; //0x45C
volatile pte_bus_REG_REG_P12_SUB_TASK12                              REG_P12_SUB_TASK12            ; //0x460
volatile pte_bus_REG_REG_P12_SUB_TASK13                              REG_P12_SUB_TASK13            ; //0x464
volatile pte_bus_REG_REG_P12_SUB_TASK14                              REG_P12_SUB_TASK14            ; //0x468
volatile pte_bus_REG_REG_P12_SUB_TASK15                              REG_P12_SUB_TASK15            ; //0x46C
volatile pte_bus_REG_REG_P12_EVENT                                   REG_P12_EVENT                 ; //0x470
volatile pte_bus_REG_REG_P12_PUB_EVENT0                              REG_P12_PUB_EVENT0            ; //0x474
volatile pte_bus_REG_REG_P12_PUB_EVENT1                              REG_P12_PUB_EVENT1            ; //0x478
volatile pte_bus_REG_REG_P12_PUB_EVENT2                              REG_P12_PUB_EVENT2            ; //0x47C
volatile pte_bus_REG_REG_P12_PUB_EVENT3                              REG_P12_PUB_EVENT3            ; //0x480
volatile pte_bus_REG_REG_P12_PUB_EVENT4                              REG_P12_PUB_EVENT4            ; //0x484
volatile pte_bus_REG_REG_P12_PUB_EVENT5                              REG_P12_PUB_EVENT5            ; //0x488
volatile pte_bus_REG_REG_P12_PUB_EVENT6                              REG_P12_PUB_EVENT6            ; //0x48C
volatile pte_bus_REG_REG_P12_PUB_EVENT7                              REG_P12_PUB_EVENT7            ; //0x490
volatile uint32_t                                                    null_reg30                    ; //0x494
volatile uint32_t                                                    null_reg31                    ; //0x498
volatile uint32_t                                                    null_reg32                    ; //0x49C
volatile pte_bus_REG_REG_P13_TASK0                                   REG_P13_TASK0                 ; //0x4A0
volatile pte_bus_REG_REG_P13_TASK1                                   REG_P13_TASK1                 ; //0x4A4
volatile pte_bus_REG_REG_P13_TASK2                                   REG_P13_TASK2                 ; //0x4A8
volatile pte_bus_REG_REG_P13_TASK3                                   REG_P13_TASK3                 ; //0x4AC
volatile pte_bus_REG_REG_P13_SUB_TASK0                               REG_P13_SUB_TASK0             ; //0x4B0
volatile pte_bus_REG_REG_P13_SUB_TASK1                               REG_P13_SUB_TASK1             ; //0x4B4
volatile pte_bus_REG_REG_P13_SUB_TASK2                               REG_P13_SUB_TASK2             ; //0x4B8
volatile pte_bus_REG_REG_P13_SUB_TASK3                               REG_P13_SUB_TASK3             ; //0x4BC
volatile pte_bus_REG_REG_P14_TASK0                                   REG_P14_TASK0                 ; //0x4C0
volatile pte_bus_REG_REG_P14_SUB_TASK0                               REG_P14_SUB_TASK0             ; //0x4C4
volatile pte_bus_REG_REG_P14_TASK1                                   REG_P14_TASK1                 ; //0x4C8
volatile pte_bus_REG_REG_P14_SUB_TASK1                               REG_P14_SUB_TASK1             ; //0x4CC
volatile uint32_t                                                    null_reg33                    ; //0x4D0
volatile uint32_t                                                    null_reg34                    ; //0x4D4
volatile uint32_t                                                    null_reg35                    ; //0x4D8
volatile uint32_t                                                    null_reg36                    ; //0x4DC
volatile uint32_t                                                    null_reg37                    ; //0x4E0
volatile uint32_t                                                    null_reg38                    ; //0x4E4
volatile uint32_t                                                    null_reg39                    ; //0x4E8
volatile uint32_t                                                    null_reg40                    ; //0x4EC
volatile pte_bus_REG_REG_P14_EVENT                                   REG_P14_EVENT                 ; //0x4F0
volatile pte_bus_REG_REG_P14_PUB_EVENT0                              REG_P14_PUB_EVENT0            ; //0x4F4
}pte_bus_REG_H;

#endif //pte_bus_REG__H
