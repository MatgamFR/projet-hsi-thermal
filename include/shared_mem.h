/* Fichier genere automatiquement par scripts/gen_shared_mem.py - NE PAS EDITER */
#ifndef SHARED_MEM_H_
#define SHARED_MEM_H_

#include <stdint.h>
#include <stdbool.h>

void shm_init(void);

uint16_t shm_get_z0_raw_temp(void);
bool shm_set_z0_raw_temp(uint16_t val);

uint16_t shm_get_z1_raw_temp(void);
bool shm_set_z1_raw_temp(uint16_t val);

uint16_t shm_get_z2_raw_temp(void);
bool shm_set_z2_raw_temp(uint16_t val);

uint16_t shm_get_z3_raw_temp(void);
bool shm_set_z3_raw_temp(uint16_t val);

uint16_t shm_get_z0_filtered_temp(void);
bool shm_set_z0_filtered_temp(uint16_t val);

uint16_t shm_get_z1_filtered_temp(void);
bool shm_set_z1_filtered_temp(uint16_t val);

uint16_t shm_get_z2_filtered_temp(void);
bool shm_set_z2_filtered_temp(uint16_t val);

uint16_t shm_get_z3_filtered_temp(void);
bool shm_set_z3_filtered_temp(uint16_t val);

uint16_t shm_get_z0_pwm_cmd(void);
bool shm_set_z0_pwm_cmd(uint16_t val);

uint16_t shm_get_z1_pwm_cmd(void);
bool shm_set_z1_pwm_cmd(uint16_t val);

uint16_t shm_get_z2_pwm_cmd(void);
bool shm_set_z2_pwm_cmd(uint16_t val);

uint16_t shm_get_z3_pwm_cmd(void);
bool shm_set_z3_pwm_cmd(uint16_t val);

uint8_t shm_get_z0_fsm_state(void);
bool shm_set_z0_fsm_state(uint8_t val);

uint8_t shm_get_z1_fsm_state(void);
bool shm_set_z1_fsm_state(uint8_t val);

uint8_t shm_get_z2_fsm_state(void);
bool shm_set_z2_fsm_state(uint8_t val);

uint8_t shm_get_z3_fsm_state(void);
bool shm_set_z3_fsm_state(uint8_t val);

uint16_t shm_get_temp_setpoint(void);
bool shm_set_temp_setpoint(uint16_t val);

uint8_t shm_get_emergency_reset_req(void);
bool shm_set_emergency_reset_req(uint8_t val);

uint8_t shm_get_alarm_zone_mask(void);
bool shm_set_alarm_zone_mask(uint8_t val);

uint32_t shm_get_bounds_error_count(void);
bool shm_set_bounds_error_count(uint32_t val);

uint32_t shm_get_dropped_logs(void);
bool shm_set_dropped_logs(uint32_t val);

#endif /* SHARED_MEM_H_ */