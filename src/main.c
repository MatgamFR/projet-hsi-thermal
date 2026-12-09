#include <stdint.h>
#include <stdbool.h>
#include "bsp.h"
#include "hardware_map.h"
#include "udp.h"
#include "shared_mem.h"
#include "logger.h"
#include "legacy.h"
#include "protocols.h"
#include "algorithm.h"

static void on_legacy_cmd(uint8_t cmd_id, const uint8_t *payload, uint8_t len)
{
    (void)cmd_id;
    (void)payload;
    (void)len;
}

static void on_udp_rx(uint32_t src_ip, uint16_t src_port, const uint8_t *payload, uint16_t len)
{
    (void)src_ip;
    (void)src_port;
    (void)payload;
    (void)len;
}

/* [REQ-MEM-001] Execution dans la Sandbox RAM 4 Ko (0x20003000 - 0x20003FFF) */
/* [REQ-SYS-001] Sequence d'initialisation bare-metal */
int main(void)
{
    const uint8_t mac[6] = {0x52U, 0x54U, 0x00U, 0x12U, 0x34U, 0x56U};

    bsp_init();
    shm_init();
    logger_init();
    legacy_serial_init(on_legacy_cmd);
    protocols_init();
    algo_init();
    net_init(IPV4_ADDR(10, 0, 2, 15), mac);

    uint32_t last_20ms = bsp_get_tick_ms();
    uint32_t last_25ms = last_20ms;
    uint32_t last_100ms = last_20ms;
    uint32_t last_1000ms = last_20ms;

    /* [REQ-TIME-001] Boucle principale 100 % non bloquante */
    while (1) {
        /* [REQ-TIME-003] Scrutation continue des interfaces */
        legacy_serial_poll();
        net_poll(on_udp_rx);

        uint32_t now = bsp_get_tick_ms();

        /* [REQ-TIME-002] [REQ-TIME-004] Tache 20 ms (50 Hz) : Controle 4 zones */
        if ((now - last_20ms) >= 20U) {
            last_20ms = now;
            /* [REQ-SYS-002] Lecture capteurs MMIO volatile */
            shm_set_z0_raw_temp((uint16_t)HW_MMIO->SENSOR_TEMP[0]);
            shm_set_z1_raw_temp((uint16_t)HW_MMIO->SENSOR_TEMP[1]);
            shm_set_z2_raw_temp((uint16_t)HW_MMIO->SENSOR_TEMP[2]);
            shm_set_z3_raw_temp((uint16_t)HW_MMIO->SENSOR_TEMP[3]);

            algo_step_all_zones();

            HW_MMIO->FAN_PWM[0] = shm_get_z0_pwm_cmd();
            HW_MMIO->FAN_PWM[1] = shm_get_z1_pwm_cmd();
            HW_MMIO->FAN_PWM[2] = shm_get_z2_pwm_cmd();
            HW_MMIO->FAN_PWM[3] = shm_get_z3_pwm_cmd();
        }

        /* Tache 25 ms : Tourniquet afficheurs Modbus RTU UART1 */
        if ((now - last_25ms) >= 25U) {
            last_25ms = now;
        }

        /* Tache 100 ms : Vidage des logs UDP 0x42 */
        if ((now - last_100ms) >= 100U) {
            last_100ms = now;
            (void)logger_flush_to_udp();
        }

        /* Tache 1000 ms : Bilan d'agglomeration UDP 0x10 */
        if ((now - last_1000ms) >= 1000U) {
            last_1000ms = now;
            udp_aggregated_report_t report;
            algo_extract_and_reset_udp_aggregation(&report);
            (void)modbus_send_udp_aggregation(&report);
        }
    }

    return 0;
}
