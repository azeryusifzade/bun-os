#pragma once

#ifndef COMMANDS_H
#define COMMANDS_H

#include "uart_io.h"
#include "esp_chip_info.h"
#include "esp_system.h"
#include "esp_flash.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"

void cmd_help(void);
void cmd_clear(void);
void cmd_version(void);
void cmd_info(void);
void cmd_uptime(void);

#endif