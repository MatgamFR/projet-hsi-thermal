#include <stdint.h>
#include <stdbool.h>
#include "logger.h"
#include "bsp.h"
#include "udp.h"
#include "protocols.h"
#include "shared_mem.h"

/* [REQ-LOG-001] File circulaire de capacite 16 entrees */
static log_entry_t s_log_ring[LOG_QUEUE_CAPACITY];
static uint8_t s_head = 0U;
static uint8_t s_tail = 0U;
static uint8_t s_count = 0U;

void logger_init(void)
{
    s_head = 0U;
    s_tail = 0U;
    s_count = 0U;
}

void logger_push(log_level_t level, log_source_t src, uint8_t code, uint16_t value)
{
    s_log_ring[s_head].timestamp_ms = bsp_get_tick_ms();
    s_log_ring[s_head].level = (uint8_t)level;
    s_log_ring[s_head].source = (uint8_t)src;
    s_log_ring[s_head].event_code = code;
    s_log_ring[s_head].event_value = value;

    s_head = (uint8_t)((s_head + 1U) % LOG_QUEUE_CAPACITY);
    if (s_count == LOG_QUEUE_CAPACITY) {
        s_tail = (uint8_t)((s_tail + 1U) % LOG_QUEUE_CAPACITY);
        shm_set_dropped_logs(shm_get_dropped_logs() + 1U);
    } else {
        s_count++;
    }
}

/* [REQ-LOG-003] Vidage periodique jusqu'a 4 entrees vers UDP 10.0.2.2:8080 */
uint8_t logger_flush_to_udp(void)
{
    return 0U;
}
