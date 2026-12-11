#pragma once

#ifndef SHELL_H
#define SHELL_H

#include "uart_io.h"
#include "commands.h"

void shell_init(void);
void shell_run(void);

#endif