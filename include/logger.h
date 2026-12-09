#ifndef LOGGER_H_
#define LOGGER_H_

#define LOG_QUEUE_CAPACITY 16U

typedef enum { 
    LOG_LVL_INFO=0, 
    LOG_LVL_WARNING=1,
    LOG_LVL_ERROR=2, 
    LOG_LVL_CRITICAL=3 
} log_level_t;

typedef enum { 
    LOG_SRC_SYSTEM=0, 
    LOG_SRC_LEGACY_SERIAL=1, 
    LOG_SRC_MODBUS_UDP=2, 
    LOG_SRC_ALGO_FSM=3 
} log_source_t;

#pragma pack(push, 1)
typedef struct {
    uint32_t timestamp_ms;
    uint8_t  level;
    uint8_t  source;
    uint8_t  event_code;
    uint16_t event_value;
} log_entry_t; /* 9 octets */
#pragma pack(pop)

/* initialisation du ring buffer de log */
void    logger_init(void);

/* ajoute un element au buffer */
void    logger_push(log_level_t level, log_source_t src, uint8_t code, uint16_t value);

/* vide 4 elements du buffer pour envoie au serveur disant */
uint8_t logger_flush_to_udp(void);

#endif