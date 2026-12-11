#include "uart_io.h"
#include "shell.h"

void app_main(void)
{
    uart_init();

    shell_init();
    shell_run();
}