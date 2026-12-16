#ifndef ESB_COMMON__H
#define ESB_COMMON__H

#include "ingval_soc.h"
#include "cm3.h"

////////////////////////////////////////
//  Version
////////////////////////////////////////
void PrintCommonLibVersion(void);

////////////////////////////////////////
//  CM3
////////////////////////////////////////
#ifndef   __STATIC_FORCEINLINE
  #define __STATIC_FORCEINLINE                   __attribute__((always_inline)) static inline
#endif

__STATIC_FORCEINLINE void __enable_irq(void)
{
  __asm volatile ("cpsie i" : : : "memory");
}

__STATIC_FORCEINLINE void __disable_irq(void)
{
  __asm volatile ("cpsid i" : : : "memory");
}

//#define LE_DEBUG_IO
void NVIC_SystemReset(void);
void NVIC_ClearPendingIRQ(IRQn_Type IRQn);
void NVIC_EnableIRQ(IRQn_Type IRQn);
void NVIC_DisableIRQ(IRQn_Type IRQn);
void NVIC_SetVectorTable(int NVIC_VectTab, int Offset);
void NVIC_SetPriorityGrouping(uint32_t PriorityGroup);

#define io_write(a,d)    (*(volatile uint32_t*)(a)=(d))
#define io_read(a)       (*(volatile uint32_t*)(a))

////////////////////////////////////////
//  Clock
////////////////////////////////////////
void PllOpen(void);
void PllClose(void);
void OSC32KOpen(void);
void OSC32KClose(void);
void RC16MOpen(void);
void RC16MClose(void);
void RC2MSWOpen(void);
void RC2MSWClose(void);
void RC2MHWCtrl(void);
void ClkRFRCnSel(uint8_t Sel);
void HCLKConfig(uint8_t Sel, uint8_t Denom);
void FlashCLKConfig(uint8_t Sel, uint8_t Denom);
void Sel32KSource(uint8_t Sel);

////////////////////////////////////////
//  IOMUX
////////////////////////////////////////
void ClearIOMUXFuncSel(void);
void ClearIOMUXInputSel(void);
#ifdef LE_DEBUG_IO
void SetGPIOFuncSel(uint8_t GPIOIdx, E_IOMUXFuncSel FuncSel);
#endif
uint8_t GetIOMUXInputSel(const uint16_t Map[3], uint8_t PINIdx);
void IOMUXPullUp(uint8_t PINIdx);
void IOMUXPullDown(uint8_t PINIdx);
void SetAnaPIN(uint8_t PINIdx);
void SetUart0PIN(uint8_t TxPIN, uint8_t RxPIN);
void SetUart1PIN(uint8_t TxPIN, uint8_t RxPIN);
void SetUart0PINFlowCtrl(uint8_t TxPIN, uint8_t RxPIN, uint8_t RTSPIN, uint8_t CTSPIN);
void SetUart1PINFlowCtrl(uint8_t TxPIN, uint8_t RxPIN, uint8_t RTSPIN, uint8_t CTSPIN);
void SetI2C0PIN(uint8_t SclPIN, uint8_t SdaPIN);
void SetKeyScannerPINRow(uint32_t RowIdx, uint32_t PINIdx);
void SetKeyScannerPINCol(uint32_t ColIdx, uint32_t PINIdx);
void SetQSPIPIN(uint8_t CSPIN, uint8_t CLKPIN, uint8_t MOSIPIN, uint8_t MISOPIN, uint8_t WPPIN, uint8_t HOLDPIN);
void SetAPBSPIPIN(uint8_t CSPIN, uint8_t CLKPIN, uint8_t MOSIPIN, uint8_t MISOPIN, uint8_t WPPIN, uint8_t HOLDPIN);
void SetI2SPINMaster(uint8_t BClkPIN, uint8_t LrClkPIN, uint8_t DinPIN, uint8_t DoutPIN);
void SetI2SPINSlave(uint8_t BClkPIN, uint8_t LrClkPIN, uint8_t DinPIN, uint8_t DoutPIN);
void SetSWPIN(uint8_t SWCLKPIN, uint8_t SWDIOPIN);
void SetLLEAntPIN(uint8_t PINNum, uint32_t AntPIN[8]);
void SetSlpWkupSource(uint8_t Idx, uint8_t Pol, uint8_t Mode);
void SetDpslpWkupSource(uint8_t Idx, uint8_t Pol);
void SetGpioInput(uint8_t GPIOIdx);
void SetGpioOutput(uint8_t GPIOIdx);
void SetGpioOutputValue(uint8_t GPIOIdx, uint8_t Value);
uint8_t GetGpioInputValue(uint8_t GPIOIdx);

////////////////////////////////////////
//  Cache
////////////////////////////////////////
void CacheEnable(void);
void CacheDisable(void);
void CacheFlush(void);
void CacheIni(void);

////////////////////////////////////////
//  PAD
////////////////////////////////////////
void Aon1IOLatch(void);
void Aon1IORelease(void);
void Aon2IORetentionRelease(void);
void Aon2IORetention(void);
void Aon2IOHighZRelease(void);
void Aon2IOHighZ(void);

////////////////////////////////////////
//  UART
////////////////////////////////////////
void UartInit(volatile UART_REG_H* uart_reg, uint32_t FlowCtrl, uint32_t ClkFreq, uint32_t BaudRate);
void UartTx(volatile UART_REG_H* uart_reg, uint8_t ch);
uint8_t UartRx(volatile UART_REG_H* uart_reg);
char* UartRxString(volatile UART_REG_H* uart_reg);
void WaitKeyboard(void);

////////////////////////////////////////
//  TIMER
////////////////////////////////////////
void DelayS(volatile TIMER_REG_H* timer_reg, uint32_t Freq, uint32_t Cnt);
void DelayMS(volatile TIMER_REG_H* timer_reg, uint32_t Freq, uint32_t Cnt);
void DelayUS(volatile TIMER_REG_H* timer_reg, uint32_t Freq, uint32_t Cnt);

////////////////////////////////////////
//  LLE
////////////////////////////////////////
void LLE_RF_INI_COM(uint32_t *mem_ini, uint32_t len);
void CalCarryTime(uint32_t Delay, uint64_t *Base, uint32_t *Sub);
void LLEStartEvt(uint32_t EcptBaseAddr, uint32_t Delay);
uint32_t LLECalibration(uint8_t CalibMode);

////////////////////////////////////////
//  MISC
////////////////////////////////////////
void BootRegConfig_JumpAddrOffset(uint32_t JumpAddrOffset);
void BootRegConfig_JumpLoc(uint8_t JumpLoc);
void BootRegConfig_WDTEn(uint8_t WDTEn);
void BootRegConfig_SmpDly(uint8_t SmpDly);
void BootRegConfig_CacheFlushDis(uint8_t CacheFlushDis);
void BootRegConfig_CacheDis(uint8_t CachehDis);
void BootRegConfig_FlashMode(uint8_t FlashMode);
void BootRegConfig(uint32_t JumpAddrOffset ,
                   uint8_t  JumpLoc        ,
                   uint8_t  WDTEn          ,
                   uint8_t  SmpDly         ,
                   uint8_t  CacheFlushDis  ,
                   uint8_t  CacheDis       ,
                   uint8_t  FlashMode      
                  );
void nop(uint32_t n);
//void jump(int addr);
uint32_t ReadTrng(uint8_t rate);

/////////////////////////////////////////
// Bootloader ROM Code
/////////////////////////////////////////
typedef struct __attribute__((packed))
{
  uint8_t   EvtType;       
  uint8_t   TXPHY;         
  uint8_t   RXPHY;         
  uint8_t   TXPOW;
  uint32_t  DevAddressL; 
  uint16_t  DevAddressH; 
  uint32_t  TxcontLoc;
  uint32_t  RxcontLoc;
  uint32_t  AccAddr;
  uint32_t  CRCInit;
  uint8_t   CHID;
  uint8_t   SN;
  uint8_t   NESN;
  uint8_t   RXSyncMode;
  uint8_t   RXSyncWin;
  uint32_t  MaxEvtTime;
} BLEConfig_S;

//typedef void       (*rom_UartInit                      )(volatile UART_REG_H* uart_reg, uint32_t FlowCtrl, uint32_t ClkFreq, uint32_t BaudRate);
//typedef void       (*rom_SendUartCmd                   )(char *ch);
//typedef void       (*rom_SendUart0Char                 )(char* ch);
//typedef void       (*rom_Uart0Tx                       )(uint8_t ch);
//typedef uint8_t    (*rom_Uart0Rx                       )(void);
//typedef void       (*rom_FlashWaitBusyDown             )(void);
//typedef void       (*rom_FlashWaitWIPDown              )(void);
//typedef void       (*rom_FlashWriteEnable              )(void);
//typedef void       (*rom_FlashEnableQuadMode           )(void);
//typedef void       (*rom_FlashEnableContinuousMode     )(void);
//typedef void       (*rom_FlashDisableContinuousMode    )(void);
//typedef void       (*rom_FlashPageProgram              )(uint32_t addr, uint8_t *data, uint32_t len);
//typedef void       (*rom_FlashSectorErase              )(uint32_t addr);
//typedef void       (*rom_FlashChipErase                )(void);
//typedef void       (*rom_FlashSetStatusReg             )(uint16_t data);
//typedef uint16_t   (*rom_FlashGetStatusReg             )(void);
//typedef uint32_t   (*rom_FlashRDID                     )(void);
//typedef void       (*rom_FlashDP                       )(void);
//typedef void       (*rom_FlashRDP                      )(void);
//typedef void       (*rom_FlashSecurityPageProgram      )(uint32_t addr, uint8_t *data, uint32_t len);
//typedef void       (*rom_FlashSecurityPageErase        )(uint32_t addr);
//typedef uint32_t   (*rom_FlashSecurityPageRead         )(uint32_t addr);
//typedef void       (*rom_LPStart                       )(void);
//typedef void       (*rom_LPStartXIP                    )(uint8_t AON2IORetOrHighZ);
//typedef void       (*rom_LLEActive                     )(void);
//typedef void       (*rom_LLEActiveXIP                  )(uint8_t AON2IORetOrHighZ);
//typedef void       (*rom_FlashClkCfg                   )(uint8_t Denom, uint8_t Sel, uint8_t SmpDly);
//typedef void       (*rom_LLE_RF_INI                    )(uint8_t mem_ini_en, uint32_t *list);
//typedef void       (*rom_LLE_SPI_WRITE                 )(uint16_t addr, uint16_t data);
//typedef uint16_t   (*rom_LLE_SPI_READ                  )(uint16_t addr);
//typedef void       (*rom_LLESetChannel                 )(uint16_t Freq);
//typedef void       (*rom_LLECalTime                    )(uint32_t Delay, uint32_t *BaseLSB, uint8_t *BaseHSB, uint32_t *Sub);
//typedef void       (*rom_LLEConfigInit                 )(BLEConfig_S *BLEConfig, uint32_t ECPTBaseAddr);
//typedef void       (*rom_LLELockUsTime                 )(uint32_t *EventBaseLSB, uint8_t *EventBaseHSB, uint32_t *EventSub);
typedef void       (*rom_LLEStartEvent                 )(uint32_t ECPTBaseAddr, uint32_t CarryTime);
//typedef void       (*rom_LLESetUSInt                   )(uint32_t Delay);
//typedef void       (*rom_LLERssiListen                 )(uint16_t Freq, uint32_t WinSize, uint16_t *RSSI, uint16_t *RX_GAIN);
//typedef uint32_t   (*rom_LLECalib                      )(uint8_t mode);
//typedef void       (*rom_PowerOnSeq                    )(uint8_t XOMode, uint8_t XOModeFast, uint8_t SeqFastMode);
//typedef void       (*rom_PowerDownSeq                  )(void);
//typedef void       (*rom_SetPMUMode                    )(uint8_t DCDCMode);
//typedef void       (*rom_PLLinUse                      )(uint8_t PLLEn, uint8_t XOMode, uint8_t XOModeFast, uint8_t SeqFastMode);
//typedef void       (*rom_nop                           )(uint32_t n);

//#define ROM_UartInit                       ((rom_UartInit                      )(0x000013c3))
//#define ROM_SendUartCmd                    ((rom_SendUartCmd                   )(0x000010e1))
//#define ROM_SendUart0Char                  ((rom_SendUart0Char                 )(0x000010c1))
//#define ROM_Uart0Tx                        ((rom_Uart0Tx                       )(0x0000123d))
//#define ROM_Uart0Rx                        ((rom_Uart0Rx                       )(0x00001229))
//#define ROM_FlashWaitBusyDown              ((rom_FlashWaitBusyDown             )(0x000009a9))
//#define ROM_FlashWaitWIPDown               ((rom_FlashWaitWIPDown              )(0x000009bd))
//#define ROM_FlashWriteEnable               ((rom_FlashWriteEnable              )(0x000009f5))
//#define ROM_FlashEnableQuadMode            ((rom_FlashEnableQuadMode           )(0x00000625))
//#define ROM_FlashEnableContinuousMode      ((rom_FlashEnableContinuousMode     )(0x00000601))
//#define ROM_FlashDisableContinuousMode     ((rom_FlashDisableContinuousMode    )(0x000005c5))
//#define ROM_FlashPageProgram               ((rom_FlashPageProgram              )(0x00000681))
//#define ROM_FlashSectorErase               ((rom_FlashSectorErase              )(0x000007cd))
//#define ROM_FlashChipErase                 ((rom_FlashChipErase                )(0x00000541))
//#define ROM_FlashSetStatusReg              ((rom_FlashSetStatusReg             )(0x00000969))
//#define ROM_FlashGetStatusReg              ((rom_FlashGetStatusReg             )(0x00000641))
//#define ROM_FlashRDID                      ((rom_FlashRDID                     )(0x00000789))
//#define ROM_FlashDP                        ((rom_FlashDP                       )(0x000005ad))
//#define ROM_FlashRDP                       ((rom_FlashRDP                      )(0x000007b5))
//#define ROM_FlashSecurityPageProgram       ((rom_FlashSecurityPageProgram      )(0x00000829))
//#define ROM_FlashSecurityPageErase         ((rom_FlashSecurityPageErase        )(0x000007f9))
//#define ROM_FlashSecurityPageRead          ((rom_FlashSecurityPageRead         )(0x0000092d))
//#define ROM_LPStart                        ((rom_LPStart                       )(0x00000df9))
//#define ROM_LPStartXIP                     ((rom_LPStartXIP                    )(0x00000e21))
//#define ROM_LLEActive                      ((rom_LLEActive                     )(0x00000a41))
//#define ROM_LLEActiveXIP                   ((rom_LLEActiveXIP                  )(0x00000a75))
//#define ROM_FlashClkCfg                    ((rom_FlashClkCfg                   )(0x00000565))
//#define ROM_LLE_RF_INI                     ((rom_LLE_RF_INI                    )(0x00000d49))
//#define ROM_LLE_SPI_WRITE                  ((rom_LLE_SPI_WRITE                 )(0x00000dd1))
//#define ROM_LLE_SPI_READ                   ((rom_LLE_SPI_READ                  )(0x00000da9))
//#define ROM_LLESetChannel                  ((rom_LLESetChannel                 )(0x00000c95))
//#define ROM_LLECalTime                     ((rom_LLECalTime                    )(0x00000ab1))
//#define ROM_LLEConfigInit                  ((rom_LLEConfigInit                 )(0x00000b29))
//#define ROM_LLELockUsTime                  ((rom_LLELockUsTime                 )(0x00000bf9))
#define ROM_LLEStartEvent                  ((rom_LLEStartEvent                 )(0x00000cf9))
//#define ROM_LLESetUSInt                    ((rom_LLESetUSInt                   )(0x00000ca5))
//#define ROM_LLERssiListen                  ((rom_LLERssiListen                 )(0x00000c29))
//#define ROM_LLECalib                       ((rom_LLECalib                      )(0x00000af5))
//#define ROM_PowerOnSeq                     ((rom_PowerOnSeq                    )(0x00000fa9))
//#define ROM_PowerDownSeq                   ((rom_PowerDownSeq                  )(0x00000ef1))
//#define ROM_SetPMUMode                     ((rom_SetPMUMode                    )(0x000010fd))
//#define ROM_PLLinUse                       ((rom_PLLinUse                      )(0x00000e7d))
//#define ROM_nop                            ((rom_nop                           )(0x00001d39))

#endif
