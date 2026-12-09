#include <stdint.h>
#include <stdbool.h>
#include "algorithm.h"
#include "logger.h"
#include "shared_mem.h"

/* [REQ-SYS-003] Module algorithmique strictement independant du materiel */
/* [REQ-ALGO-001] 4 instances de la FSM generique zone_fsm_t */
static zone_fsm_t s_zones[NUM_ZONES];

void algo_init(void)
{
    for (uint8_t i = 0; i < NUM_ZONES; i++) {
        s_zones[i].zone_id = i;
        s_zones[i].current_state = ZONE_STATE_INIT;
        s_zones[i].filter_idx = 0U;
        s_zones[i].samples_collected = 0U;
        s_zones[i].last_valid_raw = 0U;
        s_zones[i].filtered_temp = 0U;
        s_zones[i].pi_integral_acc = 0;
        s_zones[i].overheat_cycles = 0U;
        s_zones[i].pwm_duty_cmd = 100U;
    }
}

/* [REQ-MEM-003] Arithmetique entiere exclusive (virgule fixe) */
void zone_fsm_step(zone_fsm_t *self, uint16_t raw_temp, uint16_t setpoint)
{
    (void)self;
    (void)raw_temp;
    (void)setpoint;
}

void algo_step_all_zones(void)
{
}

void algo_reset_emergency(void)
{
}

void algo_extract_and_reset_udp_aggregation(udp_aggregated_report_t *out_report)
{
    if (out_report == 0) {
        return;
    }
    for (uint8_t i = 0; i < NUM_ZONES; i++) {
        out_report->avg_temp_zone[i] = 0U;
    }
    out_report->global_min_temp = 0U;
    out_report->global_max_temp = 0U;
    out_report->max_thermal_delta = 0U;
    out_report->avg_global_pwm = 0U;
    out_report->packed_fsm_states = 0U;
    out_report->aggregated_samples = 0U;
}
