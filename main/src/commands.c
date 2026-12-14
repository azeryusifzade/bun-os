#include "commands.h"

void cmd_help(void)
{
    print_str("Available commands:\r\n");
    print_str("\thelp\t\t- Show this help message\r\n");
    print_str("\tclear\t\t- Clear the screen\r\n");
    print_str("\tversion\t\t- Show version information\r\n");
    print_str("\tinfo\t\t- Show system information\r\n");
}

void cmd_version(void)
{
    print_str("\tBun-OS version 1.0\r\n");
}

void cmd_clear(void)
{
    print_str("\033[2J\033[3J\033[H");
}

void cmd_info(void)
{
    esp_chip_info_t chip_info;
    U4 flash_size;

    esp_chip_info(&chip_info);

    print_str("Chip Info:\r\n");

    print_str("\tChip model:\t");
    print_int(chip_info.model);
    print_str("\r\n");

    print_str("\tChip features:\t");
    print_int((U4)chip_info.features);
    print_str("\r\n");

    print_str("\tChip revision:\t");
    print_int((U2)chip_info.revision);
    print_str("\r\n");

    print_str("\tCPU cores:\t");
    print_int((U1)chip_info.cores);
    print_str("\r\n");

    print_str("\tUptime:\t\t");
    print_int((S8)esp_timer_get_time() / 1000000);
    print_str(" s\r\n");
    
    print_str("\tFlash size:\t");
    if (esp_flash_get_size(nullptr, &flash_size) == ESP_OK)
    {
        print_int((S4)flash_size);
        print_str(" bytes\t");
        print_int((S4)(flash_size / 1024));
        print_str(" KB\t");
        print_int((S4)(flash_size / (1024 * 1024)));
        print_str(" MB\r\n");
    }
    else
    {
        print_str("Unknown\r\n");
    }

    print_str("\tTotal heap:\t");
    print_int((SIZE)heap_caps_get_total_size(MALLOC_CAP_DEFAULT));
    print_str(" bytes\t");
    print_int((SIZE)heap_caps_get_total_size(MALLOC_CAP_DEFAULT) / 1024);
    print_str(" KB\t");
    print_str("\r\n");

    print_str("\tFree heap:\t");
    print_int((S4)esp_get_free_heap_size());
    print_str(" bytes\t");
    print_int((S4)(esp_get_free_heap_size() / 1024));
    print_str(" KB\r\n");

    print_str("\tMinimum heap:\t");
    print_int((S4)esp_get_minimum_free_heap_size());
    print_str(" bytes\t");
    print_int((S4)(esp_get_minimum_free_heap_size() / 1024));
    print_str(" KB\r\n");

    print_str("\tLargest block:\t");
    print_int((SIZE)heap_caps_get_largest_free_block(MALLOC_CAP_DEFAULT));
    print_str(" bytes\t");
    print_int((SIZE)heap_caps_get_largest_free_block(MALLOC_CAP_DEFAULT) / 1024);
    print_str(" KB\r\n");
}

void cmd_uptime(void)
{
    print_str("\tUptime:\t");
    print_int((S8)esp_timer_get_time() / 1000000);
    print_str(" s\r\n");
}