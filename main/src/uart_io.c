#include "uart_io.h"

#define UART_PORT       UART_NUM_0
#define UART_BAUD       115200
#define UART_RX_BUFFER  1024
#define UART_TX_BUFFER  256

char read_char(void)
{
    uint8_t c;
    
    for(;;)
    {
        int len = uart_read_bytes(UART_PORT, &c, 1, portMAX_DELAY);
        if (len > 0)
        {
            // uart_write_bytes(UART_PORT, &c, 1);
            // print_str("\r\n");
            return (char)c;
        }
    }
}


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
    int i = 0;
    uint32_t num;
    if (n < 0) 
    {
        print_char('-');
        num = 0u - (uint32_t)n;
    } 
    else 
    {
        num = (uint32_t)n;
    }
    do
    {
        buf[i++] = '0' + (num % 10u);
        num /= 10u;
    }while (num > 0u);
    

    while (i > 0)
    {
        print_char(buf[--i]);
    }
}

void print_hex(uint32_t n)
{
    static const char hex[] = "0123456789ABCDEF";
    char buf[10];
    int idx = 0;

    buf[idx++] = '0';
    buf[idx++] = 'x';

    for (int i = 28; i >= 0; i -= 4)
    {
        buf[idx++] = hex[(n >> i) & 0xFu];
    }
    uart_write_bytes(UART_PORT, buf, idx);
}