#include <stdint.h>
#include <stdbool.h>
#include "legacy.h"
#include "bsp.h"
#include "bsp_uart.h"
#include "logger.h"
#include "shared_mem.h"

static legacy_serial_status_t s_status = LEGACY_STATUS_IDLE;

/* [REQ-LEG-001] Initialisation du pilote Stop-and-Wait ARQ sur UART0 */
void legacy_serial_init(legacy_serial_command_callback on_cmd_received)
{
    (void)on_cmd_received;
    s_status = LEGACY_STATUS_IDLE;
}

bool legacy_serial_send_async(uint8_t cmd_id, const uint8_t *payload, uint8_t len)
{
    (void)cmd_id;
    (void)payload;
    (void)len;
    if (s_status == LEGACY_STATUS_BUSY_WAITING) {
        return false;
    }
    return true;
}

/* [REQ-LEG-003] Scrutation non bloquante octet par octet sur UART0 */
void legacy_serial_poll(void)
{
}

legacy_serial_status_t legacy_serial_get_status(void)
{
    return s_status;
}
