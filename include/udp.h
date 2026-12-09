#ifndef UDP_H_
#define UDP_H_

#define IPV4_ADDR(a,b,c,d)   \
    (((uint32_t)(d) <<24)  | \
    ((uint32_t) (c) <<16)  | \
    ((uint32_t) (b) <<8)   | \
    (uint32_t)  (a))

/* callback sur reception d'un message udp */
typedef void (*udp_rx_callback_t)(uint32_t src_ip, uint16_t src_port, const uint8_t *payload, uint16_t len);

/* init udp connection */
void net_init(uint32_t local_ip, const uint8_t mac_addr[6]);

/* envoie de 1 message */
bool udp_send(uint32_t dest_ip, uint16_t src_port, uint16_t dest_port, const uint8_t *payload, uint16_t payload_len);

/* check si un message a ete recu */
void net_poll(udp_rx_callback_t callback);

#endif