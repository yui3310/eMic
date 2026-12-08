

#ifndef __ESP32_H

#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "usart.h"
#include "cmsis_os2.h"

void esp32_send(const char* cmd);
void esp32_send_until_recv(const char* cmd, const char* recv_cmd, const char* label);

void esp32_recv(uint8_t* buffer, uint16_t len);



#endif