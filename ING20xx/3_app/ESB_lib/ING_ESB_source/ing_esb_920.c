
#ifndef ING__ESB__920__C
#define ING__ESB__920__C

#include "ing_esb_920.h"
#include "esb_common.h"
#include <stdint.h>
#include <string.h>
#include "irq.h"
#include "ingval_soc.h"

#define ING_ESB_VER   "V1.0.0"

//0-1Mphy   1-2Mphy

#define LLE_IRQ_N_ESB (IRQn_Type)7
#define r32_esb(a)   *(volatile uint32_t*)(a)

__STATIC_FORCEINLINE uint32_t esb_irq_save(void)
{
    uint32_t primask;
    __asm volatile ("mrs %0, primask\n\tcpsid i" : "=r" (primask) : : "memory");
    return primask;
}

__STATIC_FORCEINLINE void esb_irq_restore(uint32_t primask)
{
    __asm volatile ("msr primask, %0" : : "r" (primask) : "memory");
}

/******************************************************************************/
/*                            PLATFORM API                                    */
/******************************************************************************/
extern void *ll_malloc(uint16_t size);
extern void ll_free(void *ptr);
extern uint8_t btstack_reset(void);

/******************************************************************************/
/*                            GLOBAL VARIABLE                                 */
/******************************************************************************/
static uint32_t *p_ecpt = NULL;
static uint32_t *p_txcont = NULL; 
static uint32_t *p_rxcont = NULL;
static uint32_t *p_rx_txcont = NULL;

static INGESB_Config_t INGESB_Config =
{
    .PHY                = ESB_PHY_1M,
    .AddrLen            = 5,
    .CrcMode            = 2,
    .PayloadLenMode     = 1,
    .PidMode            = 1,
    .NoAckMode          = 0,
    .TXPOW              = 63,
    .WhiteEn            = 0,
    .WhiteIdx           = 0x55,
    .TransOrder         = 0,
    .TimeOut            = 800,
    .TimeOutMode        = 1,
    .RxPktIntEn         = 0,
    .TxPktIntEn         = 0,
    .RetransCount       = 0,
    .RetransDelay       = 200,
    .Channel            = 2390,
};

static local_config_t Local_config = {
    .ecpt_base = NULL,
    .txcont_base = NULL,
    .rxcont_base = NULL,
    .rx_tx_cont_base = NULL,
};



static uint8_t local_esb_addr[8][5] = {0};

typedef struct Compute_ST
{
	f_ingesb_cb rx_callback;
    f_ingesb_cb tx_callback;
	f_ingesb_cb event_callback;
}Callback_ST;

static ingesb_work_state_t ingesb_state;
static comm_mode_esb_t comm_mode = MODE_BLE;

#define INGESB_CHECK_WORK_STATE()                       \
    if(comm_mode == MODE_BLE){return INGESB_MODE_ERROR;}  \
    if(ingesb_state == INGESB_STATE_TX){return INGESB_ERROR_TX_GOING;} \
    else if(ingesb_state == INGESB_STATE_RX)        \
    {return INGESB_ERROR_RX_GOING;}                        

void ESB_mon_print_ver(void)
{
    printf("Version:%s\n", ING_ESB_VER);
}

uint64_t app_esb_get_us_time(void)
{
    uint64_t low1, low2, hi, us, counter, time;

    do {
        hi   = r32_esb(0x40100000 + 0x18);
        low1 = r32_esb(0x40100000 + 0x14);
        low2 = r32_esb(0x40100000 + 0x14); 
    } while (low2 < low1);

    us      = r32_esb(0x40110000 + 0x1C);
    counter = low2 | ((hi & 0xFFULL) << 32);

    time = (counter << 9) + (counter << 6)
         + (counter << 5) + (counter << 4)
         + counter + us;

    return time;
}

ADDITIONAL_ATTRIBUTE void ESB_LLE_SPI_WRITE(uint16_t addr, uint16_t data)
{
  lle_reg->LLE_RF_CFG3.f.rf_reg_wdata = data;
  lle_reg->LLE_RF_CFG2.f.rf_reg_addr = addr;
  lle_reg->LLE_RF_CFG2.f.rf_reg_wr_en = 0x1;
  //DelayUS(timer0_reg, 24000000, 10);
  while(lle_reg->LLE_RF_CFG2.f.rf_reg_wr_en == 0x1){}
}

ingesb_status_t ingesb_set_channel(uint16_t  channel)
{
    INGESB_CHECK_WORK_STATE();
    
    if((channel < 2300)||(channel > 2500))
    {
        return INGESB_PARAM_ERROR;
    }
    INGESB_Config.Channel = channel;
    ESB_LLE_SPI_WRITE(0x22, (channel<<2)|0x1);
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_set_tx_power(uint8_t  tx_power)
{
    INGESB_CHECK_WORK_STATE();
    
    if(tx_power > 63)
        tx_power = 63;
    
    INGESB_Config.TXPOW = tx_power;
    w32(Local_config.ecpt_base+0x1c, (tx_power<<24)|0x7f);
    return INGESB_SUCCESS;
}

void ingesb_set_address_enable(void)
{
    uint8_t i=0;
    static uint8_t first_rx_flg = 1;
    uint32_t ESB_LOW_4_BYTES[8];
    uint16_t ESB_CRC[8];
    for(i=0; i<5-INGESB_Config.AddrLen; i++)
    {
        local_esb_addr[0][4-i] = 0;
        local_esb_addr[1][4-i] = 0;
        local_esb_addr[2][4-i] = 0;
        local_esb_addr[3][4-i] = 0;
        local_esb_addr[4][4-i] = 0;
        local_esb_addr[5][4-i] = 0;
        local_esb_addr[6][4-i] = 0;
        local_esb_addr[7][4-i] = 0;
    }
    
    for(i=0; i<MAX_PIPE_NUM; i++){

        ESB_LOW_4_BYTES[i] = local_esb_addr[i][0] | (local_esb_addr[i][1]<<8) | (local_esb_addr[i][2]<<16) | (local_esb_addr[i][3]<<24);
        if(INGESB_Config.CrcMode == 0){
            ESB_CRC[i] = ESB_crc8(local_esb_addr[i], INGESB_Config.AddrLen);
        }
        else{
            ESB_CRC[i] = ESB_crc16(local_esb_addr[i], INGESB_Config.AddrLen);
        }
    }

    for(i=0; i<MAX_PIPE_NUM; i++){
        if(i<6){
            w32(Local_config.ecpt_base+0x2c+4*(2*i+0), ESB_LOW_4_BYTES[i]);
            w32(Local_config.ecpt_base+0x2c+4*(2*i+1), (first_rx_flg<<27) | 0<<26 | (1UL<<25) | (1UL<<24) | (ESB_CRC[i]<<8) | local_esb_addr[i][4]);
        }
        else{
            //The register addresses of pipe 6/7 are not contiguous with those of pipe 0–5
            w32(Local_config.ecpt_base+0x2c+4*(2*i+3), ESB_LOW_4_BYTES[i]);
            w32(Local_config.ecpt_base+0x2c+4*(2*i+4), (first_rx_flg<<27) | 0<<26 | (1UL<<25) | (1UL<<24) | (ESB_CRC[i]<<8) | local_esb_addr[i][4]);
        }
    }
    first_rx_flg = 0;
}

void ingesb_set_base_addr_0(uint8_t const *addr)
{
    memset(INGESB_Config.base_addr_0, 0, 4);
    memset(&local_esb_addr[0][1], 0, 4);
    memcpy(INGESB_Config.base_addr_0, addr, INGESB_Config.AddrLen-1);
    memcpy(&(local_esb_addr[0][1]), addr, INGESB_Config.AddrLen-1);
}

void ingesb_set_base_addr_1(uint8_t const *addr)
{
    memset(INGESB_Config.base_addr_1, 0, 4);
    memcpy(INGESB_Config.base_addr_1, addr, INGESB_Config.AddrLen-1);
    for(uint8_t i=1; i<8; i++)
    {
        memset(&local_esb_addr[i][1], 0, 4);
        memcpy(&(local_esb_addr[i][1]), addr, INGESB_Config.AddrLen-1);
    }
}

void ingesb_set_prefix(uint8_t const *addr)
{
    memcpy(INGESB_Config.addr_prefix, addr, MAX_PIPE_NUM);
    for(uint8_t i=0; i<MAX_PIPE_NUM; i++)
    {
        local_esb_addr[i][0] = INGESB_Config.addr_prefix[i];
    }
}

ingesb_status_t ingesb_set_PidMode(uint8_t mode)
{
    INGESB_CHECK_WORK_STATE();
    lle_reg->LLE_ESB_CTRL.f.esb_prx_ack_pid_mode = mode;
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_set_RetransCount(uint8_t cnt)
{
    INGESB_CHECK_WORK_STATE();
    if(cnt>15)
        cnt=15;
    INGESB_Config.RetransCount = cnt;
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_set_RetransDelay(uint16_t delay)
{
    INGESB_CHECK_WORK_STATE();
    uint16_t dly = delay;
    if(delay < 150)
        dly = 150;
    else if(delay > 1000)
        dly = 1000;
    INGESB_Config.RetransDelay = dly;
    lle_reg->LLE_ESB_TIME.f.esb_ard = dly;
    return INGESB_SUCCESS;
}



ingesb_status_t ingesb_set_phy(uint8_t phy )
{
    INGESB_CHECK_WORK_STATE();
    
    if((phy != ESB_PHY_1M) && (phy != ESB_PHY_2M))
    {
        printf("unknown phy:%d\r\n", phy);
        return INGESB_PARAM_ERROR;
    }
    else
    {
        INGESB_Config.PHY = phy;
        if(INGESB_Config.PHY == ESB_PHY_2M)
        {
            //IFS=135us for LE_2M
            lle_reg->LLE_GLB_CTRL.f.rx_fine_syncwind = 30;
            lle_reg->LLE_ESB_TIME.f.esb_ifs= 135;//0x70
            lle_reg->LLE_ESB_TIME.f.esb_ptd= 135;//0x70
            lle_reg->LLE_RF_POWDLY.f.rftx_pup_dly                       = 0x84;
            lle_reg->LLE_RF_POWDLY.f.rfrx_pup_dly                       = 0x5F;
        }
        else if(INGESB_Config.PHY == ESB_PHY_1M)
        {
            //IFS=144us for 1M phy
            lle_reg->LLE_GLB_CTRL.f.rx_fine_syncwind = 62;
            lle_reg->LLE_ESB_TIME.f.esb_ifs= 144;//0x70
            lle_reg->LLE_ESB_TIME.f.esb_ptd= 144;//0x70
            lle_reg->LLE_RF_POWDLY.f.rftx_pup_dly                       = 0x8d;
            lle_reg->LLE_RF_POWDLY.f.rfrx_pup_dly                       = 0x5F;
        }
    }
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_rf_tx_set(uint8_t enable)
{
    if(comm_mode == MODE_BLE){
        return INGESB_MODE_ERROR;
    }
    
    if(enable)
    {
        w32(INGSIMD_A_LLE_MEM0_BASE+0x0D4, 0x14105373); //1M
        w32(INGSIMD_A_LLE_MEM0_BASE+0x108, 0x14105373); //coded
        w32(INGSIMD_A_LLE_MEM0_BASE+0x13C, 0x14105374); //2M
    }
    else{
        w32(INGSIMD_A_LLE_MEM0_BASE+0x0D4, 0x14101373); //1M
        w32(INGSIMD_A_LLE_MEM0_BASE+0x108, 0x14101373); //coded
        w32(INGSIMD_A_LLE_MEM0_BASE+0x13C, 0x14101374); //2M
    }
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_set_rx_timeout(uint32_t time_out, uint8_t mode)
{
    INGESB_CHECK_WORK_STATE();
    
    if(time_out > 10000)
    {
        time_out = 10000;
    }
    INGESB_Config.TimeOut = time_out;
    INGESB_Config.TimeOutMode = mode;    
    w32(Local_config.ecpt_base+0x20, mode | (time_out<<1) | (1<<16));
    
    return INGESB_SUCCESS;
}

#ifdef ROM_PATCH_ENABLE
//void InitHook_default(INGESB_Config_t *INGESB_Config)
//{
//    lle_reg->LLE_RX_DELAY_MATCH_UNCODED.f.rx_delay_match_tgt_2m = 0xf;
//    lle_reg->LLE_RX_DELAY_MATCH_UNCODED.f.rx_delay_match_tgt_1m = 0x7;
//    if(INGESB_Config->PHY == ESB_PHY_2M)
//    {
//        //IFS=135us for LE_2M
//        lle_reg->LLE_GLB_CTRL.f.rx_fine_syncwind       = 30;
//        lle_reg->LLE_ESB_TIME.f.esb_ifs                = 135;//0x70
//        lle_reg->LLE_ESB_TIME.f.esb_ptd                = 135;//0x70
//        lle_reg->LLE_RF_POWDLY.f.rftx_pup_dly          = 0x84;
//        lle_reg->LLE_RF_POWDLY.f.rfrx_pup_dly          = 0x5F;
//    }
//    else if(INGESB_Config->PHY == ESB_PHY_1M)
//    {
//        //1M phy
//        lle_reg->LLE_GLB_CTRL.f.rx_fine_syncwind       = 62;
//        lle_reg->LLE_ESB_TIME.f.esb_ifs                = 144;//0x70
//        lle_reg->LLE_ESB_TIME.f.esb_ptd                = 144;//0x70
//        lle_reg->LLE_RF_POWDLY.f.rftx_pup_dly          = 0x8d;
//        lle_reg->LLE_RF_POWDLY.f.rfrx_pup_dly          = 0x5F;
//    }
//}

//void PTXhook_default(INGESB_Config_t *INGESB_Config, ing_esb_payload_t *payload, local_config_t *Local_config, uint8_t (*local_esb_addr)[5])
//{
//    uint16_t ESB_CRC = 0;
//    if(INGESB_Config->CrcMode == 1){
//        ESB_CRC = ESB_crc8(local_esb_addr[payload->pipe], INGESB_Config->AddrLen);
//    }
//    else if(INGESB_Config->CrcMode == 2){
//        ESB_CRC = ESB_crc16(local_esb_addr[payload->pipe], INGESB_Config->AddrLen);
//    }
//    
//    uint8_t pipe = payload->pipe;
//    uint32_t ESB_LOW_4_BYTES_tx = local_esb_addr[pipe][0] 
//                                | (local_esb_addr[pipe][1]<<8) 
//                                | (local_esb_addr[pipe][2]<<16) 
//                                | (local_esb_addr[pipe][3]<<24);
//    //cfg ecpt
//    w32(Local_config->ecpt_base+0x00, (0x1E<<26)|(INGESB_Config->RetransCount<<14)|(INGESB_Config->PHY<<2)|INGESB_Config->PHY);
//    w32(Local_config->ecpt_base+0x04, Local_config->txcont_base);
//    w32(Local_config->ecpt_base+0x08, (1UL<<31) | Local_config->rxcont_base);
//    w32(Local_config->ecpt_base+0x0c, ESB_LOW_4_BYTES_tx);
//    w32(Local_config->ecpt_base+0x10, (local_esb_addr[pipe][4]<<16) | ESB_CRC);
//    w32(Local_config->ecpt_base+0x1c, INGESB_Config->TXPOW<<24);
//    w32(Local_config->ecpt_base+0x2c, ESB_LOW_4_BYTES_tx);
//    w32(Local_config->ecpt_base+0x30, (0UL<<27) |(0UL<<26) | (1UL<<25) | (1UL<<24) | (ESB_CRC<<8) | local_esb_addr[pipe][4]);
//}

//void PRXhook_default(INGESB_Config_t *INGESB_Config, ing_esb_payload_t *payload, local_config_t *Local_config, uint8_t (*local_esb_addr)[5])
//{
//    static uint8_t first_rx_flg = 1;
//    uint16_t ESB_CRC;
//    uint8_t pipe = payload->pipe;
//    uint32_t ESB_LOW_4_BYTES = local_esb_addr[pipe][0] | (local_esb_addr[pipe][1]<<8) | (local_esb_addr[pipe][2]<<16) | (local_esb_addr[pipe][3]<<24);
//    if(INGESB_Config->CrcMode == 1){
//        ESB_CRC = ESB_crc8(local_esb_addr[pipe], INGESB_Config->AddrLen);
//    }
//    else if(INGESB_Config->CrcMode == 2){
//        ESB_CRC = ESB_crc16(local_esb_addr[pipe], INGESB_Config->AddrLen);
//    }

//    //cfg ecpt
//    w32(Local_config->ecpt_base+0x00, (0x1F<<26)|(INGESB_Config->PHY<<2)|INGESB_Config->PHY);
//    w32(Local_config->ecpt_base+0x04, Local_config->rx_tx_cont_base);
//    w32(Local_config->ecpt_base+0x08, (1UL<<31) | Local_config->rxcont_base);
//    w32(Local_config->ecpt_base+0x0c, ESB_LOW_4_BYTES);
//    w32(Local_config->ecpt_base+0x10, (local_esb_addr[pipe][4]<<16) | ESB_CRC);
//    w32(Local_config->ecpt_base+0x1c, INGESB_Config->TXPOW<<24);
//    w32(Local_config->ecpt_base+0x20, INGESB_Config->TimeOutMode | (INGESB_Config->TimeOut<<1) | (1<<16));
//    w32(Local_config->ecpt_base+0x28, INGESB_Config->TimeOut<<16);

//    if(pipe<6){
//        w32(Local_config->ecpt_base+0x2c+4*(2*pipe+0), ESB_LOW_4_BYTES);
//        w32(Local_config->ecpt_base+0x2c+4*(2*pipe+1), (first_rx_flg<<27) | 0<<26 | (1UL<<25) | (1UL<<24) | (ESB_CRC<<8) | local_esb_addr[pipe][4]);
//    }
//    else{
//        //The register addresses of pipe 6/7 are not contiguous with those of pipe 0–5
//        w32(Local_config->ecpt_base+0x2c+4*(2*pipe+3), ESB_LOW_4_BYTES);
//        w32(Local_config->ecpt_base+0x2c+4*(2*pipe+4), (first_rx_flg<<27) | 0<<26 | (1UL<<25) | (1UL<<24) | (ESB_CRC<<8) | local_esb_addr[pipe][4]);
//    }
//    
//    first_rx_flg = 0;
//}

//uint8_t GetData_default(uint32_t rx_base, ing_esb_payload_t *rxpacket)
//{
//    uint8_t tmp_pipe = 0;
//    uint8_t tmp_error = 0xff;
//    if(((r32_esb(rx_base+0x4)>>13)&0x1)==0x1)
//    {
//        if(((r32_esb(rx_base+0x8)>>2)&0xff)==0x0)
//        {
//            rxpacket->DataLen = (r32_esb(rx_base+0x4)>>4)&0xff;
//            rxpacket->rssi = (r32_esb(rx_base+0x4)>>22)&0xff;
//            rxpacket->noack = (r32_esb(rx_base+0x4)>>12)&0x1;
//            rxpacket->pid = (r32_esb(rx_base+0x4)>>14)&0x3;
//            tmp_pipe = (r32_esb(rx_base+0xC)>>24)&0xFF;
//            memcpy(rxpacket->Data, (uint8_t *)(rx_base+0x18), rxpacket->DataLen);
//            if(tmp_pipe != 0) {
//                for(uint8_t i = 0; i < 8; i++) {
//                    if(tmp_pipe & (1 << i)) {
//                        rxpacket->pipe = i;
//                        break;
//                    }
//                }
//            }
//            tmp_error = INGESB_SUCCESS;
//        }
//        else{
//            tmp_error = (r32_esb(rx_base+0x8)>>2) & 0xff;
//        }
//    }
//    else
//    {
//        tmp_error = INGESB_TIMEOUT_ERR;
//    }
//    return tmp_error;
//}

typedef struct {
    void (*InitHook)(INGESB_Config_t *INGESB_Config);
    void (*PTXHook)(INGESB_Config_t *INGESB_Config, ing_esb_payload_t *payload, local_config_t *Local_config, uint8_t (*local_esb_addr)[5]);
    void (*PRXHook)(INGESB_Config_t *INGESB_Config, ing_esb_payload_t *payload, local_config_t *Local_config, uint8_t (*local_esb_addr)[5]);
    uint8_t (*GetData)(uint32_t rx_base, ing_esb_payload_t *rxpacket);
} LLE_HookTable_t;

LLE_HookTable_t g_lle_hook = {
    .InitHook = InitHook_default,
    .PRXHook = PRXhook_default,
    .PTXHook = PTXhook_default,
    .GetData = GetData_default,
};
#endif

#ifdef ROM_PATCH_ENABLE
//ADDITIONAL_ATTRIBUTE static void LLEInit(INGESB_Config_t *INGESB_Config)
//{
//    uint8_t i;
//    uint32_t ContAddr;
//    uint32_t NextContAddr;

//    NVIC_DisableIRQ(LLE_IRQ_N_ESB);
//    lle_reg->LLE_GLB_CTRL.f.ble_ena = 0x1;
//    lle_reg->LLE_INT_MASK.f.rf_ini_int_msk = 0x0;
//    lle_reg->LLE_RF_CFG0.f.rf_rssi_addr = 0x17;
//    lle_reg->LLE_RF_CFG1.f.spi_rate = 0x1;
//    lle_reg->LLE_INT_CLR.f.rf_ini_int_clr = 0x1;//clear ini int from platform
//    lle_reg->LLE_SM_RFCTRL_MAXADDR.r = 0x20200;

//    lle_reg->LLE_RF_CFG0.f.sw_init_rf_start = 0x1;

//    //regs
//    lle_reg->LLE_GLB_CTRL.f.white_ena = INGESB_Config->WhiteEn;
//    lle_reg->LLE_INT_MASK.f.event_int_msk = 0x1;
//    lle_reg->LLE_INT_MASK.f.rxpkt_int_msk = INGESB_Config->RxPktIntEn;
//    lle_reg->LLE_INT_MASK.f.txpkt_int_msk = INGESB_Config->TxPktIntEn;
//    lle_reg->LLE_INT_MASK.f.us_time_int_msk = 0x1;
//    lle_reg->LLE_GLB_CTRL.f.rx_delay_match_ena = 0x1;

//    lle_reg->LLE_ESB_CTRL.f.esb_addr_mode = INGESB_Config->AddrLen-2;
//    lle_reg->LLE_ESB_CTRL.f.esb_crc_mode = (INGESB_Config->CrcMode>0? INGESB_Config->CrcMode-1 : 0);
//    lle_reg->LLE_ESB_CTRL.f.esb_trans_order = INGESB_Config->TransOrder;
//    lle_reg->LLE_ESB_CTRL.f.esb_payload_len_mode = INGESB_Config->PayloadLenMode;
//    lle_reg->LLE_ESB_CTRL.f.esb_prx_ack_pid_mode = INGESB_Config->PidMode;
//    lle_reg->LLE_ESB_CTRL.f.esb_noack_mode = INGESB_Config->NoAckMode;
//    lle_reg->LLE_ESB_CTRL.f.esb_crc_en = (INGESB_Config->CrcMode != 0);

//    //ecpt
//    w32(Local_config.ecpt_base+0x4 , Local_config.txcont_base);
//    w32(Local_config.ecpt_base+0x8 , (1UL<<31) | Local_config.rxcont_base);
//    w32(Local_config.ecpt_base+0x14, (INGESB_Config->WhiteIdx&0x3f)<<8);
//    w32(Local_config.ecpt_base+0x1c, (INGESB_Config->TXPOW<<24)|0x7f);
//    w32(Local_config.ecpt_base+0x20, INGESB_Config->TimeOutMode | (INGESB_Config->TimeOut<<1) | (1<<16));
//    w32(Local_config.ecpt_base+0x28, 0xffff0000);

//    if(g_lle_hook.InitHook)
//    {
//        g_lle_hook.InitHook(INGESB_Config);
//    }

//    for(i=0; i<MAX_PIPE_NUM; i++){
//        w32(Local_config.ecpt_base+0x78+4*i, Local_config.rx_tx_cont_base+(ING_ESB_MAX_ACK_PAYLOAD_LEN + TX_CONT_OFFSET)*i);
//    }
//    
//    ContAddr = Local_config.rx_tx_cont_base;
//    for(i=0; i<MAX_PIPE_NUM; i++){
//        NextContAddr = ContAddr + (ING_ESB_MAX_ACK_PAYLOAD_LEN + TX_CONT_OFFSET);
//        w32(ContAddr+0x0, NextContAddr);
//        w32(ContAddr+0x4, 1<<13);
//        w32(ContAddr+0x8, 0x00000000);
//        ContAddr = NextContAddr;
//    }

//    while(lle_reg->LLE_ORIGINT_STAT.f.rf_ini_orig_int_stat == 0x0);
//    lle_reg->LLE_INT_CLR.f.rf_ini_int_clr = 0x1;
//    
//    ESB_LLE_SPI_WRITE(0x22, (INGESB_Config->Channel<<2)|0x1);

//    //RX threathod value for 20
//    ESB_LLE_SPI_WRITE(0x3B, ((70<<8)|66)); //1.8%
//NVIC_ClearPendingIRQ(LLE_IRQ_N_ESB);
//NVIC_EnableIRQ(LLE_IRQ_N_ESB);
//}
#else
ADDITIONAL_ATTRIBUTE static void LLEInit(INGESB_Config_t *INGESB_Config)
{
    uint8_t i;
    uint32_t ContAddr;
    uint32_t NextContAddr;

    NVIC_DisableIRQ(LLE_IRQ_N_ESB);
    lle_reg->LLE_GLB_CTRL.f.ble_ena = 0x1;
    lle_reg->LLE_INT_MASK.f.rf_ini_int_msk = 0x0;
    lle_reg->LLE_RF_CFG0.f.rf_rssi_addr = 0x17;
    lle_reg->LLE_RF_CFG1.f.spi_rate = 0x1;
    lle_reg->LLE_INT_CLR.f.rf_ini_int_clr = 0x1;//clear ini int from platform
    lle_reg->LLE_SM_RFCTRL_MAXADDR.r = 0x20200;

    lle_reg->LLE_RF_CFG0.f.sw_init_rf_start = 0x1;

    //regs
    lle_reg->LLE_GLB_CTRL.f.white_ena = INGESB_Config->WhiteEn;
    lle_reg->LLE_INT_MASK.f.event_int_msk = 0x1;
    lle_reg->LLE_INT_MASK.f.rxpkt_int_msk = INGESB_Config->RxPktIntEn;
    lle_reg->LLE_INT_MASK.f.txpkt_int_msk = INGESB_Config->TxPktIntEn;
    lle_reg->LLE_INT_MASK.f.us_time_int_msk = 0x1;
    lle_reg->LLE_GLB_CTRL.f.rx_delay_match_ena = 0x1;

    lle_reg->LLE_ESB_CTRL.f.esb_addr_mode = INGESB_Config->AddrLen-2;
    lle_reg->LLE_ESB_CTRL.f.esb_crc_mode = (INGESB_Config->CrcMode>0? INGESB_Config->CrcMode-1 : 0);
    lle_reg->LLE_ESB_CTRL.f.esb_trans_order = INGESB_Config->TransOrder;
    lle_reg->LLE_ESB_CTRL.f.esb_payload_len_mode = INGESB_Config->PayloadLenMode;
    lle_reg->LLE_ESB_CTRL.f.esb_prx_ack_pid_mode = INGESB_Config->PidMode;
    lle_reg->LLE_ESB_CTRL.f.esb_noack_mode = INGESB_Config->NoAckMode;
    lle_reg->LLE_ESB_CTRL.f.esb_crc_en = (INGESB_Config->CrcMode != 0);
    lle_reg->LLE_ESB_TIME.f.esb_ard = INGESB_Config->RetransDelay;

    //ecpt
    w32(Local_config.ecpt_base+0x4 , Local_config.txcont_base);
    w32(Local_config.ecpt_base+0x8 , (1UL<<31) | Local_config.rxcont_base);
    w32(Local_config.ecpt_base+0x14, (INGESB_Config->WhiteIdx&0x3f)<<8);
    w32(Local_config.ecpt_base+0x1c, (INGESB_Config->TXPOW<<24)|0x7f);
    w32(Local_config.ecpt_base+0x20, INGESB_Config->TimeOutMode | (INGESB_Config->TimeOut<<1) | (1<<16));
    w32(Local_config.ecpt_base+0x28, 0xffff0000);

    lle_reg->LLE_RX_DELAY_MATCH_UNCODED.f.rx_delay_match_tgt_2m = 0xf;
    lle_reg->LLE_RX_DELAY_MATCH_UNCODED.f.rx_delay_match_tgt_1m = 0x7;
    if(INGESB_Config->PHY == ESB_PHY_2M)
    {
        //IFS=135us for LE_2M
        lle_reg->LLE_GLB_CTRL.f.rx_fine_syncwind = 30;
        lle_reg->LLE_ESB_TIME.f.esb_ifs= 135;//0x70
        lle_reg->LLE_ESB_TIME.f.esb_ptd= 135;//0x70
        lle_reg->LLE_RF_POWDLY.f.rftx_pup_dly                       = 0x84;
        lle_reg->LLE_RF_POWDLY.f.rfrx_pup_dly                       = 0x5F;
    }
    else if(INGESB_Config->PHY == ESB_PHY_1M)
    {
        //1M phy
        lle_reg->LLE_GLB_CTRL.f.rx_fine_syncwind = 62;
        lle_reg->LLE_ESB_TIME.f.esb_ifs= 144;//0x70
        lle_reg->LLE_ESB_TIME.f.esb_ptd= 144;//0x70
        lle_reg->LLE_RF_POWDLY.f.rftx_pup_dly                       = 0x8d;
        lle_reg->LLE_RF_POWDLY.f.rfrx_pup_dly                       = 0x5F;
    }

    for(i=0; i<MAX_PIPE_NUM; i++){
        w32(Local_config.ecpt_base+0x78+4*i, Local_config.rx_tx_cont_base+(ING_ESB_MAX_ACK_PAYLOAD_LEN + TX_CONT_OFFSET)*i);
    }

    while(lle_reg->LLE_ORIGINT_STAT.f.rf_ini_orig_int_stat == 0x0);
    lle_reg->LLE_INT_CLR.f.rf_ini_int_clr = 0x1;
    
    ESB_LLE_SPI_WRITE(0x22, (INGESB_Config->Channel<<2)|0x1);

    //RX threathod value for 20
    ESB_LLE_SPI_WRITE(0x3B, ((70<<8)|66)); //1.8%
NVIC_ClearPendingIRQ(LLE_IRQ_N_ESB);
NVIC_EnableIRQ(LLE_IRQ_N_ESB);
}
#endif

#ifdef LE_DEBUG_IO
void LE_DEBUG(void)
{
    sys_ctrl_reg->cgu_cfg3.f.apb_clk_gpio0_gate = 0x1;
    sys_ctrl_reg->cgu_cfg3.f.apb_clk_gpio1_gate = 0x1;
    sys_ctrl_reg->cgu_cfg3.f.apb_clk_iomux_gate = 0x1;
    sys_ctrl_reg->dbg_cfg_reg.f.dbg_en_clk      = 0x1;
    sys_ctrl_reg->dbg_cfg_reg.f.dbg_sel_clk     = 0x2;  //LLE
    sys_ctrl_reg->dbg_cfg_reg.f.dbg_en_data     = 0x1;
    sys_ctrl_reg->dbg_cfg_reg.f.dbg_sel_data    = 0x2;  //LLE
    sys_ctrl_reg->dbg_cfg_reg.f.dbg_swap        = 0x0;
//    lle_reg->LLE_GLB_CTRL.f.white_ena           = 0x1;
    lle_reg->LLE_DBG_CTRL.f.dbg_en              = 0x1;
    lle_reg->LLE_DBG_CTRL.f.dbg_en_clk          = 0x1;
    lle_reg->LLE_DBG_CTRL.f.dbg_sel             = 0x0; //0x1A;
    SetGPIOFuncSel(18, IOMUXFuncSel_dbg);  //tx_data
    SetGPIOFuncSel(19, IOMUXFuncSel_dbg);  //tx_on
    SetGPIOFuncSel(20, IOMUXFuncSel_dbg);  //rx_data
    SetGPIOFuncSel(21, IOMUXFuncSel_dbg);  //rx_clk
    SetGPIOFuncSel(22, IOMUXFuncSel_dbg);  //rx_accmatch
    SetGPIOFuncSel(23, IOMUXFuncSel_dbg);  //rx_on

//    SetGPIOFuncSel(25, IOMUXFuncSel_dbg);  //spi_MISO
//    SetGPIOFuncSel(26, IOMUXFuncSel_dbg);  //spi_MOSI
//    SetGPIOFuncSel(27, IOMUXFuncSel_dbg);  //spi_sclk
//    SetGPIOFuncSel(28, IOMUXFuncSel_dbg);  //spi_csn
//    lle_reg->LLE_INT_MASK.f.err_int_msk = 0x1; // Error interrupt open
}
#endif

ADDITIONAL_ATTRIBUTE void ESB_SetCont_rx_int(uint8_t *data, uint8_t len)
{
    if(len > ING_ESB_MAX_PTX_PAYLOAD_LEN)
        len = ING_ESB_MAX_PTX_PAYLOAD_LEN;
    
    memcpy((uint8_t *)(Local_config.txcont_base+0x1c), data, len);
}


#ifndef ROM_PATCH_ENABLE
ADDITIONAL_ATTRIBUTE void CalTime(uint32_t Delay, uint32_t *BaseLSB, uint8_t *BaseHSB, uint32_t *Sub)
{
    uint32_t NowBaseLSB;
    if(Delay<*Sub){
        *Sub = *Sub-Delay;
    }
    else if(Delay>=*Sub){
        NowBaseLSB = *BaseLSB;
        *BaseLSB = *BaseLSB+((Delay-*Sub)/625)+1;
        *Sub = 625-((Delay-*Sub)%625);
        if(*BaseLSB < NowBaseLSB){
        *BaseHSB = (*BaseHSB) + 1;
        }
    }
}

ADDITIONAL_ATTRIBUTE void ESB_StartEvent(uint32_t dealy, uint32_t ecpt_base)
{
    uint32_t EventBaseLSB;
    uint8_t  EventBaseHSB;
    uint32_t EventSub;
    uint32_t primask = esb_irq_save();
    //start event
    aon2_ctrl_reg->TBCU_CTRL.f.tbcu_cnt_lock = 0x1;
    while(aon2_ctrl_reg->TBCU_CTRL.f.tbcu_cnt_lock == 0x1);
    
    EventBaseHSB = aon2_ctrl_reg->LLE_TBCU_LOCK_BASETSCNT_HSB.f.bts_lock_cnt_hsb;
    EventBaseLSB = aon2_ctrl_reg->LLE_TBCU_LOCK_BASETSCNT_LSB.r;
    EventSub = aon2_ctrl_reg->LLE_TBCU_LOCK_SUBTSCNT.f.sts_lock_cnt;
    lle_reg->LLE_ECPT_LOC_0.r = ecpt_base;
    
//    CalTime(175,&EventBaseLSB,&EventBaseHSB,&EventSub);
    CalTime(dealy,&EventBaseLSB,&EventBaseHSB,&EventSub);

    lle_reg->LLE_ECPT_CARRY_TIME_L_0.r = EventBaseLSB;
    lle_reg->LLE_ECPT_CARRY_TIME_H_0.f.evt_carry_base_time_h_0 = EventBaseHSB;
    w32(ecpt_base+0x24, (625-EventSub)<<16);
    lle_reg->LLE_ECPT_START_0.f.evt_start_0 = 0x1;
    esb_irq_restore(primask);
}


static uint8_t ESB_crc8(uint8_t* addr, uint32_t num)
{
    uint8_t init = 0xff;
    uint8_t poly = 0x07;
    uint8_t  data;
    uint8_t  crc = init;
    int i;
    for (; num > 0; num--) {
        data = addr[num-1];//MSB byte first
        crc = crc ^ data;
        for (i = 0; i < 8; i++) {
            if (crc & 0x80) {
                crc = (crc << 1) ^ poly;
            } else {
                crc <<= 1;
            }
        }
    }
    return (crc);
}

static uint16_t ESB_crc16(uint8_t* addr, uint32_t num)
{
    uint16_t  data;
    uint16_t  crc = 0xffff;
    uint16_t  poly = 0x1021;
    int i;
    for (; num > 0; num--) {
        data = addr[num - 1];//MSB byte first
        crc = crc ^ (data << 8);
        for (i = 0; i < 8; i++) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ poly;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

ADDITIONAL_ATTRIBUTE void ESB_SetCont(ingesb_work_mode_t mode, ing_esb_payload_t *payload, local_config_t *config)
{
    if(payload == NULL || config == NULL)
    {
        printf("SetCont param error\r\n");
        return;
    }    

    if(payload->DataLen > ING_ESB_MAX_PTX_PAYLOAD_LEN){
        payload->DataLen = ING_ESB_MAX_PTX_PAYLOAD_LEN;
    }

    if(mode == MODE_PTX){
        uint32_t ContAddr;
        uint32_t NextContAddr;
        {
            ContAddr = config->txcont_base;
            NextContAddr = ContAddr + ING_ESB_MAX_PTX_PAYLOAD_LEN +TX_CONT_OFFSET;

            w32(ContAddr+0x0, NextContAddr);
            w32(ContAddr+0x4, (payload->noack<<26) | (payload->pid<<24) | 1<<13 |payload->DataLen<<4);//note the bit13 is END bit
            w32(ContAddr+0x8, 0x00000000);
            memcpy((uint8_t *)(ContAddr+0xc), payload->Data, payload->DataLen);

            ContAddr = config->rxcont_base;
            NextContAddr = ContAddr+ING_ESB_MAX_ACK_PAYLOAD_LEN+RX_CONT_OFFSET;//word align
            w32(ContAddr+0x0, (1<<31) | NextContAddr);
            w32(ContAddr+0x4, 0x0000000f);
            w32(ContAddr+0x8, 0x00000000);
            w32(ContAddr+0xc, 0x00000000);
        }
    }
    else
    {
        {
            uint32_t ContAddr;
            uint32_t NextContAddr;
            
            ContAddr = config->rx_tx_cont_base + (ING_ESB_MAX_ACK_PAYLOAD_LEN + TX_CONT_OFFSET)*payload->pipe;

            NextContAddr = ContAddr + (ING_ESB_MAX_ACK_PAYLOAD_LEN + TX_CONT_OFFSET)*(payload->pipe+1);
            w32(ContAddr+0x0, NextContAddr);
            w32(ContAddr+0x4, (payload->noack<<26) | (payload->pid<<24) | 1<<13 |payload->DataLen<<4);
            w32(ContAddr+0x8, 0x00000000);
            memcpy((uint8_t *)(ContAddr+0xc), payload->Data, payload->DataLen);

            ContAddr = config->rxcont_base;
            NextContAddr = ContAddr+ RX_CONT_OFFSET + ING_ESB_MAX_PTX_PAYLOAD_LEN;//word align
            w32(ContAddr+0x0, (1<<31) | NextContAddr);
            w32(ContAddr+0x4, 0x0000000f);
            w32(ContAddr+0x8, 0x00000000);
            w32(ContAddr+0xc, 0x00000000);
        }
    }
}
#endif

#ifdef ROM_PATCH_ENABLE
ingesb_status_t ingesb_start_tx(ing_esb_payload_t payload)
{
    INGESB_CHECK_WORK_STATE();

    ingesb_state = INGESB_STATE_TX;

    if(g_lle_hook.PTXHook)
    {
        g_lle_hook.PTXHook(&INGESB_Config, &payload, &Local_config, local_esb_addr);
    }

    ESB_SetCont(MODE_PTX, &payload, &Local_config);

    ESB_StartEvent(175, Local_config.ecpt_base);
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_start_rx(ing_esb_payload_t payload)
{
    INGESB_CHECK_WORK_STATE();

    ingesb_state = INGESB_STATE_RX;

    if(g_lle_hook.PRXHook)
    {
        g_lle_hook.PRXHook(&INGESB_Config, &payload, &Local_config, local_esb_addr);
    }

    ESB_SetCont(MODE_PRX, &payload, &Local_config);

    ESB_StartEvent(175, Local_config.ecpt_base);

    lle_reg->LLE_TBCU_CNT_LOCK.f.tbcu_slp_cnt_lock = 0x1;
    while(lle_reg->LLE_TBCU_CNT_LOCK.f.tbcu_slp_cnt_stable == 0);
    lle_reg->LLE_TBCU_CNT_LOCK.f.tbcu_slp_cnt_stable = 0;

    w32(Local_config.rxcont_base+0x4, 0x0000200f);
    return INGESB_SUCCESS;
}
#else

ingesb_status_t ingesb_start_tx(ing_esb_payload_t payload)
{
    INGESB_CHECK_WORK_STATE();

    ingesb_state = INGESB_STATE_TX;

    if(payload.DataLen > ING_ESB_MAX_PTX_PAYLOAD_LEN){
        payload.DataLen = ING_ESB_MAX_PTX_PAYLOAD_LEN;
    }

    uint16_t ESB_CRC = 0;
    if(INGESB_Config.CrcMode == 1){
        ESB_CRC = ESB_crc8(local_esb_addr[payload.pipe], INGESB_Config.AddrLen);
    }
    else if(INGESB_Config.CrcMode == 2){
        ESB_CRC = ESB_crc16(local_esb_addr[payload.pipe], INGESB_Config.AddrLen);
    }
    
    uint8_t pipe = payload.pipe;
    uint32_t ESB_LOW_4_BYTES_tx = local_esb_addr[pipe][0] 
                                | (local_esb_addr[pipe][1]<<8) 
                                | (local_esb_addr[pipe][2]<<16) 
                                | (local_esb_addr[pipe][3]<<24);
    //cfg ecpt
    w32(Local_config.ecpt_base+0x00, (0x1E<<26)|(INGESB_Config.RetransCount<<14)|(INGESB_Config.PHY<<2)|INGESB_Config.PHY);
    w32(Local_config.ecpt_base+0x04, Local_config.txcont_base);
    w32(Local_config.ecpt_base+0x08, (1UL<<31) | Local_config.rxcont_base);
    w32(Local_config.ecpt_base+0x0c, ESB_LOW_4_BYTES_tx);
    w32(Local_config.ecpt_base+0x10, (local_esb_addr[pipe][4]<<16) | ESB_CRC);
    w32(Local_config.ecpt_base+0x1c, INGESB_Config.TXPOW<<24);
    w32(Local_config.ecpt_base+0x2c, ESB_LOW_4_BYTES_tx);
    w32(Local_config.ecpt_base+0x30, (0UL<<27) |(0UL<<26) | (1UL<<25) | (1UL<<24) | (ESB_CRC<<8) | local_esb_addr[pipe][4]);


    ESB_SetCont(MODE_PTX, &payload, &Local_config);

    ESB_StartEvent(780, Local_config.ecpt_base);
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_start_rx(ing_esb_payload_t payload)
{
    INGESB_CHECK_WORK_STATE();

    static uint8_t first_rx_flg = 1;
    uint16_t ESB_CRC;

    ingesb_state = INGESB_STATE_RX;

    if(payload.DataLen > ING_ESB_MAX_ACK_PAYLOAD_LEN){
        payload.DataLen = ING_ESB_MAX_ACK_PAYLOAD_LEN;
    }

    uint8_t pipe = payload.pipe;
    uint32_t ESB_LOW_4_BYTES = local_esb_addr[pipe][0] | (local_esb_addr[pipe][1]<<8) | (local_esb_addr[pipe][2]<<16) | (local_esb_addr[pipe][3]<<24);
    if(INGESB_Config.CrcMode == 1){
        ESB_CRC = ESB_crc8(local_esb_addr[pipe], INGESB_Config.AddrLen);
    }
    else if(INGESB_Config.CrcMode == 2){
        ESB_CRC = ESB_crc16(local_esb_addr[pipe], INGESB_Config.AddrLen);
    }

    //cfg ecpt
    w32(Local_config.ecpt_base+0x00, (0x1F<<26)|(INGESB_Config.PHY<<2)|INGESB_Config.PHY);
    w32(Local_config.ecpt_base+0x04, Local_config.rx_tx_cont_base);
    w32(Local_config.ecpt_base+0x08, (1UL<<31) | Local_config.rxcont_base);
    w32(Local_config.ecpt_base+0x0c, ESB_LOW_4_BYTES);
    w32(Local_config.ecpt_base+0x10, (local_esb_addr[pipe][4]<<16) | ESB_CRC);
    w32(Local_config.ecpt_base+0x1c, INGESB_Config.TXPOW<<24);
    w32(Local_config.ecpt_base+0x20, INGESB_Config.TimeOutMode | (INGESB_Config.TimeOut<<1) | (1<<16));
    w32(Local_config.ecpt_base+0x28, INGESB_Config.TimeOut<<16);

    if(pipe<6){
        w32(Local_config.ecpt_base+0x2c+4*(2*pipe+0), ESB_LOW_4_BYTES);
        w32(Local_config.ecpt_base+0x2c+4*(2*pipe+1), (first_rx_flg<<27) | 0<<26 | (1UL<<25) | (1UL<<24) | (ESB_CRC<<8) | local_esb_addr[pipe][4]);
    }
    else{
        //The register addresses of pipe 6/7 are not contiguous with those of pipe 0–5
        w32(Local_config.ecpt_base+0x2c+4*(2*pipe+3), ESB_LOW_4_BYTES);
        w32(Local_config.ecpt_base+0x2c+4*(2*pipe+4), (first_rx_flg<<27) | 0<<26 | (1UL<<25) | (1UL<<24) | (ESB_CRC<<8) | local_esb_addr[pipe][4]);
    }
    
    first_rx_flg = 0;

    ESB_SetCont(MODE_PRX, &payload, &Local_config);

    ESB_StartEvent(200, Local_config.ecpt_base);
    return INGESB_SUCCESS;
}
#endif

ADDITIONAL_ATTRIBUTE void ingesb_lle_init(void)
{
    uint8_t i;

    sys_ctrl_reg->cgu_cfg2.f.ahb_clk_lle_gate = 0x1;//open esb hclk
#ifdef LE_DEBUG_IO
    LE_DEBUG();
#endif
#ifdef ROM_PATCH_ENABLE
    LLEInit_default(&INGESB_Config, &Local_config, g_lle_hook.InitHook);
#else
    LLEInit(&INGESB_Config);
#endif
    ingesb_state = INGESB_STATE_IDLE;
}

#ifdef ROM_PATCH_ENABLE
ADDITIONAL_ATTRIBUTE ingesb_status_t ingesb_get_rx_data(ing_esb_payload_t *rxpacket)
{
    uint8_t tmp_pipe = 0;
    uint8_t tmp_error = 0xff;
    if(g_lle_hook.GetData)
    {
        tmp_error = g_lle_hook.GetData(Local_config.rxcont_base, rxpacket);
    }
    return tmp_error;
}
#else
ADDITIONAL_ATTRIBUTE ingesb_status_t ingesb_get_rx_data(ing_esb_payload_t *rxpacket)
{
    uint8_t tmp_pipe = 0;
    uint8_t tmp_error = 0xff;
    uint32_t tmp_rx_base_4 = r32_esb(Local_config.rxcont_base+0x4);
    uint8_t tmp_rx_base_8_8bit = (r32_esb(Local_config.rxcont_base+0x8)>>2)&0xff;
    if(((tmp_rx_base_4>>13)&0x1)==0x1)
    {
        if(tmp_rx_base_8_8bit==0x0)
        {
            rxpacket->DataLen = (tmp_rx_base_4>>4)&0xff;
            rxpacket->rssi = (tmp_rx_base_4>>22)&0xff;
            rxpacket->noack = (tmp_rx_base_4>>12)&0x1;
            rxpacket->pid = (tmp_rx_base_4>>14)&0x3;
            tmp_pipe = (r32_esb(Local_config.rxcont_base+0xC)>>24)&0xFF;
            memcpy(rxpacket->Data, (uint8_t *)(Local_config.rxcont_base+0x18), rxpacket->DataLen);
            if(tmp_pipe != 0) {
                for(uint8_t i = 0; i < 8; i++) {
                    if(tmp_pipe & (1 << i)) {
                        rxpacket->pipe = i;
                        break;
                    }
                }
            }
            tmp_error = INGESB_SUCCESS;
        }
        else{
            tmp_error = tmp_rx_base_8_8bit;
        }
    }
    else
    {
        tmp_error = INGESB_TIMEOUT_ERR;
    }
    return tmp_error;
}
#endif


ADDITIONAL_ATTRIBUTE ingesb_status_t ingesb_get_rx_state(void)
{
    uint8_t tmp_error = 0xff;
    
    if(((r32_esb(Local_config.rxcont_base+0x4))&0xf)==0)
    {
        tmp_error = INGESB_SUCCESS;
    }
    else
    {
        tmp_error = INGESB_TIMEOUT_ERR;
    }
    return tmp_error;
}
static Callback_ST ingesb_callback;
void ingesb_set_irq_callback(ingesb_callback_type_t type, f_ingesb_cb f)
{
    switch (type){
        case INGESB_CB_EVENT:
            ingesb_callback.event_callback = f;
            break;
        case INGESB_CB_RX:
            ingesb_callback.rx_callback = f;
            break;
        case INGESB_CB_TX:
            ingesb_callback.tx_callback = f;
            break;
        default:
            printf("wrong type:%d\r\n", type);
            break;
    }
}

ADDITIONAL_ATTRIBUTE static int mode_esb_ble_isr(void)
{
    int ret = ING_ESB_ERROR;
    
    if(lle_reg->LLE_MASKINT_STAT.f.rxpkt_int_stat == 0x1){
        lle_reg->LLE_INT_CLR.f.rxpkt_int_clr = 0x1;
        if(ingesb_callback.rx_callback)
            ingesb_callback.rx_callback();
        ret = ING_ESB_OK;
    }
    if(lle_reg->LLE_MASKINT_STAT.f.txpkt_int_stat == 0x1){
        lle_reg->LLE_INT_CLR.f.txpkt_int_clr = 0x1;
        if(ingesb_callback.tx_callback)
            ingesb_callback.tx_callback();
        ret = ING_ESB_OK;
    }
    if(lle_reg->LLE_MASKINT_STAT.f.event_int_stat == 0x1){
        lle_reg->LLE_ECPT_LOC_0.r = 0;
        ingesb_state = INGESB_STATE_IDLE;
        lle_reg->LLE_INT_CLR.f.event_int_clr = 0x1;
        if(ingesb_callback.event_callback)
            ingesb_callback.event_callback();
        ret = ING_ESB_OK;
    }

    return ret;
}


static void ingesb_rst(void)
{
    volatile int i;

    sys_ctrl_reg->rstu_cfg0.f.hrstn_lle_sw = 0x0;
    sys_ctrl_reg->sys_ctrl_0.f.reg_rstn_rf_soft = 0x0;
    lle_reg->LLE_SOFT_RST.f.lle_main_soft_rst = 0x1;
    sys_ctrl_reg->rstu_cfg1.f.reg_rstn_lle_domain_soft =0x0;
    for (i = 0; i < 80; i++) {
        __asm("nop");
    }
    sys_ctrl_reg->rstu_cfg0.f.hrstn_lle_sw = 0x1;
    sys_ctrl_reg->sys_ctrl_0.f.reg_rstn_rf_soft = 0x1;
    sys_ctrl_reg->rstu_cfg1.f.reg_rstn_lle_domain_soft =0x1;
}

ADDITIONAL_ATTRIBUTE void ingesb_rf_stop(void)
{
    uint32_t primask = esb_irq_save();

    w32(0x40110004, 0x10);
    ESB_LLE_SPI_WRITE(0x14, 0x1013);
    lle_reg->LLE_ECPT_LOC_0.r = 0;

    ingesb_state = INGESB_STATE_IDLE;

    w32(0x40110050, (0x2101| (INGESB_Config.RxPktIntEn<<2) | (INGESB_Config.TxPktIntEn<<1)))
    w32(0x40110078, 0xf0007);
    w32(0x40110214, 0x6148);
    w32(0x40110400, 0x1700a0);
    w32(0x40110404, 0x1);
    
    uint8_t crc = INGESB_Config.CrcMode;
    
    uint32_t reg = 0;
    reg |= (INGESB_Config.AddrLen - 2);
    reg |= ((crc > 0 ? crc - 1 : 0) << 2);
    reg |= (INGESB_Config.TransOrder << 3);
    reg |= (INGESB_Config.PayloadLenMode << 4);
    reg |= ((crc > 0) << 5);
    reg |= (INGESB_Config.PidMode << 15);
    reg |= (INGESB_Config.NoAckMode << 16);
    w32(0x40110704, reg);
    
    if(INGESB_Config.PHY == ESB_PHY_1M)
    {
        w32(0x40110000, 0x603e202d | INGESB_Config.WhiteEn<<4);
        w32(0x40110708, 0x9000090 | INGESB_Config.RetransDelay<<8);//0x900c890
        w32(0x4011041c, 0x25f28d);
    }
    else if(INGESB_Config.PHY == ESB_PHY_2M)
    {
        w32(0x40110000, 0x601e202d | INGESB_Config.WhiteEn<<4);
        w32(0x40110708, 0x8700087 | INGESB_Config.RetransDelay<<8);//0x870c887
        w32(0x4011041c, 0x25f284);
    }
    NVIC_ClearPendingIRQ(12);
    w32(0x4011005C, 0xffffffff);//clear all LLE interrupt
    
    esb_irq_restore(primask);
}

ADDITIONAL_ATTRIBUTE void ingesb_slave_stop_ack(void)
{
    sys_ctrl_reg->rstu_cfg1.f.rstn_lle_rfctrl_sw = 0;
    lle_reg->LLE_SOFT_RST.f.conn_tmit = 1;
//    sys_ctrl_reg->rstu_cfg1.f.rstn_lle_rfctrl_sw = 1;
}

ADDITIONAL_ATTRIBUTE void esb_init_dual_mode()
{
#if(KEIL == 1)
    extern uint32_t __Vectors;
    SCB->VTOR = (uint32_t)&__Vectors;
#else
    extern uint32_t __isr_vector;
    SCB->VTOR = (uint32_t)&__isr_vector;
#endif
}

void ingesb_set_parameter(INGESB_Config_t *config)
{
    uint8_t i = 0;
    INGESB_Config.Mode            = config->Mode;
    INGESB_Config.PHY             = config->PHY;
    INGESB_Config.AddrLen         = config->AddrLen;
    INGESB_Config.CrcMode         = config->CrcMode;
    INGESB_Config.PayloadLenMode  = config->PayloadLenMode;
    INGESB_Config.NoAckMode       = config->NoAckMode;
    INGESB_Config.TXPOW           = config->TXPOW;
    INGESB_Config.PidMode         = config->PidMode;
    INGESB_Config.WhiteEn         = config->WhiteEn;
    INGESB_Config.WhiteIdx        = config->WhiteIdx;
    INGESB_Config.TransOrder      = config->TransOrder;
    INGESB_Config.RetransCount    = config->RetransCount;
    INGESB_Config.RetransDelay    = config->RetransDelay;
    INGESB_Config.Channel         = config->Channel;
    INGESB_Config.TimeOut         = config->TimeOut;
    INGESB_Config.TimeOutMode     = config->TimeOutMode;
    INGESB_Config.RxPktIntEn      = config->RxPktIntEn;
    INGESB_Config.TxPktIntEn      = config->TxPktIntEn;
    
    memcpy(INGESB_Config.base_addr_0, config->base_addr_0, 4);
    memcpy(INGESB_Config.base_addr_1, config->base_addr_1, 4);
    memcpy(INGESB_Config.addr_prefix, config->addr_prefix, MAX_PIPE_NUM);


    memcpy(&(local_esb_addr[0][1]), config->base_addr_0, 4);
    local_esb_addr[0][0] = config->addr_prefix[0];
    for(i=1; i<8; i++)
    {
        memcpy(&(local_esb_addr[i][1]), config->base_addr_1, 4);
        local_esb_addr[i][0] = config->addr_prefix[i];
    }
    Local_config.pipe_num = MAX_PIPE_NUM;
    Local_config.tx_payload_mtu = ING_ESB_MAX_PTX_PAYLOAD_LEN;
    Local_config.rx_payload_mtu = ING_ESB_MAX_ACK_PAYLOAD_LEN;
}
static uint32_t reg_backup[20] = {0};
static volatile uint8_t s_esb_need_restore = 0;

void ingesb_set_need_restore(uint8_t need)
{
    s_esb_need_restore = need ? 1u : 0u;
}

uint8_t ingesb_get_need_restore(void)
{
    return s_esb_need_restore;
}

void ingesb_invalidate_em_ptrs(void)
{
    p_ecpt = NULL;
    p_txcont = NULL;
    p_rxcont = NULL;
    p_rx_txcont = NULL;
    Local_config.ecpt_base = 0;
    Local_config.txcont_base = 0;
    Local_config.rxcont_base = 0;
    Local_config.rx_tx_cont_base = 0;
}

ADDITIONAL_ATTRIBUTE static int ingesb_malloc_cont_mem(void)
{
    uint8_t alloc_ecpt = 0, alloc_tx = 0, alloc_rx = 0, alloc_rx_tx = 0;

    if (p_ecpt == NULL) {
        p_ecpt = ll_malloc(0x99 * sizeof(uint32_t));
        alloc_ecpt = (p_ecpt != NULL);
    }
    if (p_txcont == NULL) {
        p_txcont = ll_malloc(ING_ESB_MAX_PTX_PAYLOAD_LEN + TX_CONT_OFFSET + 4);
        alloc_tx = (p_txcont != NULL);
    }
    if (p_rxcont == NULL) {
        p_rxcont = ll_malloc(ING_ESB_MAX_PTX_PAYLOAD_LEN + RX_CONT_OFFSET + 4);
        alloc_rx = (p_rxcont != NULL);
    }
    if (p_rx_txcont == NULL) {
        p_rx_txcont = ll_malloc(MAX_PIPE_NUM*(ING_ESB_MAX_ACK_PAYLOAD_LEN + TX_CONT_OFFSET + 4));
        alloc_rx_tx = (p_rx_txcont != NULL);
    }
    if(!p_ecpt || !p_txcont || !p_rxcont || !p_rx_txcont)
    {
        printf("[ERROR]ESB Malloc Fail, not enough space\n");
        if (alloc_ecpt)  { ll_free(p_ecpt);      p_ecpt = NULL; }
        if (alloc_tx)    { ll_free(p_txcont);    p_txcont = NULL; }
        if (alloc_rx)    { ll_free(p_rxcont);    p_rxcont = NULL; }
        if (alloc_rx_tx) { ll_free(p_rx_txcont); p_rx_txcont = NULL; }
        Local_config.ecpt_base = 0;
        Local_config.txcont_base = 0;
        Local_config.rxcont_base = 0;
        Local_config.rx_tx_cont_base = 0;
        return -1;
    }

    Local_config.ecpt_base = (uint32_t)p_ecpt;
    Local_config.txcont_base = (uint32_t)p_txcont;
    Local_config.rxcont_base = (uint32_t)p_rxcont;
    Local_config.rx_tx_cont_base = (uint32_t)p_rx_txcont;
    return 0;
}

static int comm_esb_start(void)
{
    int index = 0;
    #define USE_REG(reg)  reg_backup[index++] = lle_reg->reg.r
        USE_REG(LLE_GLB_CTRL);
        USE_REG(LLE_INT_MASK);
        USE_REG(LLE_RF_CFG0);
        USE_REG(LLE_RF_CFG1);
        USE_REG(LLE_RF_CFG2);
        USE_REG(LLE_RF_CFG3);
        USE_REG(LLE_DBG_CTRL);
    #undef  USE_REG

    if (ingesb_malloc_cont_mem() != 0)
        return -1;

    ingesb_rst();
    ingesb_lle_init();
    return 0;
}

void comm_esb_stop(void)
{
    lle_reg->LLE_ECPT_LOC_0.r = 0;
    lle_reg->LLE_INT_CLR.r = 0xfffffffful;

    ESB_LLE_SPI_WRITE(0x22, (INGESB_Config.Channel<<2)|0x0);
    ingesb_state = INGESB_STATE_IDLE;
    int index = 0;
    #define USE_REG(reg)  lle_reg->reg.r = reg_backup[index++]
        USE_REG(LLE_GLB_CTRL);
        USE_REG(LLE_INT_MASK);
        USE_REG(LLE_RF_CFG0);
        USE_REG(LLE_RF_CFG1);
        USE_REG(LLE_RF_CFG2);
        USE_REG(LLE_RF_CFG3);
        USE_REG(LLE_DBG_CTRL);
    #undef  USE_REG
}

ingesb_status_t ingesb_get_state(ingesb_work_state_t *state)
{
    if(comm_mode == MODE_BLE) 
        return INGESB_MODE_ERROR;
    *state = ingesb_state;
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_get_esb_work_mode(ingesb_work_mode_t *mode)
{
    if(comm_mode == MODE_BLE) 
        return INGESB_MODE_ERROR;
    *mode = (ingesb_work_mode_t)INGESB_Config.Mode;
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_set_esb_work_mode(ingesb_work_mode_t mode)
{
    INGESB_CHECK_WORK_STATE();
    INGESB_Config.Mode = mode;
    return INGESB_SUCCESS;
}


/*******************************************************************************************
switch
********************************************************************************************/
ADDITIONAL_ATTRIBUTE uint8_t ing_ble_esb_state_get(void)
{
    return comm_mode;
}

#define IRQ_OFFSET      16

#define IRQ_LLE_ERR     (6 + IRQ_OFFSET)
#define IRQ_LLE_FUN     (LLE_IRQ_N_ESB + IRQ_OFFSET)
#define IRQ_LLE_AES     (30 + IRQ_OFFSET)

ADDITIONAL_ATTRIBUTE static uint32_t _ESB_IrqHandler(int irq)
{
    if (MODE_ESB == comm_mode)
    {
        /* Post-Deep-Sleep restore window: absorb stray LLE/ERR/AES IRQs without
         * calling ESB callbacks or falling through to ROM BLE ISR.
         * TBCU (33+16) and POW_CS (22+16) are never intercepted.
         */
        if (s_esb_need_restore)
        {
            if (irq == IRQ_LLE_FUN || irq == IRQ_LLE_ERR || irq == IRQ_LLE_AES)
            {
                if (irq == IRQ_LLE_ERR)
                {
                    lle_reg->LLE_ECPT_LOC_0.r = 0;
                }
                lle_reg->LLE_INT_CLR.r = (1u << 0) | (1u << 1) | (1u << 2) | (1u << 6) | (1u << 8) | (1u << 10);
                return 1;
            }
            return 0;
        }

        switch (irq)
        {
            case IRQ_LLE_FUN:
                if (mode_esb_ble_isr() == ING_ESB_OK) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

ingesb_status_t ingesb_switch_to_ESB(INGESB_Config_t *config)
{
    ingesb_set_parameter(config);
    if (comm_esb_start() != 0)
        return INGESB_MODE_ERROR;
    comm_mode = MODE_ESB;
    s_esb_need_restore = 0;
    io_write(0x40110000, (io_read(0x40110000)&0xEFFFFFFF));
    return INGESB_SUCCESS;
}

ingesb_status_t ingesb_switch_to_BLE(void)
{
    if(comm_mode == MODE_BLE)
        return INGESB_MODE_ERROR;
    if(ingesb_state == INGESB_STATE_TX)
        return INGESB_ERROR_TX_GOING;
    if(ingesb_state == INGESB_STATE_RX)
        return INGESB_ERROR_RX_GOING;

    s_esb_need_restore = 0;
    comm_mode = MODE_BLE;
    comm_esb_stop();
    return INGESB_SUCCESS;
}

////////////////////////////////////////
//  irq
////////////////////////////////////////
#ifndef FLASH_BASE
#define FLASH_BASE         ((uint32_t)0)
#endif
#ifndef SCB_ICSR_VECTACTIVE_Msk
#define SCB_ICSR_VECTACTIVE_Msk            (0x1FFUL /*<< SCB_ICSR_VECTACTIVE_Pos*/)       /*!< SCB ICSR: VECTACTIVE Mask */
#endif

#define PLATFORM_NVIC_VECT  (FLASH_BASE + 0x2000)
typedef void (*f_irq_handler)(void);
ADDITIONAL_ATTRIBUTE void ESB_UserHandler(void)
{
    int irq = SCB->ICSR & SCB_ICSR_VECTACTIVE_Msk;
    f_irq_handler isr = (f_irq_handler)io_read(PLATFORM_NVIC_VECT + irq * 4);

    if(_ESB_IrqHandler(irq))
        return;
    isr();
}

#endif
