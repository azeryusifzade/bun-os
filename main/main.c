#include "uart_io.h"

void app_main(void)
{
    uart_init();
    print_str("Hello, \r\n");
    print_int(33);
    print_str("\r\n");
    print_hex(0xDEADBEEF);
    print_str("\r\n");
    read_char();
    print_str("Goodbye, \r\n");
}