#include <unistd.h>
#include <stdarg.h>
#include "main.h"

/**
 * print_string - writes a string to stdout
 * @s: the string to write
 *
 * Return: the number of characters printed
 */
int print_string(char *s)
{
	int j;

	j = 0;
	while (s[j] != '\0')
	{
		write(1, &s[j], 1);
		j++;
	}
	return (j);
}

/**
 * _printf - produces output according to a format
 * @format: the format string, handles %c and %s
 *
 * Return: the number of characters printed
 */
int _printf(const char *format, ...)
{
	int i;
	char c;
	char *s;
	va_list args;
	char next_char;
	int total_print;

	i = 0;
	total_print = 0;
	va_start(args, format);

	while (format[i])
	{
		if (format[i] == '%')
		{
			next_char = format[i + 1];
			switch (next_char)
			{
			case 's':
				s = va_arg(args, char *);
				total_print += print_string(s);
				break;
			case 'c':
				c = va_arg(args, int);
				write(1, &c, 1);
				total_print++;
				break;
			}
			i = i + 2;
		}
		else
		{
			write(1, &format[i], 1);
			total_print++;
			i = i + 1;
		}
	}
	va_end(args);
	return (total_print);
}
