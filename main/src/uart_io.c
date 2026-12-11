#include "uart_io.h"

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

void print_str(CSTR line)
{
    if (line == NULL || line[0] == '\0') return;
    uart_write_bytes(UART_PORT, line, strlen(line));
}

void print_char(char c)
{
    uart_write_bytes(UART_PORT, &c, 1);
}

void print_int(S4 n)
{
    char buf[12];
    int i = 0;
    U4 num;

    if (n < 0) 
    {
        print_char('-');
        num = 0u - (U4)n;
    } 
    else 
    {
        num = (U4)n;
    }

    do
    {
        buf[i++] = '0' + (num % 10u);
        num = num / 10u;
    }while (num > 0u);
    

    while (i > 0)
    {
        print_char(buf[--i]);
    }
}

void print_hex(U4 n)
{
    const char hex[] = "0123456789ABCDEF";
    print_str("0x");

    for (int i = 28; i >= 0; i -= 4)
    {
        U4 digit = (n >> i) & 0xF;
        print_char(hex[digit]);
    }
}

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

SIZE read_line(STR buffer, SIZE capacity)
{
    if (buffer == NULL || capacity < 2) return 0;
    SIZE index = 0;
    static int skip = 0;

    for(;;)
    {
        char c = read_char();
        
        if (skip)
        {
            skip = 0;
            if (c == '\n') continue;
        }

        if (c == '\r')
        {
            skip = 1;
            buffer[index] = '\0';
            print_str("\r\n");
            return index;
        }

        if (c == '\n')
        {
            buffer[index] = '\0';
            print_str("\r\n");
            return index;
        }

        if (c == '\b' || c == 127)
        {
            if (index > 0)
            {
                index--;
                print_str("\b \b");
            }
            continue;
        }

        if (c >= 32 && c <= 126)
        {
            if (index < capacity - 1)
            {
                buffer[index++] = c;
                print_char(c);
            }
        }
    }
}