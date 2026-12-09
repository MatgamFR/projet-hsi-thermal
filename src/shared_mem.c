/* Fichier genere automatiquement par scripts/gen_shared_mem.py - NE PAS EDITER */
#include "shared_mem.h"
#include "logger.h"

/* [REQ-MEM-004] Encapsulation stricte de la memoire partagee dans s_shm privee */
typedef struct {
    uint16_t z0_raw_temp;
    uint16_t z1_raw_temp;
    uint16_t z2_raw_temp;
    uint16_t z3_raw_temp;
    uint16_t z0_filtered_temp;
    uint16_t z1_filtered_temp;
    uint16_t z2_filtered_temp;
    uint16_t z3_filtered_temp;
    uint16_t z0_pwm_cmd;
    uint16_t z1_pwm_cmd;
    uint16_t z2_pwm_cmd;
    uint16_t z3_pwm_cmd;
    uint8_t z0_fsm_state;
    uint8_t z1_fsm_state;
    uint8_t z2_fsm_state;
    uint8_t z3_fsm_state;
    uint16_t temp_setpoint;
    uint8_t emergency_reset_req;
    uint8_t alarm_zone_mask;
    uint32_t bounds_error_count;
    uint32_t dropped_logs;
} shared_memory_t;

static shared_memory_t s_shm;

/* [REQ-MEM-005] Initialisation automatique des variables partagees */
void shm_init(void)
{
    s_shm.z0_raw_temp = (uint16_t)0U;
    s_shm.z1_raw_temp = (uint16_t)0U;
    s_shm.z2_raw_temp = (uint16_t)0U;
    s_shm.z3_raw_temp = (uint16_t)0U;
    s_shm.z0_filtered_temp = (uint16_t)0U;
    s_shm.z1_filtered_temp = (uint16_t)0U;
    s_shm.z2_filtered_temp = (uint16_t)0U;
    s_shm.z3_filtered_temp = (uint16_t)0U;
    s_shm.z0_pwm_cmd = (uint16_t)100U;
    s_shm.z1_pwm_cmd = (uint16_t)100U;
    s_shm.z2_pwm_cmd = (uint16_t)100U;
    s_shm.z3_pwm_cmd = (uint16_t)100U;
    s_shm.z0_fsm_state = (uint8_t)0U;
    s_shm.z1_fsm_state = (uint8_t)0U;
    s_shm.z2_fsm_state = (uint8_t)0U;
    s_shm.z3_fsm_state = (uint8_t)0U;
    s_shm.temp_setpoint = (uint16_t)350U;
    s_shm.emergency_reset_req = (uint8_t)0U;
    s_shm.alarm_zone_mask = (uint8_t)0U;
    s_shm.bounds_error_count = (uint32_t)0U;
    s_shm.dropped_logs = (uint32_t)0U;
}

uint16_t shm_get_z0_raw_temp(void)
{
    return s_shm.z0_raw_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z0_raw_temp */
bool shm_set_z0_raw_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 0U, (uint16_t)val);
        return false;
    }
    s_shm.z0_raw_temp = val;
    return true;
}

uint16_t shm_get_z1_raw_temp(void)
{
    return s_shm.z1_raw_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z1_raw_temp */
bool shm_set_z1_raw_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 1U, (uint16_t)val);
        return false;
    }
    s_shm.z1_raw_temp = val;
    return true;
}

uint16_t shm_get_z2_raw_temp(void)
{
    return s_shm.z2_raw_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z2_raw_temp */
bool shm_set_z2_raw_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 2U, (uint16_t)val);
        return false;
    }
    s_shm.z2_raw_temp = val;
    return true;
}

uint16_t shm_get_z3_raw_temp(void)
{
    return s_shm.z3_raw_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z3_raw_temp */
bool shm_set_z3_raw_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 3U, (uint16_t)val);
        return false;
    }
    s_shm.z3_raw_temp = val;
    return true;
}

uint16_t shm_get_z0_filtered_temp(void)
{
    return s_shm.z0_filtered_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z0_filtered_temp */
bool shm_set_z0_filtered_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 4U, (uint16_t)val);
        return false;
    }
    s_shm.z0_filtered_temp = val;
    return true;
}

uint16_t shm_get_z1_filtered_temp(void)
{
    return s_shm.z1_filtered_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z1_filtered_temp */
bool shm_set_z1_filtered_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 5U, (uint16_t)val);
        return false;
    }
    s_shm.z1_filtered_temp = val;
    return true;
}

uint16_t shm_get_z2_filtered_temp(void)
{
    return s_shm.z2_filtered_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z2_filtered_temp */
bool shm_set_z2_filtered_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 6U, (uint16_t)val);
        return false;
    }
    s_shm.z2_filtered_temp = val;
    return true;
}

uint16_t shm_get_z3_filtered_temp(void)
{
    return s_shm.z3_filtered_temp;
}

/* [REQ-MEM-006] Controle de bornes [0, 1200] sur z3_filtered_temp */
bool shm_set_z3_filtered_temp(uint16_t val)
{
    if ((val > (uint16_t)1200U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 7U, (uint16_t)val);
        return false;
    }
    s_shm.z3_filtered_temp = val;
    return true;
}

uint16_t shm_get_z0_pwm_cmd(void)
{
    return s_shm.z0_pwm_cmd;
}

/* [REQ-MEM-006] Controle de bornes [0, 1000] sur z0_pwm_cmd */
bool shm_set_z0_pwm_cmd(uint16_t val)
{
    if ((val > (uint16_t)1000U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 8U, (uint16_t)val);
        return false;
    }
    s_shm.z0_pwm_cmd = val;
    return true;
}

uint16_t shm_get_z1_pwm_cmd(void)
{
    return s_shm.z1_pwm_cmd;
}

/* [REQ-MEM-006] Controle de bornes [0, 1000] sur z1_pwm_cmd */
bool shm_set_z1_pwm_cmd(uint16_t val)
{
    if ((val > (uint16_t)1000U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 9U, (uint16_t)val);
        return false;
    }
    s_shm.z1_pwm_cmd = val;
    return true;
}

uint16_t shm_get_z2_pwm_cmd(void)
{
    return s_shm.z2_pwm_cmd;
}

/* [REQ-MEM-006] Controle de bornes [0, 1000] sur z2_pwm_cmd */
bool shm_set_z2_pwm_cmd(uint16_t val)
{
    if ((val > (uint16_t)1000U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 10U, (uint16_t)val);
        return false;
    }
    s_shm.z2_pwm_cmd = val;
    return true;
}

uint16_t shm_get_z3_pwm_cmd(void)
{
    return s_shm.z3_pwm_cmd;
}

/* [REQ-MEM-006] Controle de bornes [0, 1000] sur z3_pwm_cmd */
bool shm_set_z3_pwm_cmd(uint16_t val)
{
    if ((val > (uint16_t)1000U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 11U, (uint16_t)val);
        return false;
    }
    s_shm.z3_pwm_cmd = val;
    return true;
}

uint8_t shm_get_z0_fsm_state(void)
{
    return s_shm.z0_fsm_state;
}

/* [REQ-MEM-006] Controle de bornes [0, 4] sur z0_fsm_state */
bool shm_set_z0_fsm_state(uint8_t val)
{
    if ((val > (uint8_t)4U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 12U, (uint16_t)val);
        return false;
    }
    s_shm.z0_fsm_state = val;
    return true;
}

uint8_t shm_get_z1_fsm_state(void)
{
    return s_shm.z1_fsm_state;
}

/* [REQ-MEM-006] Controle de bornes [0, 4] sur z1_fsm_state */
bool shm_set_z1_fsm_state(uint8_t val)
{
    if ((val > (uint8_t)4U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 13U, (uint16_t)val);
        return false;
    }
    s_shm.z1_fsm_state = val;
    return true;
}

uint8_t shm_get_z2_fsm_state(void)
{
    return s_shm.z2_fsm_state;
}

/* [REQ-MEM-006] Controle de bornes [0, 4] sur z2_fsm_state */
bool shm_set_z2_fsm_state(uint8_t val)
{
    if ((val > (uint8_t)4U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 14U, (uint16_t)val);
        return false;
    }
    s_shm.z2_fsm_state = val;
    return true;
}

uint8_t shm_get_z3_fsm_state(void)
{
    return s_shm.z3_fsm_state;
}

/* [REQ-MEM-006] Controle de bornes [0, 4] sur z3_fsm_state */
bool shm_set_z3_fsm_state(uint8_t val)
{
    if ((val > (uint8_t)4U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 15U, (uint16_t)val);
        return false;
    }
    s_shm.z3_fsm_state = val;
    return true;
}

uint16_t shm_get_temp_setpoint(void)
{
    return s_shm.temp_setpoint;
}

/* [REQ-MEM-006] Controle de bornes [150, 550] sur temp_setpoint */
bool shm_set_temp_setpoint(uint16_t val)
{
    if ((val < (uint16_t)150U) || (val > (uint16_t)550U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 16U, (uint16_t)val);
        return false;
    }
    s_shm.temp_setpoint = val;
    return true;
}

uint8_t shm_get_emergency_reset_req(void)
{
    return s_shm.emergency_reset_req;
}

/* [REQ-MEM-006] Controle de bornes [0, 1] sur emergency_reset_req */
bool shm_set_emergency_reset_req(uint8_t val)
{
    if ((val > (uint8_t)1U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 17U, (uint16_t)val);
        return false;
    }
    s_shm.emergency_reset_req = val;
    return true;
}

uint8_t shm_get_alarm_zone_mask(void)
{
    return s_shm.alarm_zone_mask;
}

/* [REQ-MEM-006] Controle de bornes [0, 15] sur alarm_zone_mask */
bool shm_set_alarm_zone_mask(uint8_t val)
{
    if ((val > (uint8_t)15U)) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 18U, (uint16_t)val);
        return false;
    }
    s_shm.alarm_zone_mask = val;
    return true;
}

uint32_t shm_get_bounds_error_count(void)
{
    return s_shm.bounds_error_count;
}

/* [REQ-MEM-006] Controle de bornes [0, 4294967295] sur bounds_error_count */
bool shm_set_bounds_error_count(uint32_t val)
{
    s_shm.bounds_error_count = val;
    return true;
}

uint32_t shm_get_dropped_logs(void)
{
    return s_shm.dropped_logs;
}

/* [REQ-MEM-006] Controle de bornes [0, 4294967295] sur dropped_logs */
bool shm_set_dropped_logs(uint32_t val)
{
    s_shm.dropped_logs = val;
    return true;
}
