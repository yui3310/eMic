

#ifndef __TCP_H

#include <stdint.h>
#include <stdbool.h>
#include "esp32.h"

bool tcp_init(const char* ip, const char* port);

void tcp_send(uint8_t *ptr, uint16_t len);

void tcp_recv(void);


#endif