
#ifndef __WIFI_H


#include <stdint.h>
#include <stdbool.h>

enum WIFI_MODE
{
    station = 1,
    AP      = 2,
} ;

bool wifi_init(enum WIFI_MODE wifi_mode);




#endif