#include <stdint.h>
#include "stm32f1xx_hal.h" 
#include "nRF24L01plus.h"

static inline void CSN_LOW(nrf24L01plus_handle_t *d)
{
    HAL_GPIO_WritePin(d->csn_port, d->csn_pin, GPIO_PIN_RESET);
}

static inline void CSN_HIGH(nrf24L01plus_handle_t *d)
{
    HAL_GPIO_WritePin(d->csn_port, d->csn_pin, GPIO_PIN_SET);
}

static inline void CE_LOW(nrf24L01plus_handle_t *d)
{
    HAL_GPIO_WritePin(d->ce_port, d->ce_pin, GPIO_PIN_RESET);
}

static inline void CE_HIGH(nrf24L01plus_handle_t *d)
{
    HAL_GPIO_WritePin(d->ce_port, d->ce_pin, GPIO_PIN_SET);
}

static void nrf24L01plus_activate_features(nrf24L01plus_handle_t *d)
{
    uint8_t seq[2] = { ACTIVATE_CMD, ACTIVATE_FEATURES_DATA };

    CSN_LOW(d);
    HAL_SPI_Transmit(d->hspi, seq, 2, HAL_MAX_DELAY);
    CSN_HIGH(d);
}

static uint8_t nrf24L01plus_read_reg(nrf24L01plus_handle_t *d, uint8_t reg)
{
    uint8_t tx[2] = { (R_REGISTER_CMD | (reg & 0x1F)), NOP_CMD };  //fix reg
    uint8_t rx[2] ={0};

    CSN_LOW(d);
    HAL_SPI_TransmitReceive(d->hspi, tx, rx, 2, HAL_MAX_DELAY);
    CSN_HIGH(d);

    return rx[1];
}

static void nrf24L01plus_write_reg(nrf24L01plus_handle_t *d, uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = { (W_REGISTER_CMD | (reg & 0x1F)), val };  //fix reg
    uint8_t rx[2] = {0};

    CSN_LOW(d);
    HAL_SPI_TransmitReceive(d->hspi, tx, rx, 2, HAL_MAX_DELAY);
    CSN_HIGH(d);
}

static void nrf24L01plus_write_buf(nrf24L01plus_handle_t *d, uint8_t reg, uint8_t *buf, uint8_t len)
{
    uint8_t cmd = W_REGISTER_CMD | (reg & 0x1F);
    uint8_t status = 0;

    CSN_LOW(d);
    HAL_SPI_TransmitReceive(d->hspi, &cmd, &status, 1, HAL_MAX_DELAY);
    HAL_SPI_Transmit(d->hspi, buf, len, HAL_MAX_DELAY);
    CSN_HIGH(d);
}

static uint8_t nrf24L01plus_read_payload(nrf24L01plus_handle_t *d, uint8_t *buf, uint8_t len)
{
    uint8_t status = 0;
    uint8_t cmd = R_RX_PAYLOAD_CMD;

    CSN_LOW(d);
    HAL_SPI_TransmitReceive(d->hspi, &cmd, &status, 1, HAL_MAX_DELAY);
    for (uint8_t i = 0; i < len; i++)
    {
        uint8_t dummy = NOP_CMD;
        HAL_SPI_TransmitReceive(d->hspi, &dummy, &buf[i], 1, HAL_MAX_DELAY);
    }
    CSN_HIGH(d);
    return status;
}

static void nrf24L01plus_flush_rx(nrf24L01plus_handle_t *d)
{
    uint8_t cmd = FLUSH_RX_CMD;

    CSN_LOW(d);
    HAL_SPI_Transmit(d->hspi, &cmd, 1, HAL_MAX_DELAY);
    CSN_HIGH(d);
}

static void nrf24L01plus_flush_tx(nrf24L01plus_handle_t *d)
{
    uint8_t cmd = FLUSH_TX_CMD;

    CSN_LOW(d);
    HAL_SPI_Transmit(d->hspi, &cmd, 1, HAL_MAX_DELAY);
    CSN_HIGH(d);
}

