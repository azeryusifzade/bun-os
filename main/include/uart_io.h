#ifndef UART_IO_H
#define UART_IO_H

#include "driver/uart.h"
#include "esp_err.h"
#include <string.h>
#include <stdint.h>

void uart_init(void);
void print_str(const char *line);
void print_char(char c);
void print_int(int32_t n);
void print_hex(uint32_t n);

char read_char(void);
size_t read_line(char *buffer, size_t capacity);

#endif
