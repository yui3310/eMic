

#include "tcp.h"
#include "cmsis_os.h"
#include "cmsis_os2.h"
#include "esp32.h"
#include "stm32f4xx_hal_uart.h"
#include "usart.h"
#include <stdint.h>
#include <stdio.h>


bool tcp_init(const char* ip, const char* port)
{
    //查詢ESP32 IP
    esp32_send_until_recv("AT+CIPSTA?", "IP", "[ESP32] IP address search:");


    //連接server
    char cmd[70];
    sprintf(cmd, "AT+CIPSTART=\"TCP\",\"%s\",%s", ip, port);
    esp32_send_until_recv(cmd, "OK", "[ESP32] IP address:");
    
    //設置波特率
    esp32_send_until_recv("AT+UART_CUR=921600,8,1,0,3", "OK", "[ESP32] Buad Rate 921600:");
    
    //設置波特率
    HAL_UART_Abort(&huart1);
    huart1.Init.BaudRate = 921600;
    if (HAL_UART_Init(&huart1) != HAL_OK)
    {
        Error_Handler();
    }
    
    HAL_Delay(20);

    //進入透傳模式
    esp32_send_until_recv("AT+CIPMODE=1", "OK", "[ESP32] Transmission Mode:");
    esp32_send_until_recv("AT+CIPSEND", "OK", "[ESP32] Transmission Mode Start:");



    return true;
}

void tcp_send(uint8_t *ptr, uint16_t len)
{
    HAL_UART_Transmit_DMA(&huart1, ptr, len);
}

void tcp_recv(void);