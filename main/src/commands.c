#include "commands.h"

void cmd_help(void)
{
    print_str("Available commands:\r\n");
    print_str("\thelp\t\t- Show this help message\r\n");
    print_str("\tclear\t\t- Clear the screen\r\n");
    print_str("\tversion\t\t- Show version information\r\n");
}

void cmd_version(void)
{
    print_str("\tMini-OS version 1.0\r\n");
}

void cmd_clear(void)
{
    print_str("\033[2J\033[H");
    print_str("\r\n\r\n\r\n");
}
