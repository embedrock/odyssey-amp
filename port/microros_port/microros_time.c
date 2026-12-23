#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>

// Эта функция автоматически подхватывается micro-ROS при линковке
int64_t uxr_millis(void) {
    // xTaskGetTickCount() возвращает количество тиков операционной системы.
    // Умножаем на длительность одного тика в миллисекундах (обычно 1 мс).
    return (int64_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}