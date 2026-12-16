#ifndef INGVAL_SOC__H
#define INGVAL_SOC__H

#include "ingval.h"

/******************************************************************************/
/*                               CPU                                          */
/******************************************************************************/
#include "cm3.h"

/******************************************************************************/
/*                              REGS H                                        */
/******************************************************************************/
#include "sys_ctrl_reg.h"
#include "wdt_reg.h"
#include "timer_reg.h"
#include "pwm_reg.h"
#include "io_mux_ctrl_reg.h"
#include "trng_reg.h"
#include "qdec_reg.h"
#include "key_scanner_reg.h"
#include "dma_reg.h"
#include "apbspi_reg.h"
#include "sadc_reg.h"
#include "i2s_reg.h"
#include "uart_reg.h"
#include "i2c_reg.h"
#include "gpio0_reg.h"
#include "gpio1_reg.h"
#include "pte_bus_reg.h"
#include "ptec_reg.h"
#include "ingasdm_reg.h"

#include "aon2_ctrl_reg.h"
#include "aon1_ctrl_reg.h"
#include "lle_top_reg.h"
#include "cache_ctrl_reg.h"
#include "flash_spi_ctrl_reg.h"
#include "qspi_reg.h"


/******************************************************************************/
/*                            Memory Map                                      */
/******************************************************************************/
//AHB
#define INGSIMD_A_ROM_BASE            ((uint32_t)0x00000000)
#define INGSIMD_A_FLASH_BASE          ((uint32_t)0x02000000)
#define INGSIMD_A_QSPI_MEM_BASE       ((uint32_t)0x04000000)
#define INGSIMD_A_SYS_MEM_BASE        ((uint32_t)0x20000000)
#define INGSIMD_A_SYS_APB_BASE        ((uint32_t)0x40000000)
#define INGSIMD_A_AON_APB_BASE        ((uint32_t)0x40100000)
#define INGSIMD_A_LLE_SUBSYS_BASE     ((uint32_t)0x40110000)
#define INGSIMD_A_AHBAES_BASE         ((uint32_t)0x40130000)
#define INGSIMD_A_CACHE_CTRL_BASE     ((uint32_t)0x40140000)
#define INGSIMD_A_FLASH_SPI_CTRL_BASE ((uint32_t)0x40150000)
#define INGSIMD_A_QSPI_BASE           ((uint32_t)0x40160000)
#define INGSIMD_A_USBC_BASE           ((uint32_t)0x40180000)

//SYS APB
#define INGSIMD_A_SYS_CTRL_BASE      (INGSIMD_A_SYS_APB_BASE + 0x0000 )
#define INGSIMD_A_WDT_BASE           (INGSIMD_A_SYS_APB_BASE + 0x1000 )
#define INGSIMD_A_TIMER0_BASE        (INGSIMD_A_SYS_APB_BASE + 0x2000 )
#define INGSIMD_A_TIMER1_BASE        (INGSIMD_A_SYS_APB_BASE + 0x3000 )
#define INGSIMD_A_PWM_BASE           (INGSIMD_A_SYS_APB_BASE + 0x5000 )
#define INGSIMD_A_IO_MUX_CTRL_BASE   (INGSIMD_A_SYS_APB_BASE + 0x6000 )
#define INGSIMD_A_TRNG_BASE          (INGSIMD_A_SYS_APB_BASE + 0x7000 )
#define INGSIMD_A_QDEC_BASE          (INGSIMD_A_SYS_APB_BASE + 0x9000 )
#define INGSIMD_A_KEY_SCANNER_BASE   (INGSIMD_A_SYS_APB_BASE + 0xA000 )
#define INGSIMD_A_DMA_BASE           (INGSIMD_A_SYS_APB_BASE + 0xC000 )
#define INGSIMD_A_APBSPI_BASE        (INGSIMD_A_SYS_APB_BASE + 0xE000 )
#define INGSIMD_A_SADC_BASE          (INGSIMD_A_SYS_APB_BASE + 0xF000 )
#define INGSIMD_A_I2S_BASE           (INGSIMD_A_SYS_APB_BASE + 0x10000)
#define INGSIMD_A_UART0_BASE         (INGSIMD_A_SYS_APB_BASE + 0x11000)
#define INGSIMD_A_UART1_BASE         (INGSIMD_A_SYS_APB_BASE + 0x12000)
#define INGSIMD_A_I2C0_BASE          (INGSIMD_A_SYS_APB_BASE + 0x13000)
#define INGSIMD_A_GPIO0_BASE         (INGSIMD_A_SYS_APB_BASE + 0x15000)
#define INGSIMD_A_GPIO1_BASE         (INGSIMD_A_SYS_APB_BASE + 0x16000)
#define INGSIMD_A_PTE_BUS_BASE       (INGSIMD_A_SYS_APB_BASE + 0x18000)
#define INGSIMD_A_PTEC_BASE          (INGSIMD_A_SYS_APB_BASE + 0x19000)
#define INGSIMD_A_INGASDM_BASE       (INGSIMD_A_SYS_APB_BASE + 0x1A000)
#define INGSIMD_A_TIMER2_BASE        (INGSIMD_A_SYS_APB_BASE + 0x1C000)
#define INGSIMD_A_TIMER3_BASE        (INGSIMD_A_SYS_APB_BASE + 0x1C010)

//AON APB
#define INGSIMD_A_AON2_CTRL_BASE   (INGSIMD_A_AON_APB_BASE + 0x0000 )
#define INGSIMD_A_AON1_CTRL_BASE   (INGSIMD_A_AON_APB_BASE + 0x2000 )

//LLE SUBSYS
#define INGSIMD_A_LLE_REG_BASE   (INGSIMD_A_LLE_SUBSYS_BASE + 0x0000 )
#define INGSIMD_A_LLE_MEM_BASE   (INGSIMD_A_LLE_SUBSYS_BASE + 0x10000)

//Memory
#define INGSIMD_ROM_SIZE           (INGSIMD_BYTE_32K*6)
#define INGSIMD_ROM0_SIZE          (INGSIMD_BYTE_8K)
#define INGSIMD_ROM1_SIZE          (INGSIMD_ROM_SIZE-INGSIMD_ROM0_SIZE)

#define INGSIMD_SYS_MEM00_SIZE     INGSIMD_BYTE_8K
#define INGSIMD_SYS_MEM01_SIZE     INGSIMD_BYTE_8K
#define INGSIMD_SYS_MEM10_SIZE     INGSIMD_BYTE_8K
#define INGSIMD_SYS_MEM20_SIZE     INGSIMD_BYTE_16K
#define INGSIMD_SYS_MEM21_SIZE     INGSIMD_BYTE_8K

#define INGSIMD_LLE_MEM0_SIZE      INGSIMD_BYTE_8K
#define INGSIMD_LLE_MEM1_SIZE      INGSIMD_SYS_MEM21_SIZE
#define INGSIMD_LLE_MEM2_SIZE      INGSIMD_SYS_MEM20_SIZE
#define INGSIMD_LLE_MEM3_SIZE      INGSIMD_SYS_MEM10_SIZE

#define INGSIMD_CACHE_MEM0_SIZE    INGSIMD_BYTE_1K
#define INGSIMD_CACHE_MEM1_SIZE    INGSIMD_BYTE_1K
#define INGSIMD_CACHE_MEM2_SIZE    INGSIMD_BYTE_1K
#define INGSIMD_CACHE_MEM3_SIZE    INGSIMD_BYTE_1K

#define INGSIMD_SYS_MEM0_SIZE     (INGSIMD_SYS_MEM00_SIZE+INGSIMD_SYS_MEM01_SIZE)
#define INGSIMD_SYS_MEM1_SIZE     (INGSIMD_SYS_MEM10_SIZE)
#define INGSIMD_SYS_MEM2_SIZE     (INGSIMD_SYS_MEM20_SIZE+INGSIMD_SYS_MEM20_SIZE+INGSIMD_CACHE_MEM0_SIZE*4)

#define INGSIMD_A_ROM0_BASE       (INGSIMD_A_ROM_BASE)
#define INGSIMD_A_ROM1_BASE       (INGSIMD_A_ROM0_BASE+INGSIMD_ROM0_SIZE)

#define INGSIMD_A_SYS_MEM00_BASE  (INGSIMD_A_SYS_MEM_BASE)
#define INGSIMD_A_SYS_MEM01_BASE  (INGSIMD_A_SYS_MEM_BASE+INGSIMD_SYS_MEM00_SIZE)
#define INGSIMD_A_SYS_MEM10_BASE  (INGSIMD_A_SYS_MEM_BASE+INGSIMD_SYS_MEM0_SIZE)
#define INGSIMD_A_SYS_MEM20_BASE  (INGSIMD_A_SYS_MEM10_BASE+INGSIMD_SYS_MEM1_SIZE)
#define INGSIMD_A_SYS_MEM21_BASE  (INGSIMD_A_SYS_MEM20_BASE+INGSIMD_SYS_MEM20_SIZE)
#define INGSIMD_A_CACHE_MEM_BASE  (INGSIMD_A_SYS_MEM21_BASE+INGSIMD_SYS_MEM21_SIZE)
#define INGSIMD_A_CACHE_MEM0_BASE (INGSIMD_A_CACHE_MEM_BASE)
#define INGSIMD_A_CACHE_MEM1_BASE (INGSIMD_A_CACHE_MEM0_BASE+INGSIMD_CACHE_MEM0_SIZE)
#define INGSIMD_A_CACHE_MEM2_BASE (INGSIMD_A_CACHE_MEM1_BASE+INGSIMD_CACHE_MEM1_SIZE)
#define INGSIMD_A_CACHE_MEM3_BASE (INGSIMD_A_CACHE_MEM2_BASE+INGSIMD_CACHE_MEM2_SIZE)

#define INGSIMD_A_LLE_MEM0_BASE   (INGSIMD_A_LLE_MEM_BASE)
#define INGSIMD_A_LLE_MEM1_BASE   (INGSIMD_A_LLE_MEM0_BASE+INGSIMD_LLE_MEM0_SIZE)
#define INGSIMD_A_LLE_MEM2_BASE   (INGSIMD_A_LLE_MEM1_BASE+INGSIMD_LLE_MEM1_SIZE)
#define INGSIMD_A_LLE_MEM3_BASE   (INGSIMD_A_LLE_MEM2_BASE+INGSIMD_LLE_MEM2_SIZE)

#define INGSIMD_A_SYS_MEM0_BASE   (INGSIMD_A_SYS_MEM_BASE)
#define INGSIMD_A_SYS_MEM1_BASE   (INGSIMD_A_SYS_MEM0_BASE+INGSIMD_SYS_MEM0_SIZE)
#define INGSIMD_A_SYS_MEM2_BASE   (INGSIMD_A_SYS_MEM1_BASE+INGSIMD_SYS_MEM1_SIZE)

#define INGSIMD_FLASH_PAGE_SIZE    INGSIMD_BYTE_256
#define INGSIMD_FLASH_SECTOR_SIZE  INGSIMD_BYTE_4K
#define INGSIMD_FLASH_BLOCK32_SIZE INGSIMD_BYTE_32K
#define INGSIMD_FLASH_BLOCK64_SIZE INGSIMD_BYTE_64K

#define INGSIMD_FLASH_SIZE         INGSIMD_BYTE_2M

/******************************************************************************/
/*                            Registers                                       */
/******************************************************************************/
//SYS APB
#define sys_ctrl_reg       ((volatile sys_ctrl_REG_H      *) INGSIMD_A_SYS_CTRL_BASE       )
#define wdt_reg            ((volatile WDT_REG_H           *) INGSIMD_A_WDT_BASE            )
#define timer0_reg         ((volatile TIMER_REG_H         *) INGSIMD_A_TIMER0_BASE         )
#define timer1_reg         ((volatile TIMER_REG_H         *) INGSIMD_A_TIMER1_BASE         )
#define timer2_reg         ((volatile rTIMER_REG_H        *) INGSIMD_A_TIMER2_BASE         )
#define timer3_reg         ((volatile rTIMER_REG_H        *) INGSIMD_A_TIMER3_BASE         )
#define pwm_reg            ((volatile pwm_REG_H           *) INGSIMD_A_PWM_BASE            )
#define io_mux_ctrl_reg    ((volatile io_mux_ctrl_REG_H   *) INGSIMD_A_IO_MUX_CTRL_BASE    )
#define trng_reg           ((volatile TRNG_REG_H          *) INGSIMD_A_TRNG_BASE           )
#define qdec_reg           ((volatile qdec_REG_H          *) INGSIMD_A_QDEC_BASE           )
#define key_scanner_reg    ((volatile key_scanner_REG_H   *) INGSIMD_A_KEY_SCANNER_BASE    )
#define dma_reg            ((volatile DMA_REG_H           *) INGSIMD_A_DMA_BASE            )
#define apbspi_reg         ((volatile APBSPI_REG_H        *) INGSIMD_A_APBSPI_BASE         )
#define sadc_reg           ((volatile sadc_REG_H          *) INGSIMD_A_SADC_BASE           )
#define i2s_reg            ((volatile I2S_REG_H           *) INGSIMD_A_I2S_BASE            )
#define uart0_reg          ((volatile UART_REG_H          *) INGSIMD_A_UART0_BASE          )
#define uart1_reg          ((volatile UART_REG_H          *) INGSIMD_A_UART1_BASE          )
#define i2c0_reg           ((volatile I2C_REG_H           *) INGSIMD_A_I2C0_BASE           )
#define gpio0_reg          ((volatile GPIO0_REG_H         *) INGSIMD_A_GPIO0_BASE          )
#define gpio1_reg          ((volatile GPIO1_REG_H         *) INGSIMD_A_GPIO1_BASE          )
#define pte_bus_reg        ((volatile pte_bus_REG_H       *) INGSIMD_A_PTE_BUS_BASE        )
#define ptec_reg           ((volatile ptec_REG_H          *) INGSIMD_A_PTEC_BASE           )
#define ingasdm_reg        ((volatile ingasdm_REG_H       *) INGSIMD_A_INGASDM_BASE        )

//SYS AHB
#define aon2_ctrl_reg      ((volatile aon2_ctrl_REG_H     *) INGSIMD_A_AON2_CTRL_BASE      )
#define aon1_ctrl_reg      ((volatile aon1_ctrl_REG_H     *) INGSIMD_A_AON1_CTRL_BASE      )
#define lle_reg            ((volatile LLE_TOP_REG_H       *) INGSIMD_A_LLE_REG_BASE        )
#define cache_ctrl_reg     ((volatile CACHE_CTRL_REG_H    *) INGSIMD_A_CACHE_CTRL_BASE     )
#define flash_spi_ctrl_reg ((volatile FLASH_SPI_CTRL_REG_H*) INGSIMD_A_FLASH_SPI_CTRL_BASE )
#define qspi_reg           ((volatile QSPI_REG_H          *) INGSIMD_A_QSPI_BASE           )

/******************************************************************************/
/*                               IRQ                                          */
/******************************************************************************/
#define IRQHandler_Cache            n00_IRQHandler
#define IRQHandler_key              n01_IRQHandler
#define IRQHandler_GPIO1            n02_IRQHandler
#define IRQHandler_GPIO0            n03_IRQHandler
#define IRQHandler_Timer0           n04_IRQHandler
#define IRQHandler_WDT              n05_IRQHandler
#define IRQHandler_LLEErr           n06_IRQHandler
#define IRQHandler_LLEFun           n07_IRQHandler
#define IRQHandler_SPIFlash         n08_IRQHandler
#define IRQHandler_APBSPI           n09_IRQHandler
#define IRQHandler_QSPI             n10_IRQHandler
#define IRQHandler_SADC             n11_IRQHandler
#define IRQHandler_Uart1            n12_IRQHandler
#define IRQHandler_Uart0            n13_IRQHandler
#define IRQHandler_I2C0             n14_IRQHandler
#define IRQHandler_DMA              n15_IRQHandler
#define IRQHandler_TRNG             n16_IRQHandler
#define IRQHandler_QDEC2            n17_IRQHandler
#define IRQHandler_QDEC1            n18_IRQHandler
#define IRQHandler_QDEC0            n19_IRQHandler
#define IRQHandler_usb              n20_IRQHandler
#define IRQHandler_xo_ready         n21_IRQHandler
#define IRQHandler_lle_domain_reg   n22_IRQHandler
#define IRQHandler_actcnt_32k       n23_IRQHandler
#define IRQHandler_c0_int_pwm       n24_IRQHandler
#define IRQHandler_c1_int_pwm       n25_IRQHandler
#define IRQHandler_rcmfd_trim_done  n26_IRQHandler
#define IRQHandler_pmu_pvd          n27_IRQHandler
#define IRQHandler_pmu_pdr          n28_IRQHandler
#define IRQHandler_c2_int_pwm       n29_IRQHandler
#define IRQHandler_lle_aes          n30_IRQHandler
#define IRQHandler_Timer1           n31_IRQHandler
#define IRQHandler_I2S              n32_IRQHandler
#define IRQHandler_tbcu             n33_IRQHandler
#define IRQHandler_sdm              n34_IRQHandler

#define IRQn_Cache                  n00_IRQn
#define IRQn_key                    n01_IRQn
#define IRQn_GPIO1                  n02_IRQn
#define IRQn_GPIO0                  n03_IRQn
#define IRQn_Timer0                 n04_IRQn
#define IRQn_WDT                    n05_IRQn
#define IRQn_LLEErr                 n06_IRQn
#define IRQn_LLEFun                 n07_IRQn
#define IRQn_SPIFlash               n08_IRQn
#define IRQn_APBSPI                 n09_IRQn
#define IRQn_QSPI                   n10_IRQn
#define IRQn_SADC                   n11_IRQn
#define IRQn_Uart1                  n12_IRQn
#define IRQn_Uart0                  n13_IRQn
#define IRQn_I2C0                   n14_IRQn
#define IRQn_DMA                    n15_IRQn
#define IRQn_TRNG                   n16_IRQn
#define IRQn_QDEC2                  n17_IRQn
#define IRQn_QDEC1                  n18_IRQn
#define IRQn_QDEC0                  n19_IRQn
#define IRQn_usb                    n20_IRQn
#define IRQn_xo_ready               n21_IRQn
#define IRQn_lle_domain_reg         n22_IRQn
#define IRQn_actcnt_32k             n23_IRQn
#define IRQn_c0_int_pwm             n24_IRQn
#define IRQn_c1_int_pwm             n25_IRQn
#define IRQn_rcmfd_trim_done        n26_IRQn
#define IRQn_pmu_pvd                n27_IRQn
#define IRQn_pmu_pdr                n28_IRQn
#define IRQn_c2_int_pwm             n29_IRQn
#define IRQn_lle_aes                n30_IRQn
#define IRQn_Timer1                 n31_IRQn
#define IRQn_I2S                    n32_IRQn
#define IRQn_tbcu                   n33_IRQn
#define IRQn_sdm                    n34_IRQn

/******************************************************************************/
/*                              IOMUX                                         */
/******************************************************************************/
typedef enum IOMUXFuncSelEnum {
    IOMUXFuncSel_gpio                             = 0,
    IOMUXFuncSel_dbg                              = 1,
    IOMUXFuncSel_swdo                             = 2,
    IOMUXFuncSel_spi0_clk_out                     = 3,
    IOMUXFuncSel_spi0_csn_out                     = 4,
    IOMUXFuncSel_spi0_hold_out                    = 5,
    IOMUXFuncSel_spi0_wp_out                      = 6,
    IOMUXFuncSel_spi0_miso_out                    = 7,
    IOMUXFuncSel_spi0_mosi_out                    = 8,
    IOMUXFuncSel_spi1_clk_out                     = 9,
    IOMUXFuncSel_spi1_csn_out                     = 10,
    IOMUXFuncSel_spi1_miso_out                    = 11,
    IOMUXFuncSel_spi1_mosi_out                    = 12,
    IOMUXFuncSel_spi1_hold_out                    = 13,
    IOMUXFuncSel_spi1_wp_out                      = 14,
    IOMUXFuncSel_uart0_txd                        = 15,
    IOMUXFuncSel_uart0_rts                        = 16,
    IOMUXFuncSel_uart1_txd                        = 17,
    IOMUXFuncSel_uart1_rts                        = 18,
    IOMUXFuncSel_i2c0_scl_o                       = 19,
    IOMUXFuncSel_i2c0_sda_o                       = 20,
    IOMUXFuncSel_i2s_bclk_o                       = 21,
    IOMUXFuncSel_i2s_lrclk_o                      = 22,
    IOMUXFuncSel_i2s_dout                         = 23,
    IOMUXFuncSel_pwm_0a                           = 24,
    IOMUXFuncSel_pwm_0b                           = 25,
    IOMUXFuncSel_pwm_1a                           = 26,
    IOMUXFuncSel_pwm_1b                           = 27,
    IOMUXFuncSel_pwm_2a                           = 28,
    IOMUXFuncSel_pwm_2b                           = 29,
    IOMUXFuncSel_pwm_3a                           = 30,
    IOMUXFuncSel_pwm_3b                           = 31,
    IOMUXFuncSel_pwm_4a                           = 32,
    IOMUXFuncSel_pwm_4b                           = 33,
    IOMUXFuncSel_pwm_5a                           = 34,
    IOMUXFuncSel_pwm_5b                           = 35,
    IOMUXFuncSel_pwm_6a                           = 36,
    IOMUXFuncSel_pwm_6b                           = 37,
    IOMUXFuncSel_lle_ant_sw0                      = 38,
    IOMUXFuncSel_lle_ant_sw1                      = 39,
    IOMUXFuncSel_lle_ant_sw2                      = 40,
    IOMUXFuncSel_lle_ant_sw3                      = 41,
    IOMUXFuncSel_lle_ant_sw4                      = 42,
    IOMUXFuncSel_lle_ant_sw5                      = 43,
    IOMUXFuncSel_lle_ant_sw6                      = 44,
    IOMUXFuncSel_lle_ant_sw7                      = 45,
    IOMUXFuncSel_lle_pa_txen                      = 46,
    IOMUXFuncSel_lle_pa_rxen                      = 47,
    IOMUXFuncSel_key_out_row_0                    = 48,
    IOMUXFuncSel_key_out_row_1                    = 49,
    IOMUXFuncSel_key_out_row_2                    = 50,
    IOMUXFuncSel_key_out_row_3                    = 51,
    IOMUXFuncSel_key_out_row_4                    = 52,
    IOMUXFuncSel_key_out_row_5                    = 53,
    IOMUXFuncSel_key_out_row_6                    = 54,
    IOMUXFuncSel_key_out_row_7                    = 55,
    IOMUXFuncSel_key_in_col_out_0                 = 56,
    IOMUXFuncSel_key_in_col_out_1                 = 57,
    IOMUXFuncSel_key_in_col_out_2                 = 58,
    IOMUXFuncSel_key_in_col_out_3                 = 59,
    IOMUXFuncSel_key_in_col_out_4                 = 60,
    IOMUXFuncSel_key_in_col_out_5                 = 61,
    IOMUXFuncSel_key_in_col_out_6                 = 62,
    IOMUXFuncSel_key_in_col_out_7                 = 63,
    IOMUXFuncSel_key_in_col_out_8                 = 64,
    IOMUXFuncSel_key_in_col_out_9                 = 65,
    IOMUXFuncSel_key_in_col_out_10                = 66,
    IOMUXFuncSel_key_in_col_out_11                = 67,
    IOMUXFuncSel_key_in_col_out_12                = 68,
    IOMUXFuncSel_key_in_col_out_13                = 69,
    IOMUXFuncSel_key_in_col_out_14                = 70,
    IOMUXFuncSel_key_in_col_out_15                = 71,
    IOMUXFuncSel_key_in_col_out_16                = 72,
    IOMUXFuncSel_key_in_col_out_17                = 73,
    IOMUXFuncSel_key_in_col_out_18                = 74,
    IOMUXFuncSel_key_in_col_out_19                = 75,
    IOMUXFuncSel_key_in_col_out_20                = 76,
    IOMUXFuncSel_key_in_col_out_21                = 77,
    IOMUXFuncSel_qdec_timer_ext_out_a0            = 78,
    IOMUXFuncSel_qdec_timer_ext_out_a1            = 79,
    IOMUXFuncSel_qdec_timer_ext_out_a2            = 80,
    IOMUXFuncSel_qdec_timer_ext_out_b0            = 81,
    IOMUXFuncSel_qdec_timer_ext_out_b1            = 82,
    IOMUXFuncSel_qdec_timer_ext_out_b2            = 83,
    IOMUXFuncSel_uart0_sirout                     = 84,
    IOMUXFuncSel_uart1_sirout                     = 85,
    IOMUXFuncSel_dmic_clk                         = 86,
    IOMUXFuncSel_sw_tms                           = 87,
    IOMUXFuncSel_sw_tck                           = 88,
    IOMUXFuncSel_spi0_clk_in                      = 89,
    IOMUXFuncSel_spi0_csn_in                      = 90,
    IOMUXFuncSel_spi0_hold_in                     = 91,
    IOMUXFuncSel_spi0_wp_in                       = 92,
    IOMUXFuncSel_spi0_miso_in                     = 93,
    IOMUXFuncSel_spi0_mosi_in                     = 94,
    IOMUXFuncSel_spi1_clk_in                      = 95,
    IOMUXFuncSel_spi1_csn_in                      = 96,
    IOMUXFuncSel_spi1_miso_in                     = 97,
    IOMUXFuncSel_spi1_mosi_in                     = 98,
    IOMUXFuncSel_spi1_hold_in                     = 99,
    IOMUXFuncSel_spi1_wp_in                       = 100,
    IOMUXFuncSel_uart0_rxd                        = 101,
    IOMUXFuncSel_uart0_cts                        = 102,
    IOMUXFuncSel_uart1_rxd                        = 103,
    IOMUXFuncSel_uart1_cts                        = 104,
    IOMUXFuncSel_i2c0_scl_i                       = 105,
    IOMUXFuncSel_i2c0_sda_i                       = 106,
    IOMUXFuncSel_i2s_bclk_i                       = 107,
    IOMUXFuncSel_i2s_lrclk_i                      = 108,
    IOMUXFuncSel_i2s_din                          = 109,
    IOMUXFuncSel_key_in_col_0                     = 110,
    IOMUXFuncSel_key_in_col_1                     = 111,
    IOMUXFuncSel_key_in_col_2                     = 112,
    IOMUXFuncSel_key_in_col_3                     = 113,
    IOMUXFuncSel_key_in_col_4                     = 114,
    IOMUXFuncSel_key_in_col_5                     = 115,
    IOMUXFuncSel_key_in_col_6                     = 116,
    IOMUXFuncSel_key_in_col_7                     = 117,
    IOMUXFuncSel_key_in_col_8                     = 118,
    IOMUXFuncSel_key_in_col_9                     = 119,
    IOMUXFuncSel_key_in_col_10                    = 120,
    IOMUXFuncSel_key_in_col_11                    = 121,
    IOMUXFuncSel_key_in_col_12                    = 122,
    IOMUXFuncSel_key_in_col_13                    = 123,
    IOMUXFuncSel_key_in_col_14                    = 124,
    IOMUXFuncSel_key_in_col_15                    = 125,
    IOMUXFuncSel_key_in_col_16                    = 126,
    IOMUXFuncSel_key_in_col_17                    = 127,
    IOMUXFuncSel_key_in_col_18                    = 128,
    IOMUXFuncSel_key_in_col_19                    = 129,
    IOMUXFuncSel_key_in_col_20                    = 130,
    IOMUXFuncSel_key_in_col_21                    = 131,
    IOMUXFuncSel_key_out_row_in_0                 = 132,
    IOMUXFuncSel_key_out_row_in_1                 = 133,
    IOMUXFuncSel_key_out_row_in_2                 = 134,
    IOMUXFuncSel_key_out_row_in_3                 = 135,
    IOMUXFuncSel_key_out_row_in_4                 = 136,
    IOMUXFuncSel_key_out_row_in_5                 = 137,
    IOMUXFuncSel_key_out_row_in_6                 = 138,
    IOMUXFuncSel_key_out_row_in_7                 = 139,
    IOMUXFuncSel_qdec_phasea                      = 140,
    IOMUXFuncSel_qdec_phaseb                      = 141,
    IOMUXFuncSel_qdec_index                       = 142,
    IOMUXFuncSel_qdec_ext_in_clk                  = 143,
    IOMUXFuncSel_qdec_timer_ext_in_a1             = 144,
    IOMUXFuncSel_qdec_timer_ext_in_a2             = 145,
    IOMUXFuncSel_qdec_timer_ext_in_b2             = 146,
    IOMUXFuncSel_p_cap_in0                        = 147,
    IOMUXFuncSel_p_cap_in1                        = 148,
    IOMUXFuncSel_p_cap_in2                        = 149,
    IOMUXFuncSel_p_cap_in3                        = 150,
    IOMUXFuncSel_p_cap_in4                        = 151,
    IOMUXFuncSel_p_cap_in5                        = 152,
    IOMUXFuncSel_uart0_sirin                      = 153,
    IOMUXFuncSel_uart1_sirin                      = 154,
    IOMUXFuncSel_dimc_dat                         = 155,
} E_IOMUXFuncSel;

#endif
