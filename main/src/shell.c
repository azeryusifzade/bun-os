#include "shell.h"

#define COMMAND_BUFFER_SIZE 64

static char command_buffer[COMMAND_BUFFER_SIZE];

static void exec_command(CSTR command)
{
    if (strcmp(command, "help") == 0)
    {
        cmd_help();
    }
    else if (strcmp(command, "version") == 0)
    {
        cmd_version();
    }
    else if (strcmp(command, "clear") == 0)
    {
        cmd_clear();
    }
    else if (strcmp(command, "info") == 0)
    {
        cmd_info();
    }
    else if (strcmp(command, "uptime") == 0)
    {
        cmd_uptime();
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
    cmd_clear();
    print_str("Welcome to Bun-OS\r\n");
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