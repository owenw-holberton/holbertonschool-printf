#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

int _printf(const char *format, ...);
int print_string(char *s);
int print_char(char c);
int print_percent(char percent);
int print_integer(int d);
int spec_handler(char spec, va_list *args);

#endif