#ifndef ALGORITHM_H_
#define ALGORITHM_H_

#define NUM_ZONES          4U
#define FILTER_WINDOW_SIZE 8U

typedef enum {
    ZONE_STATE_INIT=0, 
    ZONE_STATE_NOMINAL=1, 
    ZONE_STATE_HARMONIZE=2,
    ZONE_STATE_DEGRADED=3, 
    ZONE_STATE_EMERGENCY=4
} zone_state_t;

typedef struct {
    uint8_t      zone_id;
    zone_state_t current_state;
    uint16_t     filter_buf[FILTER_WINDOW_SIZE];
    uint8_t      filter_idx;
    uint8_t      samples_collected;
    uint16_t     last_valid_raw;
    uint16_t     filtered_temp;
    int32_t      pi_integral_acc;
    uint8_t      overheat_cycles;
    uint16_t     pwm_duty_cmd;
} zone_fsm_t;

typedef struct {
    uint16_t avg_temp_zone[NUM_ZONES];
    uint16_t global_min_temp;
    uint16_t global_max_temp;
    uint16_t max_thermal_delta;
    uint16_t avg_global_pwm;
    uint16_t packed_fsm_states;
    uint16_t aggregated_samples;
} udp_aggregated_report_t;

/* initialise les machines a états */
void algo_init(void);

/* effectue une transition de temps pour une fsm de zone   */
void zone_fsm_step(zone_fsm_t *self, uint16_t raw_temp, uint16_t setpoint);

/* applique les loi de controle a toutes les zones */
void algo_step_all_zones(void);

/* fonction asynchrone pour reprendre le controle sur une znoe */
void algo_reset_emergency(void);

/* fonction de calcul des statistique pour envoie udp */
void algo_extract_and_reset_udp_aggregation(udp_aggregated_report_t *out_report);

#endif