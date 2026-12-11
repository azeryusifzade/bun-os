#include "shell.h"
#include "uart_io.h"

#define COMMAND_BUFFER_SIZE 64

static char command_buffer[COMMAND_BUFFER_SIZE];

static void exec_command(CSTR command)
{
    if (strcmp(command, "help") == 0)
    {
        print_str("Available commands:\r\n");
        print_str("\thelp\t\t- Show this help message\r\n");
        print_str("\tclear\t\t- Clear the screen\r\n");
        print_str("\tversion\t\t- Show version information\r\n");
    }
    else if (strcmp(command, "version") == 0)
    {
        print_str("Mini-OS version 1.0\r\n");
    }
    else if (strcmp(command, "clear") == 0)
    {
        print_str("\033[2J\033[H");
        print_str("\r\n\r\n\r\n");
    }
    else if(command[0] != '\0')
    {
        print_str("Unknown command: ");
        print_str(command);
        print_str("\r\n");
    }
}

void shell_init(void)
{
    print_str("Welcome to Mini-OS\r\n");
    print_str("Type help for commands\r\n");
}

void shell_run(void)
{
    for (;;)
    {
        print_str("Shell> ");
        read_line(command_buffer, COMMAND_BUFFER_SIZE);
        exec_command(command_buffer);
    }
}