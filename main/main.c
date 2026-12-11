#include "uart_io.h"

void app_main(void)
{
    uart_init();
    
    char input[128];
    
    for (;;)
    {
        print_str("Test enter some text:\r\n");
        read_line(input, sizeof(input));
        print_str("You entered: ");
        print_str(input);
        print_str("\r\n"); 
        print_str("Length: ");
        print_int((S4)strlen(input));
        print_str("\r\n");
    }
}