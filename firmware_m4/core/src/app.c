#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdint.h>

#include <FreeRTOS.h>

#include "openamp_log.h"
#include "virt_uart.h"

void init(void){
    log_info("log info init\r\n");
}

void setup(void){
    vTaskStartScheduler();
}