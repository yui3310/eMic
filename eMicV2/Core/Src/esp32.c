

#include "esp32.h"
#include "cmsis_os2.h"
#include "stm32f446xx.h"
#include <stdint.h>
#include <string.h>


void esp32_send(const char* cmd)
{
    char buf[100];
    sprintf(buf, "%s\r\n", cmd);
    uint16_t len = (uint16_t)strlen(buf);

    HAL_UART_Transmit(&huart1, (uint8_t*)buf, len, 1000);


}

void esp32_send_until_recv(const char* cmd, const char* recv_cmd, const char* label)
{
    esp32_send(cmd);

    uint8_t buffer[100];

    uint32_t start = osKernelGetTickCount();

    bool isPrintError = true;

    do
    {
        esp32_recv(buffer, sizeof(buffer));

        //錯誤
        if(strstr((const char*)buffer, "ERROR") != NULL)
        {
            printf("%s:%s -錯誤-\n", label, buffer);
        }

        osDelay(1);

        //5秒
        uint32_t end = osKernelGetTickCount();
        uint32_t _elapsed = end - start;
        if(_elapsed > 10000 && isPrintError)
        {   
            printf("[Time out] esp32 AT CMD Timeout %s\n", label);
            if(strstr(cmd, "AT+RST") != NULL)
            {
                NVIC_SystemReset();
            }
            isPrintError = false;
        }

    } while(strstr((const char*)buffer, recv_cmd) == NULL);

    printf("%s:%s\n", label, buffer);
    isPrintError = true;
}

void esp32_recv(uint8_t* buffer, uint16_t len)
{
    memset(buffer, 0, len);

    HAL_UART_Receive(&huart1, buffer, len, 1000);

}