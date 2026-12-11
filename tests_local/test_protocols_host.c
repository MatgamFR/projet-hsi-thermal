/* Test hote (PC) de protocols.c : gcc -std=c99 -Wall -Wextra -Wpedantic */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "../include/protocols.h"
#include "../include/bsp_uart.h"
#include "../include/udp.h"
#include "../include/logger.h"
#include "../include/shared_mem.h"

static uint8_t g_uart[64]; static uint16_t g_uart_len;
static uint8_t g_udp[64];  static uint16_t g_udp_len; static uint32_t g_udp_ip; static uint16_t g_sp, g_dp;
static bool g_udp_ok = true; static int g_logs;
static uint8_t g_rx[8]; static int g_rx_n;

void bsp_uart_write_buffer(uart_port_t p, const uint8_t *b, uint16_t n){ (void)p; memcpy(g_uart, b, n); g_uart_len = n; }
bool bsp_uart_rx_available(uart_port_t p){ (void)p; return g_rx_n > 0; }
bool bsp_uart_read_byte(uart_port_t p, uint8_t *b){ (void)p; if(!g_rx_n) return false; *b = g_rx[--g_rx_n]; return true; }
bool udp_send(uint32_t ip, uint16_t sp, uint16_t dp, const uint8_t *pl, uint16_t n){ g_udp_ip=ip; g_sp=sp; g_dp=dp; memcpy(g_udp, pl, n); g_udp_len=n; return g_udp_ok; }
void logger_push(log_level_t l, log_source_t s, uint8_t c, uint16_t v){ (void)l;(void)s;(void)c;(void)v; g_logs++; }
uint16_t shm_get_z0_filtered_temp(void){ return 210; } uint16_t shm_get_z1_filtered_temp(void){ return 220; }
uint16_t shm_get_z2_filtered_temp(void){ return 230; } uint16_t shm_get_z3_filtered_temp(void){ return 1200; }
uint16_t shm_get_z0_pwm_cmd(void){ return 100; } uint16_t shm_get_z1_pwm_cmd(void){ return 200; }
uint16_t shm_get_z2_pwm_cmd(void){ return 300; } uint16_t shm_get_z3_pwm_cmd(void){ return 1000; }

#include "../src/protocols.c"

static int fails;
#define CHECK(c) do { if(!(c)){ printf("ECHEC ligne %d: %s\n", __LINE__, #c); fails++; } } while(0)

int main(void)
{
    /* CRC-16/MODBUS : vecteur de reference "123456789" -> 0x4B37 */
    CHECK(modbus_crc16((const uint8_t *)"123456789", 9) == 0x4B37U);

    /* Trame 0x06 : exemple Modbus classique 01 06 00 01 00 03 98 0B */
    uint8_t f[8];
    CHECK(modbus_encode_write_reg(0x01, 0x0001, 0x0003, f) == 8U);
    const uint8_t ref[8] = {0x01,0x06,0x00,0x01,0x00,0x03,0x98,0x0B};
    CHECK(memcmp(f, ref, 8) == 0);
    CHECK(modbus_encode_write_reg(1, 1, 1, NULL) == 0U);

    /* Tourniquet : 4 appels -> esclaves 1,2,3,4 puis retour a 1, 16 octets chacun */
    protocols_init();
    for (uint8_t k = 0; k < 5; k++) {
        modbus_round_robin_step();
        CHECK(g_uart_len == 16U);
        CHECK(g_uart[0] == (uint8_t)(1 + (k % 4)) && g_uart[8] == g_uart[0]);
        CHECK(g_uart[1] == 0x06 && g_uart[3] == 0x02 && g_uart[11] == 0x03);
        CHECK(modbus_crc16(g_uart, 8) == 0 && modbus_crc16(&g_uart[8], 8) == 0);
    }
    /* derniere trame envoyee = zone 0 (5e appel) : temp 210 = 0x00D2, pwm 100 = 0x0064 */
    CHECK(g_uart[4] == 0x00 && g_uart[5] == 0xD2 && g_uart[12] == 0x00 && g_uart[13] == 0x64);

    /* Trame UDP 29 octets */
    udp_aggregated_report_t r = { {201, 202, 203, 204}, 190, 1200, 1010, 456, 0x4321, 50 };
    CHECK(modbus_send_udp_aggregation(&r));
    CHECK(g_udp_len == 29U);
    CHECK(g_udp_ip == IPV4_ADDR(10,0,2,2) && g_sp == 5000U && g_dp == 8080U);
    CHECK(g_udp[0]==0xFF && g_udp[1]==0x10 && g_udp[2]==0x01 && g_udp[3]==0x00);
    CHECK(g_udp[4]==0x00 && g_udp[5]==0x0A && g_udp[6]==0x14);
    CHECK(g_udp[7]==0x00 && g_udp[8]==201);                 /* 0x0100 */
    CHECK(g_udp[17]==0x04 && g_udp[18]==0xB0);              /* 0x0105 = 1200 */
    CHECK(g_udp[23]==0x43 && g_udp[24]==0x21);              /* 0x0108 = 0x4321 */
    CHECK(g_udp[25]==0x00 && g_udp[26]==50);                /* 0x0109 */
    CHECK(modbus_crc16(g_udp, 29) == 0);                    /* CRC valide, LE */

    /* Echec reseau et pointeur NUL : false + log */
    g_udp_ok = false; g_logs = 0;
    CHECK(!modbus_send_udp_aggregation(&r)); CHECK(g_logs == 1);
    CHECK(!modbus_send_udp_aggregation(NULL)); CHECK(g_logs == 2);
    g_udp_ok = true;
    CHECK(modbus_send_register(MODBUS_CHANNEL_UDP, 1, 2, 3) && g_udp_len == 8U);
    CHECK(modbus_send_register(MODBUS_CHANNEL_SERIAL, 1, 2, 3) && g_uart_len == 8U);

    /* Poll : borne a 16 octets, ne bloque jamais */
    g_rx_n = 8; modbus_serial_poll(); CHECK(g_rx_n == 0);

    printf(fails ? "%d echec(s)\n" : "tous les tests passent\n", fails);
    return fails != 0;
}
