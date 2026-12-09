#include <stdint.h>
#include <stdbool.h>
#include "protocols.h"
#include "bsp_uart.h"
#include "udp.h"
#include "logger.h"
#include "shared_mem.h"

void protocols_init(void)
{
}

/* [REQ-MODB-001] Calcul CRC-16/MODBUS (polynome 0xA001, init 0xFFFF) */
uint16_t modbus_crc16(const uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFFU;
    for (uint16_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i];
        for (uint8_t b = 0; b < 8U; b++) {
            if ((crc & 0x0001U) != 0U) {
                crc = (uint16_t)((crc >> 1) ^ 0xA001U);
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

uint16_t modbus_encode_write_reg(uint8_t slave_id, uint16_t reg_addr,
                                 uint16_t value, uint8_t *out_buf)
{
    (void)slave_id;
    (void)reg_addr;
    (void)value;
    (void)out_buf;
    return 0U;
}

bool modbus_send_register(modbus_channel_t channel, uint8_t slave_id,
                          uint16_t reg_addr, uint16_t value)
{
    (void)channel;
    (void)slave_id;
    (void)reg_addr;
    (void)value;
    return false;
}

/* [REQ-MODB-003] Encodage et envoi de la trame d'agglomeration UDP 0x10 */
bool modbus_send_udp_aggregation(const udp_aggregated_report_t *report)
{
    (void)report;
    return false;
}
