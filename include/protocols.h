#ifndef PROTOCOLS_H
#define PROTOCOLS_H

#include <stdint.h>
#include <stdbool.h>
#include "algorithm.h"

#define MODBUS_FUNC_READ_HOLDING    0x03U
#define MODBUS_FUNC_WRITE_SINGLE    0x06U
#define MODBUS_FUNC_WRITE_MULTI     0x10U

#define MODBUS_SLAVE_BASE_ID        0x01U  /* Esclaves 0x01 a 0x04 */
#define MODBUS_UDP_BROADCAST_ID     0xFFU

/* Table des adresses de registres Modbus */
#define MODBUS_REG_TEMP_FILTERED    0x0002U
#define MODBUS_REG_FAN_PWM_DUTY     0x0003U
#define MODBUS_REG_UDP_AGG_START    0x0100U

#define MODBUS_UDP_SRC_PORT         5000U
#define MODBUS_UDP_DEST_PORT        8080U

/* Tailles de trames */
#define MODBUS_WRITE_FRAME_LEN      8U     /* id + func + addr(2) + val(2) + crc(2) */
#define MODBUS_UDP_AGG_REG_COUNT    10U    /* 0x0100 .. 0x0109 */
#define MODBUS_UDP_AGG_FRAME_LEN    29U    /* 7 + 20 + 2 */

typedef enum {
    MODBUS_CHANNEL_SERIAL = 0,
    MODBUS_CHANNEL_UDP    = 1
} modbus_channel_t;

/* initialise MODBUS pour UART 1 et UDP */
void protocols_init(void);

/* polynôme 0xA001, valeur initiale 0xFFFF */
uint16_t modbus_crc16(const uint8_t *data, uint16_t len);

/* encodage d'une rame 1 registre (fonction 0x06) ; retourne 8, ou 0 si out_buf est NULL */
uint16_t modbus_encode_write_reg(uint8_t slave_id, uint16_t reg_addr,
                                 uint16_t value, uint8_t *out_buf);

bool modbus_send_register(modbus_channel_t channel, uint8_t slave_id,
                          uint16_t reg_addr, uint16_t value);

/* tourniquet UART1, a appeler toutes les 25 ms : un afficheur par appel,
 reg*istres 0x0002 (temperature filtree) puis 0x0003 (PWM) */
void modbus_round_robin_step(void);

/* scrutation de UART1, a appeler a chaque tour de boucle (non bloquant) */
void modbus_serial_poll(void);

/* encode + envoie d'une trame udp contenant les agrégation sur la période écoulé */
bool modbus_send_udp_aggregation(const udp_aggregated_report_t *report);

#endif
