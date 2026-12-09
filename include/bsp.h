#ifndef BSP_H_
#define BSP_H_

/* À appeler en 1ère ligne de main() */
void     bsp_init(void);

/* Uptime en millisecondes (SysTick) */
uint32_t bsp_get_tick_ms(void);

/* Send a string to debug output UART2 */
void     bsp_debug_puts(const char *str);

/* Send a uint8 to debug output UART2 */
void     bsp_debug_put_uint(uint32_t val);

#endif
