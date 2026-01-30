#ifndef NRF24L01PLUS_H
#define NRF24L01PLUS_H

// define register address
#define CONFIG_REGISTER             0x00
#define EN_AA_REGISTER              0x01
#define EN_RXADDR_REGISTER          0x02
#define SETUP_AW_REGISTER           0x03
#define SETUP_RETR_REGISTER         0x04
#define RF_CH_REGISTER              0x05
#define RF_SETUP_REGISTER           0x06
#define STATUS_REGISTER             0x07
#define OBSERVE_TX_REGISTER         0X08
#define RPD_REGISTER                0x09
#define RX_ADDR_P0_REGISTER         0x0A
#define RX_ADDR_P1_REGISTER         0x0B
#define RX_ADDR_P2_REGISTER         0x0C
#define RX_ADDR_P3_REGISTER         0x0D
#define RX_ADDR_P4_REGISTER         0x0E
#define RX_ADDR_P5_REGISTER         0x0F
#define TX_ADDR_REGISTER            0x10
#define RX_PW_P0_REGISTER           0x11
#define RX_PW_P1_REGISTER           0x12
#define RX_PW_P2_REGISTER           0x13
#define RX_PW_P3_REGISTER           0x14
#define RX_PW_P4_REGISTER           0x15
#define RX_PW_P5_REGISTER           0x16
#define FIFO_STATUS_REGISTER        0x17
#define DYNPD_REGISTER              0x1C
#define FEATURE_REGISTER            0x1D

// define SPI commands, these will be concatenated
#define R_REGISTER_CMD              0x00
#define W_REGISTER_CMD              0x20
#define R_RX_PAYLOAD_CMD            0x61
#define W_TX_PAYLOAD_CMD            0xA0
#define FLUSH_TX_CMD                0xE1
#define FLUSH_RX_CMD                0xE2
#define REUSE_TX_PL_CMD             0xE3
#define R_RX_PL_WID_CMD             0x60
#define W_ACK_PAYLOAD_CMD           0xA8
#define W_TX_PAYLOAD_NOACK_CMD      0xB0
#define NOP_CMD                     0xFF
#define ACTIVATE_CMD                0x50
#define ACTIVATE_FEATURES_DATA      0x73

// define configurations        7654 3210
//config                        0000 0000
#define MASK_RX_DR                  0x40
#define MASK_TX_DS                  0x20
#define MASK_MAX_RT                 0x10
#define EN_CRC                      0x08
#define CRCO                        0x04
#define PWR_UP                      0x02
#define PRIM_RX                     0x01

//setup_aw
#define AW_3B                       0x01
#define AW_4B                       0x02
#define AW_5B                       0x03

//rf_setup
#define CONT_WAVE                   0x80
#define RF_DR_LOW                   0x20
#define PLL_LOCK                    0x10
#define RF_DR_HIGH_1Mbps            0x00
#define RF_DR_HIGH_2Mbps            0x08
#define RF_PWR_18dBm                0x00
#define RF_PWR_12dBm                0x02
#define RF_PWR_6dBm                 0x04
#define RF_PWR_0dBm                 0x06

//feature
#define EN_DPL                      0x04
#define EN_ACK_PAY                  0x02
#define EN_DYN_ACK                  0x01

//define specific regsiter
//setup_retr
#define ARD_250                     0x00
#define ARD_500                     0x10
#define ARD_750                     0x20
#define ARC_0                       0x00
#define ARC_1                       0x01
#define ARC_2                       0x02
#define ARC_3                       0x03

//en_aa
#define EN_AA_P0                    0x01

//en_RXaddr
#define ERX_P0                      0x01

//rf_ch
#define RF_CH                       0x02

//rx_pw_p0
#define RX_PW_P0_1B                 0x01

// define struct with pins and spi
typedef struct 
{
    GPIO_TypeDef        *csn_port;
    uint16_t            csn_pin;
    GPIO_TypeDef        *ce_port;
    uint16_t            ce_pin;

    SPI_HandleTypeDef   *hspi;
} nrf24L01plus_handle_t;

//API
//init
//read
//write

#endif