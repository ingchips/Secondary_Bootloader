#ifndef INGVAL__H
#define INGVAL__H

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

typedef unsigned char       uint8_t;
typedef unsigned short      uint16_t;
typedef unsigned int        uint32_t;
typedef unsigned long long  uint64_t;

//write & read
#define w32(a,b) *(volatile uint32_t*)(a) = (uint32_t)(b);
#define w16(a,b) *(volatile uint16_t*)(a) = (uint16_t)(b);
#define w8(a,b)  *(volatile uint8_t* )(a) = (uint8_t )(b);
#define r32(a)   *(volatile uint32_t*)(a)
#define r16(a)   *(volatile uint16_t*)(a)
#define r8(a)    *(volatile uint8_t*)(a)

//size
#define INGSIMD_BYTE_16   ((uint32_t)0x10)
#define INGSIMD_BYTE_32   ((uint32_t)0x20)
#define INGSIMD_BYTE_64   ((uint32_t)0x400)
#define INGSIMD_BYTE_128  ((uint32_t)0x800)
#define INGSIMD_BYTE_256  ((uint32_t)0x100)
#define INGSIMD_BYTE_512  ((uint32_t)0x200)
#define INGSIMD_BYTE_1K   ((uint32_t)0x400)
#define INGSIMD_BYTE_2K   ((uint32_t)0x800)
#define INGSIMD_BYTE_4K   ((uint32_t)0x1000)
#define INGSIMD_BYTE_8K   ((uint32_t)0x2000)
#define INGSIMD_BYTE_16K  ((uint32_t)0x4000)
#define INGSIMD_BYTE_32K  ((uint32_t)0x8000)
#define INGSIMD_BYTE_48K  ((uint32_t)0xc000)
#define INGSIMD_BYTE_64K  ((uint32_t)0x10000)
#define INGSIMD_BYTE_128K ((uint32_t)0x20000)
#define INGSIMD_BYTE_256K ((uint32_t)0x40000)
#define INGSIMD_BYTE_512K ((uint32_t)0x80000)
#define INGSIMD_BYTE_1M   ((uint32_t)0x100000)
#define INGSIMD_BYTE_2M   ((uint32_t)0x200000)
#define INGSIMD_BYTE_4M   ((uint32_t)0x400000)
#define INGSIMD_BYTE_8M   ((uint32_t)0x800000)
#define INGSIMD_BYTE_16M  ((uint32_t)0x1000000)


#endif
