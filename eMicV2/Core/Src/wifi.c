

#include "wifi.h"
#include "cmsis_os2.h"
#include "usart.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp32.h"



bool wifi_init(enum WIFI_MODE wifi_mode)
{
    
    esp32_send_until_recv("AT+RST", "ready", "[ESP32] reset");           //reset ESP32
    
    esp32_send("AT+CWINIT=1");       //初始化wifi
    osDelay(100);

    //設置wifi模式
    if(wifi_mode == station)
    {
        esp32_send_until_recv("AT+CWMODE=1", "OK", "[ESP32] wifi_mode");       //station

        //每隔一秒重連AP，嘗試100次
        // esp32_send_until_recv("AT+CWRECONNCFG=1,100", "OK", "[ESP32] wifi_AP_reconnect");   

        //設置SSID 密碼
        esp32_send_until_recv("AT+CWJAP=\"TP_LINK_0721_24\",\"jimmy940808_24\"", "OK", "[ESP32] wifi_AP_settings");   

        //查詢是否成功連接
        esp32_send_until_recv("AT+CWJAP?", "OK", "[ESP32] wifi_AP_IsConnect"); 
    }
    else if(wifi_mode == AP)
    {
        /*...........開發中-不使用-...................*/
        return false;
        esp32_send_until_recv("AT+CWMODE=2", "OK", "[ESP32] wifi_mode");      //AP
    }
    
    


    return true;
}

