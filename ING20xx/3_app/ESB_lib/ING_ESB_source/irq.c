
#ifndef IRQ__C
#define IRQ__C

#include "soc.h"
//#include "cm4.h"
#include "ingsoc.h"
#include "irq.h"
#include "case.h"

/*
#define IRQHandler_CacheI           n00_IRQHandler
#define IRQHandler_CacheD           n01_IRQHandler
#define IRQHandler_RTCCnt           n02_IRQHandler
#define IRQHandler_GPIO1            n03_IRQHandler
#define IRQHandler_GPIO0            n04_IRQHandler
#define IRQHandler_Timer2           n05_IRQHandler
#define IRQHandler_Timer1           n06_IRQHandler
#define IRQHandler_Timer0           n07_IRQHandler
#define IRQHandler_WDT              n08_IRQHandler
#define IRQHandler_PDM              n09_IRQHandler
#define IRQHandler_AHBAES           n10_IRQHandler
#define IRQHandler_LLEErr           n11_IRQHandler
#define IRQHandler_LLEFun           n12_IRQHandler
#define IRQHandler_SPIFlash         n13_IRQHandler
#define IRQHandler_APBSPI           n14_IRQHandler
#define IRQHandler_QSPI             n15_IRQHandler
#define IRQHandler_SADC             n16_IRQHandler
#define IRQHandler_I2S              n17_IRQHandler
#define IRQHandler_Uart1            n18_IRQHandler
#define IRQHandler_Uart0            n19_IRQHandler
#define IRQHandler_I2C1             n20_IRQHandler
#define IRQHandler_I2C0             n21_IRQHandler
#define IRQHandler_DMA              n22_IRQHandler
#define IRQHandler_KeyScan          n23_IRQHandler
#define IRQHandler_c0_int_pwm       n24_IRQHandler
#define IRQHandler_TRNG             n25_IRQHandler
#define IRQHandler_IR_INT           n26_IRQHandler
#define IRQHandler_IR_WKUP          n27_IRQHandler
#define IRQHandler_QDEC2            n28_IRQHandler
#define IRQHandler_QDEC1            n29_IRQHandler
#define IRQHandler_QDEC0            n30_IRQHandler
#define IRQHandler_usb              n31_IRQHandler
#define IRQHandler_lpc_pos          n32_IRQHandler
#define IRQHandler_lpc_neg          n33_IRQHandler
#define IRQHandler_rcmfd_trim_done  n34_IRQHandler
#define IRQHandler_pmu_pvd          n35_IRQHandler
#define IRQHandler_pmu_pdr          n36_IRQHandler
#define IRQHandler_c1_int_pwm       n37_IRQHandler
#define IRQHandler_c2_int_pwm       n38_IRQHandler
#define IRQHandler_c0_ppi_int       n39_IRQHandler
#define IRQHandler_c1_ppi_int       n40_IRQHandler
#define IRQHandler_c2_ppi_int       n41_IRQHandler
#define IRQHandler_c3_ppi_int       n42_IRQHandler
#define IRQHandler_spi2ahb          n43_IRQHandler
#define IRQHandler_xo_ready         n44_IRQHandler
#define IRQHandler_lle_domain_reg   n45_IRQHandler
#define IRQHandler_actcnt_32k       n46_IRQHandler

#define IRQn_CacheI             n00_IRQn
#define IRQn_CacheD             n01_IRQn
#define IRQn_RTCCnt             n02_IRQn
#define IRQn_GPIO1              n03_IRQn
#define IRQn_GPIO0              n04_IRQn
#define IRQn_Timer2             n05_IRQn
#define IRQn_Timer1             n06_IRQn
#define IRQn_Timer0             n07_IRQn
#define IRQn_WDT                n08_IRQn
#define IRQn_PDM                n09_IRQn
#define IRQn_AHBAES             n10_IRQn
#define IRQn_LLEErr             n11_IRQn
#define IRQn_LLEFun             n12_IRQn
#define IRQn_SPIFlash           n13_IRQn
#define IRQn_APBSPI             n14_IRQn
#define IRQn_QSPI               n15_IRQn
#define IRQn_SADC               n16_IRQn
#define IRQn_I2S                n17_IRQn
#define IRQn_Uart1              n18_IRQn
#define IRQn_Uart0              n19_IRQn
#define IRQn_I2C1               n20_IRQn
#define IRQn_I2C0               n21_IRQn
#define IRQn_DMA                n22_IRQn
#define IRQn_KeyScan            n23_IRQn
#define IRQn_c0_int_pwm         n24_IRQn
#define IRQn_TRNG               n25_IRQn
#define IRQn_IR_INT             n26_IRQn
#define IRQn_IR_WKUP            n27_IRQn
#define IRQn_QDEC2              n28_IRQn
#define IRQn_QDEC1              n29_IRQn
#define IRQn_QDEC0              n30_IRQn
#define IRQn_usb                n31_IRQn
#define IRQn_lpc_pos            n32_IRQn
#define IRQn_lpc_neg            n33_IRQn
#define IRQn_rcmfd_trim_done    n34_IRQn
#define IRQn_pmu_pvd            n35_IRQn
#define IRQn_pmu_pdr            n36_IRQn
#define IRQn_c1_int_pwm         n37_IRQn
#define IRQn_c2_int_pwm         n38_IRQn
#define IRQn_c0_ppi_int         n39_IRQn
#define IRQn_c1_ppi_int         n40_IRQn
#define IRQn_c2_ppi_int         n41_IRQn
#define IRQn_c3_ppi_int         n42_IRQn
#define IRQn_spi2ahb            n43_IRQn
#define IRQn_xo_ready           n44_IRQn
#define IRQn_lle_domain_reg     n45_IRQn
#define IRQn_actcnt_32k         n46_IRQn
*/

extern uint16_t error_cnt;
uint8_t LLEInt;
void IRQHandler_LLEFun()
{
	if(lle_reg->LLE_MASKINT_STAT.f.wkup_int_stat == 0x1){
		lle_reg->LLE_INT_CLR.f.wkup_int_clr = 0x1;
	}
	if(lle_reg->LLE_MASKINT_STAT.f.rf_ini_int_stat == 0x1){
        LLEInt++;
		lle_reg->LLE_INT_CLR.f.rf_ini_int_clr = 0x1;
	}
	if(lle_reg->LLE_MASKINT_STAT.f.event_int_stat == 0x1){
        EventIrqCallBack();
		//lle_reg->LLE_INT_CLR.f.event_int_clr = 0x1;
        LLEInt++;
	}
	if(lle_reg->LLE_MASKINT_STAT.f.rxpkt_int_stat == 0x1){
        RxPktIrqCallBack();
		//lle_reg->LLE_INT_CLR.f.rxpkt_int_clr = 0x1;
	}
    if(lle_reg->LLE_MASKINT_STAT.f.err_int_stat == 0x1){
        lle_reg->LLE_INT_CLR.f.err_int_clr = 0x1;
        error_cnt++;
        //printf("error:%x\r\n", lle_reg->LLE_ERR_STAT.r);
    }
}

#endif
