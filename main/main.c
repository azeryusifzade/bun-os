#include "uart_out.h"

void app_main(void)
{
    uart_init();
    print_str("Hello, \r\n");
    print_int(32);
    print_str("\r\n");
    print_hex(0xDEADBEEF);
}