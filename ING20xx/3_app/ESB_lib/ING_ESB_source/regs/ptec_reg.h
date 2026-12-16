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
// File         : ptec_reg.h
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
#ifndef PTEC_REG__H
#define PTEC_REG__H

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg0_en                    : 1 ;
        volatile uint32_t unused0                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG0_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg1_en                    : 1 ;
        volatile uint32_t unused1                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG1_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg2_en                    : 1 ;
        volatile uint32_t unused2                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG2_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg3_en                    : 1 ;
        volatile uint32_t unused3                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG3_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg0_dis                   : 1 ;
        volatile uint32_t unused4                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG0_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg1_dis                   : 1 ;
        volatile uint32_t unused5                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG1_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg2_dis                   : 1 ;
        volatile uint32_t unused6                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG2_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t tasks_chg3_dis                   : 1 ;
        volatile uint32_t unused7                          : 31;
    }f;
}ptec_REG_REG_TASKS_CHG3_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg0_chidx             : 8 ;
        volatile uint32_t unused8                          : 23;
        volatile uint32_t sub_tasks_chg0_en                : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG0_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg1_chidx             : 8 ;
        volatile uint32_t unused9                          : 23;
        volatile uint32_t sub_tasks_chg1_en                : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG1_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg2_chidx             : 8 ;
        volatile uint32_t unused10                         : 23;
        volatile uint32_t sub_tasks_chg2_en                : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG2_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg3_chidx             : 8 ;
        volatile uint32_t unused11                         : 23;
        volatile uint32_t sub_tasks_chg3_en                : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG3_EN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg0_dis_chidx         : 8 ;
        volatile uint32_t unused12                         : 23;
        volatile uint32_t sub_tasks_chg0_dis               : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG0_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg1_dis_chidx         : 8 ;
        volatile uint32_t unused13                         : 23;
        volatile uint32_t sub_tasks_chg1_dis               : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG1_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg2_dis_chidx         : 8 ;
        volatile uint32_t unused14                         : 23;
        volatile uint32_t sub_tasks_chg2_dis               : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG2_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t sub_tasks_chg3_dis_chidx         : 8 ;
        volatile uint32_t unused15                         : 23;
        volatile uint32_t sub_tasks_chg3_dis               : 1 ;
    }f;
}ptec_REG_REG_SUB_TASKS_CHG3_DIS;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t chen                             : 16;
        volatile uint32_t unused16                         : 16;
    }f;
}ptec_REG_REG_CHEN;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t chen_set                         : 16;
        volatile uint32_t unused17                         : 16;
    }f;
}ptec_REG_REG_CHEN_set;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t chen_clr                         : 16;
        volatile uint32_t unused18                         : 16;
    }f;
}ptec_REG_REG_CHEN_clr;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t chg0_map                         : 16;
        volatile uint32_t unused19                         : 16;
    }f;
}ptec_REG_REG_CHG0_MAP;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t chg1_map                         : 16;
        volatile uint32_t unused20                         : 16;
    }f;
}ptec_REG_REG_CHG1_MAP;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t chg2_map                         : 16;
        volatile uint32_t unused21                         : 16;
    }f;
}ptec_REG_REG_CHG2_MAP;

typedef union
{
    volatile uint32_t r;
    struct
    {
        volatile uint32_t chg3_map                         : 16;
        volatile uint32_t unused22                         : 16;
    }f;
}ptec_REG_REG_CHG3_MAP;

typedef struct
{
volatile ptec_REG_REG_TASKS_CHG0_EN                                  REG_TASKS_CHG0_EN             ; //0x0
volatile ptec_REG_REG_TASKS_CHG1_EN                                  REG_TASKS_CHG1_EN             ; //0x4
volatile ptec_REG_REG_TASKS_CHG2_EN                                  REG_TASKS_CHG2_EN             ; //0x8
volatile ptec_REG_REG_TASKS_CHG3_EN                                  REG_TASKS_CHG3_EN             ; //0xC
volatile ptec_REG_REG_TASKS_CHG0_DIS                                 REG_TASKS_CHG0_DIS            ; //0x10
volatile ptec_REG_REG_TASKS_CHG1_DIS                                 REG_TASKS_CHG1_DIS            ; //0x14
volatile ptec_REG_REG_TASKS_CHG2_DIS                                 REG_TASKS_CHG2_DIS            ; //0x18
volatile ptec_REG_REG_TASKS_CHG3_DIS                                 REG_TASKS_CHG3_DIS            ; //0x1C
volatile ptec_REG_REG_SUB_TASKS_CHG0_EN                              REG_SUB_TASKS_CHG0_EN         ; //0x20
volatile ptec_REG_REG_SUB_TASKS_CHG1_EN                              REG_SUB_TASKS_CHG1_EN         ; //0x24
volatile ptec_REG_REG_SUB_TASKS_CHG2_EN                              REG_SUB_TASKS_CHG2_EN         ; //0x28
volatile ptec_REG_REG_SUB_TASKS_CHG3_EN                              REG_SUB_TASKS_CHG3_EN         ; //0x2C
volatile ptec_REG_REG_SUB_TASKS_CHG0_DIS                             REG_SUB_TASKS_CHG0_DIS        ; //0x30
volatile ptec_REG_REG_SUB_TASKS_CHG1_DIS                             REG_SUB_TASKS_CHG1_DIS        ; //0x34
volatile ptec_REG_REG_SUB_TASKS_CHG2_DIS                             REG_SUB_TASKS_CHG2_DIS        ; //0x38
volatile ptec_REG_REG_SUB_TASKS_CHG3_DIS                             REG_SUB_TASKS_CHG3_DIS        ; //0x3C
volatile uint32_t                                                    null_reg0                     ; //0x40
volatile uint32_t                                                    null_reg1                     ; //0x44
volatile uint32_t                                                    null_reg2                     ; //0x48
volatile uint32_t                                                    null_reg3                     ; //0x4C
volatile uint32_t                                                    null_reg4                     ; //0x50
volatile uint32_t                                                    null_reg5                     ; //0x54
volatile uint32_t                                                    null_reg6                     ; //0x58
volatile uint32_t                                                    null_reg7                     ; //0x5C
volatile uint32_t                                                    null_reg8                     ; //0x60
volatile uint32_t                                                    null_reg9                     ; //0x64
volatile uint32_t                                                    null_reg10                    ; //0x68
volatile uint32_t                                                    null_reg11                    ; //0x6C
volatile uint32_t                                                    null_reg12                    ; //0x70
volatile uint32_t                                                    null_reg13                    ; //0x74
volatile uint32_t                                                    null_reg14                    ; //0x78
volatile uint32_t                                                    null_reg15                    ; //0x7C
volatile uint32_t                                                    null_reg16                    ; //0x80
volatile uint32_t                                                    null_reg17                    ; //0x84
volatile uint32_t                                                    null_reg18                    ; //0x88
volatile uint32_t                                                    null_reg19                    ; //0x8C
volatile uint32_t                                                    null_reg20                    ; //0x90
volatile uint32_t                                                    null_reg21                    ; //0x94
volatile uint32_t                                                    null_reg22                    ; //0x98
volatile uint32_t                                                    null_reg23                    ; //0x9C
volatile uint32_t                                                    null_reg24                    ; //0xA0
volatile uint32_t                                                    null_reg25                    ; //0xA4
volatile uint32_t                                                    null_reg26                    ; //0xA8
volatile uint32_t                                                    null_reg27                    ; //0xAC
volatile uint32_t                                                    null_reg28                    ; //0xB0
volatile uint32_t                                                    null_reg29                    ; //0xB4
volatile uint32_t                                                    null_reg30                    ; //0xB8
volatile uint32_t                                                    null_reg31                    ; //0xBC
volatile uint32_t                                                    null_reg32                    ; //0xC0
volatile uint32_t                                                    null_reg33                    ; //0xC4
volatile uint32_t                                                    null_reg34                    ; //0xC8
volatile uint32_t                                                    null_reg35                    ; //0xCC
volatile uint32_t                                                    null_reg36                    ; //0xD0
volatile uint32_t                                                    null_reg37                    ; //0xD4
volatile uint32_t                                                    null_reg38                    ; //0xD8
volatile uint32_t                                                    null_reg39                    ; //0xDC
volatile uint32_t                                                    null_reg40                    ; //0xE0
volatile uint32_t                                                    null_reg41                    ; //0xE4
volatile uint32_t                                                    null_reg42                    ; //0xE8
volatile uint32_t                                                    null_reg43                    ; //0xEC
volatile uint32_t                                                    null_reg44                    ; //0xF0
volatile uint32_t                                                    null_reg45                    ; //0xF4
volatile uint32_t                                                    null_reg46                    ; //0xF8
volatile uint32_t                                                    null_reg47                    ; //0xFC
volatile ptec_REG_REG_CHEN                                           REG_CHEN                      ; //0x100
volatile ptec_REG_REG_CHEN_set                                       REG_CHEN_set                  ; //0x104
volatile ptec_REG_REG_CHEN_clr                                       REG_CHEN_clr                  ; //0x108
volatile uint32_t                                                    null_reg48                    ; //0x10C
volatile uint32_t                                                    null_reg49                    ; //0x110
volatile uint32_t                                                    null_reg50                    ; //0x114
volatile uint32_t                                                    null_reg51                    ; //0x118
volatile uint32_t                                                    null_reg52                    ; //0x11C
volatile uint32_t                                                    null_reg53                    ; //0x120
volatile uint32_t                                                    null_reg54                    ; //0x124
volatile uint32_t                                                    null_reg55                    ; //0x128
volatile uint32_t                                                    null_reg56                    ; //0x12C
volatile uint32_t                                                    null_reg57                    ; //0x130
volatile uint32_t                                                    null_reg58                    ; //0x134
volatile uint32_t                                                    null_reg59                    ; //0x138
volatile uint32_t                                                    null_reg60                    ; //0x13C
volatile uint32_t                                                    null_reg61                    ; //0x140
volatile uint32_t                                                    null_reg62                    ; //0x144
volatile uint32_t                                                    null_reg63                    ; //0x148
volatile uint32_t                                                    null_reg64                    ; //0x14C
volatile uint32_t                                                    null_reg65                    ; //0x150
volatile uint32_t                                                    null_reg66                    ; //0x154
volatile uint32_t                                                    null_reg67                    ; //0x158
volatile uint32_t                                                    null_reg68                    ; //0x15C
volatile uint32_t                                                    null_reg69                    ; //0x160
volatile uint32_t                                                    null_reg70                    ; //0x164
volatile uint32_t                                                    null_reg71                    ; //0x168
volatile uint32_t                                                    null_reg72                    ; //0x16C
volatile uint32_t                                                    null_reg73                    ; //0x170
volatile uint32_t                                                    null_reg74                    ; //0x174
volatile uint32_t                                                    null_reg75                    ; //0x178
volatile uint32_t                                                    null_reg76                    ; //0x17C
volatile uint32_t                                                    null_reg77                    ; //0x180
volatile uint32_t                                                    null_reg78                    ; //0x184
volatile uint32_t                                                    null_reg79                    ; //0x188
volatile uint32_t                                                    null_reg80                    ; //0x18C
volatile uint32_t                                                    null_reg81                    ; //0x190
volatile uint32_t                                                    null_reg82                    ; //0x194
volatile uint32_t                                                    null_reg83                    ; //0x198
volatile uint32_t                                                    null_reg84                    ; //0x19C
volatile uint32_t                                                    null_reg85                    ; //0x1A0
volatile uint32_t                                                    null_reg86                    ; //0x1A4
volatile uint32_t                                                    null_reg87                    ; //0x1A8
volatile uint32_t                                                    null_reg88                    ; //0x1AC
volatile uint32_t                                                    null_reg89                    ; //0x1B0
volatile uint32_t                                                    null_reg90                    ; //0x1B4
volatile uint32_t                                                    null_reg91                    ; //0x1B8
volatile uint32_t                                                    null_reg92                    ; //0x1BC
volatile uint32_t                                                    null_reg93                    ; //0x1C0
volatile uint32_t                                                    null_reg94                    ; //0x1C4
volatile uint32_t                                                    null_reg95                    ; //0x1C8
volatile uint32_t                                                    null_reg96                    ; //0x1CC
volatile uint32_t                                                    null_reg97                    ; //0x1D0
volatile uint32_t                                                    null_reg98                    ; //0x1D4
volatile uint32_t                                                    null_reg99                    ; //0x1D8
volatile uint32_t                                                    null_reg100                   ; //0x1DC
volatile uint32_t                                                    null_reg101                   ; //0x1E0
volatile uint32_t                                                    null_reg102                   ; //0x1E4
volatile uint32_t                                                    null_reg103                   ; //0x1E8
volatile uint32_t                                                    null_reg104                   ; //0x1EC
volatile uint32_t                                                    null_reg105                   ; //0x1F0
volatile uint32_t                                                    null_reg106                   ; //0x1F4
volatile uint32_t                                                    null_reg107                   ; //0x1F8
volatile uint32_t                                                    null_reg108                   ; //0x1FC
volatile ptec_REG_REG_CHG0_MAP                                       REG_CHG0_MAP                  ; //0x200
volatile ptec_REG_REG_CHG1_MAP                                       REG_CHG1_MAP                  ; //0x204
volatile ptec_REG_REG_CHG2_MAP                                       REG_CHG2_MAP                  ; //0x208
volatile ptec_REG_REG_CHG3_MAP                                       REG_CHG3_MAP                  ; //0x20C
}ptec_REG_H;

#endif //ptec_REG__H
