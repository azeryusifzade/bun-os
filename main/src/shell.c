#include "shell.h"

#define COMMAND_BUFFER_SIZE 64

typedef struct
{
    CSTR name;
    CSTR desc;
    void (*run)(void);
}Command;

static const Command commands[] =
{
    { "help",    "Show this help message",   shell_help  },
    { "clear",   "Clear the screen",         cmd_clear   },
    { "version", "Show version information", cmd_version },
    { "info",    "Show system information",  cmd_info    },
    { "uptime",  "Show system uptime",       cmd_uptime  },
};

#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))\

static char command_buffer[COMMAND_BUFFER_SIZE];

void shell_help(void)
{
    print_str("Available commands:\r\n");

    for (SIZE i = 0; i < COMMAND_COUNT; i++)
    {
        print_str("\t");
        print_str(commands[i].name);
        print_str(str_len(commands[i].name) < 8 ? "\t\t- " : "\t- ");
        print_str(commands[i].desc);
        print_str("\r\n");
    }
}

static STR trim(STR s)
{
    while (*s == ' ') s++;

    SIZE n = str_len(s);
    while (n > 0 && s[n - 1] == ' ') s[--n] = '\0';

    return s;
}

static void exec_command(CSTR command)
{
    if (command[0] == '\0') return;

    for (SIZE i = 0; i < COMMAND_COUNT; i++)
    {
        if (str_cmp(command, commands[i].name) == 0)
        {
            commands[i].run();
            return;
        }
    }

    print_str("Unknown command: ");
    print_str(command);
    print_str("\r\n");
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