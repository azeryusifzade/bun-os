#include "uart_out.h"
#include "driver/uart.h"
#include "esp_err.h"
#include <string.h>
#include <stdlib.h>

#define UART_PORT       UART_NUM_0
#define UART_BAUD       115200
#define UART_RX_BUFFER  1024
#define UART_TX_BUFFER  256

void uart_init(void)
{
    const uart_config_t config = 
    {
        .baud_rate  = UART_BAUD,
        .data_bits  = UART_DATA_8_BITS,
        .parity     = UART_PARITY_DISABLE,
        .stop_bits  = UART_STOP_BITS_1,
        .flow_ctrl  = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &config));
    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, UART_RX_BUFFER, UART_TX_BUFFER, 0, NULL, 0));
}

void print_str(const char *line)
{
    if (line == NULL || line[0] == '\0') return;
    uart_write_bytes(UART_PORT, line, strlen(line));
}


void print_char(char c)
{
    uart_write_bytes(UART_PORT, &c, 1);
}

void print_int(int32_t n)
{
    char buf[12];
    itoa(n, buf, 10);
    print_str(buf);
}

void print_hex(uint32_t n)
{
    char buf[9];
    utoa(n, buf, 16);
    print_str("0x");
    print_str(buf);
}