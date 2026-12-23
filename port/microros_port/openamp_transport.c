#include "FreeRTOS.h"
#include "stream_buffer.h"
#include "virt_uart.h"
#include <uxr/client/transport.h>

static StreamBufferHandle_t uros_rx_stream = NULL;

void uros_virt_uart_rx_cb(VIRT_UART_HandleTypeDef *huart) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    log_info("uros_virt_uart_rx_cb\n\r");
    if (uros_rx_stream && huart->RxXferSize > 0) {
        xStreamBufferSendFromISR(uros_rx_stream, huart->pRxBuffPtr, huart->RxXferSize, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

bool cubemx_transport_open(struct uxrCustomTransport *transport) {
    log_info("cubemx_transport_open\n\r");
    VIRT_UART_HandleTypeDef *huart = (VIRT_UART_HandleTypeDef *)transport->args;
    uros_rx_stream = xStreamBufferCreate(2048, 1);
    return (uros_rx_stream != NULL) && (VIRT_UART_RegisterCallback(huart, VIRT_UART_RXCPLT_CB_ID, uros_virt_uart_rx_cb) == VIRT_UART_OK);
}

bool cubemx_transport_close(struct uxrCustomTransport *transport) {
    (void)transport;
    log_info("cubemx_transport_close\n\r");
    if (uros_rx_stream) { vStreamBufferDelete(uros_rx_stream); uros_rx_stream = NULL; }
    return true;
}

size_t cubemx_transport_write(struct uxrCustomTransport *transport, const uint8_t *buf, size_t len, uint8_t *err) {
    (void)err;
    log_info("cubemx_transport_write\n\r");
    VIRT_UART_HandleTypeDef *huart = (VIRT_UART_HandleTypeDef *)transport->args;
    return (VIRT_UART_Transmit(huart, (uint8_t *)buf, len) == VIRT_UART_OK) ? len : 0;
}

size_t cubemx_transport_read(struct uxrCustomTransport *transport, uint8_t *buf, size_t len, int timeout, uint8_t *err) {
    log_info("cubemx_transport_read\n\r");
    (void)transport; (void)err;
    return xStreamBufferReceive(uros_rx_stream, buf, len, pdMS_TO_TICKS(timeout));
}
