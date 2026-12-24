#include "console.h"
#include <conio.h>
#include <errno.h>
#include <io.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

static bool interactive;
static UINT input_page, output_page;

static void restore_console(void) {
    SetConsoleCP(input_page);
    SetConsoleOutputCP(output_page);
}

void init_console(void) {
    interactive = _isatty(_fileno(stdin)) != 0;
    if (interactive) {
        input_page = GetConsoleCP();
        output_page = GetConsoleOutputCP();
        atexit(restore_console);
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    }
}

void clear_screen(void) {
    if (interactive)
        system("cls");
}

bool read_line(char *buffer, size_t size) {
    size_t length = 0;
    int ch;
    fflush(stdout);
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (length + 1 < size)
            buffer[length] = (char)ch;
        ++length;
    }
    if (ch == EOF && !length)
        exit(EXIT_SUCCESS);
    if (length >= size)
        return false;
    buffer[length] = '\0';
    return true;
}

int read_number(void) {
    char line[64], *end;
    do {
        if (!read_line(line, sizeof line))
            return -1;
    } while (!*line);
    errno = 0;
    long number = strtol(line, &end, 10);
    if (errno || end == line || *end || number < 0 || number > INT_MAX)
        return -1;
    return (int)number;
}

bool read_password(char *password, size_t size) {
    if (!interactive)
        return read_line(password, size);
    size_t length = 0;
    int ch;
    while ((ch = _getch()) != '\r') {
        if (ch == 0 || ch == 224) {
            _getch();
            continue;
        }
        if (ch == '\b') {
            if (length) {
                --length;
                printf("\b \b");
            }
            continue;
        }
        if (length + 1 < size)
            password[length] = (char)ch;
        ++length;
        putchar('*');
    }
    if (length >= size)
        return false;
    password[length] = '\0';
    return true;
}

void wait_for_enter(void) {
    char line[64];
    puts("\n按回车返回菜单 / Press Enter to return.");
    read_line(line, sizeof line);
}

