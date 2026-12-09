#ifndef BSP_UART_H_
#define BSP_UART_H_

typedef enum { 
    UART_PORT_LEGACY = 0,
    UART_PORT_MODBUS = 1
} uart_port_t;

/* return true if a byte is available */
bool bsp_uart_rx_available(uart_port_t port);

/* read one byte */
bool bsp_uart_read_byte(uart_port_t port, uint8_t *byte);

/* ecrit un buffer de taille len */
void bsp_uart_write_buffer(uart_port_t port, const uint8_t *buffer, uint16_t len);

#endif