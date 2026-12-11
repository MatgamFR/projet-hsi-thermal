#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "protocols.h"
#include "bsp_uart.h"
#include "udp.h"
#include "logger.h"
#include "shared_mem.h"

/* Codes d'evenement pour logger_push() (source LOG_SRC_MODBUS_UDP) */
#define MODB_EVT_UDP_AGG_SEND_FAIL  1U
#define MODB_EVT_UDP_REG_SEND_FAIL  2U
#define MODB_EVT_BAD_ARG            3U

/* Serveur distant (Boite Noire) : 10.0.2.2 */
#define MODBUS_UDP_DEST_IP          IPV4_ADDR(10, 0, 2, 2)

/* Nombre max d'octets UART1 consommes par appel de modbus_serial_poll() */
#define MODBUS_RX_DRAIN_MAX         16U

/* Prochain afficheur a servir (0..NUM_ZONES-1), prive au module */
static uint8_t s_next_zone;

void protocols_init(void)
{
    s_next_zone = 0U;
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

/* [REQ-MODB-001] Ecriture Big-Endian d'un mot de 16 bits */
static void put_be16(uint8_t *dst, uint16_t v)
{
    dst[0] = (uint8_t)(v >> 8);
    dst[1] = (uint8_t)(v & 0xFFU);
}

/* [REQ-MODB-001] Ajoute le CRC-16 en Little-Endian apres 'len' octets */
static void put_crc_le(uint8_t *frame, uint16_t len)
{
    uint16_t crc = modbus_crc16(frame, len);
    frame[len]      = (uint8_t)(crc & 0xFFU);
    frame[len + 1U] = (uint8_t)(crc >> 8);
}

/* [REQ-MODB-001] Trame Write Single Register : id, 0x06, addr BE, valeur BE, CRC LE */
uint16_t modbus_encode_write_reg(uint8_t slave_id, uint16_t reg_addr,
                                 uint16_t value, uint8_t *out_buf)
{
    if (out_buf == NULL) {
        logger_push(LOG_LVL_ERROR, LOG_SRC_MODBUS_UDP, MODB_EVT_BAD_ARG, 0U);
        return 0U;
    }
    out_buf[0] = slave_id;
    out_buf[1] = (uint8_t)MODBUS_FUNC_WRITE_SINGLE;
    put_be16(&out_buf[2], reg_addr);
    put_be16(&out_buf[4], value);
    put_crc_le(out_buf, 6U);
    return MODBUS_WRITE_FRAME_LEN;
}

bool modbus_send_register(modbus_channel_t channel, uint8_t slave_id,
                          uint16_t reg_addr, uint16_t value)
{
    uint8_t frame[MODBUS_WRITE_FRAME_LEN];
    uint16_t len = modbus_encode_write_reg(slave_id, reg_addr, value, frame);

    if (len == 0U) {
        return false;
    }

    if (channel == MODBUS_CHANNEL_SERIAL) {
        bsp_uart_write_buffer(UART_PORT_MODBUS, frame, len);
        return true;
    }

    if (!udp_send(MODBUS_UDP_DEST_IP, MODBUS_UDP_SRC_PORT, MODBUS_UDP_DEST_PORT, frame, len)) {
        logger_push(LOG_LVL_WARNING, LOG_SRC_MODBUS_UDP, MODB_EVT_UDP_REG_SEND_FAIL, reg_addr);
        return false;
    }
    return true;
}

static uint16_t zone_filtered_temp(uint8_t zone)
{
    switch (zone) {
        case 0U:  return shm_get_z0_filtered_temp();
        case 1U:  return shm_get_z1_filtered_temp();
        case 2U:  return shm_get_z2_filtered_temp();
        default:  return shm_get_z3_filtered_temp();
    }
}

static uint16_t zone_pwm_cmd(uint8_t zone)
{
    switch (zone) {
        case 0U:  return shm_get_z0_pwm_cmd();
        case 1U:  return shm_get_z1_pwm_cmd();
        case 2U:  return shm_get_z2_pwm_cmd();
        default:  return shm_get_z3_pwm_cmd();
    }
}

/* [REQ-MODB-002] Tourniquet UART1 : un afficheur (0x01..0x04) par appel de 25 ms,
 *  deux trames 0x06 (registres 0x0002 et 0x0003) emises en un seul bloc. Le cycle
 *  complet des 4 afficheurs dure donc 100 ms. */
void modbus_round_robin_step(void)
{
    uint8_t frames[2U * MODBUS_WRITE_FRAME_LEN];
    uint8_t slave = (uint8_t)(MODBUS_SLAVE_BASE_ID + s_next_zone);

    (void)modbus_encode_write_reg(slave, MODBUS_REG_TEMP_FILTERED,
                                  zone_filtered_temp(s_next_zone), &frames[0]);
    (void)modbus_encode_write_reg(slave, MODBUS_REG_FAN_PWM_DUTY,
                                  zone_pwm_cmd(s_next_zone), &frames[MODBUS_WRITE_FRAME_LEN]);

    bsp_uart_write_buffer(UART_PORT_MODBUS, frames, (uint16_t)sizeof(frames));

    s_next_zone = (uint8_t)((s_next_zone + 1U) % NUM_ZONES);
}

/* [REQ-TIME-001] Vide la reception UART1 sans attente : boucle bornee a 16 octets */
void modbus_serial_poll(void)
{
    uint8_t byte;
    for (uint8_t i = 0U; (i < MODBUS_RX_DRAIN_MAX) && bsp_uart_rx_available(UART_PORT_MODBUS); i++) {
        (void)bsp_uart_read_byte(UART_PORT_MODBUS, &byte);
    }
}

/* [REQ-MODB-003] Encodage et envoi de la trame d'agglomeration UDP 0x10 :
 *  FF 10 | 0100 | 000A | 14 | 10 registres BE | CRC LE  = 29 octets */
bool modbus_send_udp_aggregation(const udp_aggregated_report_t *report)
{
    uint8_t frame[MODBUS_UDP_AGG_FRAME_LEN];
    uint16_t regs[MODBUS_UDP_AGG_REG_COUNT];

    if (report == NULL) {
        logger_push(LOG_LVL_ERROR, LOG_SRC_MODBUS_UDP, MODB_EVT_BAD_ARG, 1U);
        return false;
    }

    for (uint8_t z = 0U; z < NUM_ZONES; z++) {
        regs[z] = report->avg_temp_zone[z];           /* 0x0100..0x0103 */
    }
    regs[4] = report->global_min_temp;                /* 0x0104 */
    regs[5] = report->global_max_temp;                /* 0x0105 */
    regs[6] = report->max_thermal_delta;              /* 0x0106 */
    regs[7] = report->avg_global_pwm;                 /* 0x0107 */
    regs[8] = report->packed_fsm_states;              /* 0x0108 */
    regs[9] = report->aggregated_samples;             /* 0x0109 */

    frame[0] = (uint8_t)MODBUS_UDP_BROADCAST_ID;
    frame[1] = (uint8_t)MODBUS_FUNC_WRITE_MULTI;
    put_be16(&frame[2], (uint16_t)MODBUS_REG_UDP_AGG_START);
    put_be16(&frame[4], (uint16_t)MODBUS_UDP_AGG_REG_COUNT);
    frame[6] = (uint8_t)(MODBUS_UDP_AGG_REG_COUNT * 2U);

    for (uint8_t i = 0U; i < MODBUS_UDP_AGG_REG_COUNT; i++) {
        put_be16(&frame[7U + (2U * i)], regs[i]);
    }
    put_crc_le(frame, 27U);

    if (!udp_send(MODBUS_UDP_DEST_IP, MODBUS_UDP_SRC_PORT, MODBUS_UDP_DEST_PORT,
        frame, MODBUS_UDP_AGG_FRAME_LEN)) {
        logger_push(LOG_LVL_WARNING, LOG_SRC_MODBUS_UDP, MODB_EVT_UDP_AGG_SEND_FAIL, 0U);
    return false;
        }
        return true;
}
