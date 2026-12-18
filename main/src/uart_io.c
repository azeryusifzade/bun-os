#include "uart_io.h"

#define UART_PORT       UART_NUM_0
#define UART_BAUD       115200
#define UART_RX_BUFFER  1024
#define UART_TX_BUFFER  256
#define KEY_ETX         3
#define KEY_ESC         27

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
    SIZE i = sizeof(buf);
    U4 num = (n < 0) ? (0u - (U4)n) : (U4)n;

    do
    {
        buf[--i] = (char)('0' + (num % 10u));
        num /= 10u;
    } while (num > 0u);

    if (n < 0) buf[--i] = '-';

    uart_write_bytes(UART_PORT, &buf[i], sizeof(buf) - i);
}

void print_hex(U4 n)
{
    static const char hex[] = "0123456789ABCDEF";
    char buf[10];

    buf[0] = '0';
    buf[1] = 'x';

    for (int i = 0; i < 8; i++)
    {
        buf[2 + i] = hex[(n >> (28 - 4 * i)) & 0xFu];
    }

    uart_write_bytes(UART_PORT, buf, sizeof(buf));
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

    static U1 skip_lf = 0;
    U1 esc = 0;
    SIZE index = 0;

    for (;;)
    {
        char c = read_char();

        if (skip_lf)
        {
            skip_lf = 0;
            if (c == '\n') continue;
        }

        if (esc == 1)
        {
            esc = (c == '[' || c == 'O') ? 2 : 0;
            continue;
        }

        if (esc == 2)
        {
            if (c >= 0x40 && c <= 0x7E) esc = 0;    // final byte ends the sequence
            continue;
        }

        if (c == KEY_ESC)
        {
            esc = 1;
            continue;
        }

        if (c == KEY_ETX)
        {
            print_str("^C\r\n");
            buffer[0] = '\0';
            return 0;
        }

        if (c == '\r' || c == '\n')
        {
            skip_lf = (c == '\r');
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

        if (c >= 32 && c <= 126 && index < capacity - 1)
        {
            buffer[index++] = c;
            print_char(c);
        }
    }
}