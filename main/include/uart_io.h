#pragma once

#ifndef UART_IO_H
#define UART_IO_H

#include "types.h"
#include "driver/uart.h"
#include "esp_err.h"
#include <string.h>

void uart_init(void);
void print_str(CSTR line);
void print_char(char c);
void print_int(S4 n);
void print_hex(U4 n);

char read_char(void);
SIZE read_line(STR buffer, SIZE capacity);

#endif
