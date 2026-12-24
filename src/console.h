#pragma once
#include <stdbool.h>
#include <stddef.h>

void init_console(void);
void clear_screen(void);
bool read_line(char *buffer, size_t size);
int read_number(void);
bool read_password(char *password, size_t size);
void wait_for_enter(void);
