#include <unistd.h>
#include <stdarg.h>
#include "main.h"

/**
 * spec_handler - based on the specifier, call the specifier's corresponding
 * helper function
 *
 * @spec: the specifier (one char)
 * @args: argument list
 *
 * Return: number of character printed, or -1 on error
 */
int spec_handler(char spec, va_list *args)
{
	int printed;
	char *s;
	char c;
	int d;
	int i;

	printed = 0;

	switch (spec)
	{
		case 's':
			s = va_arg(*args, char *);
			printed += print_string(s);
			break;
		case 'c':
			c = va_arg(*args, int);
			printed += print_char(c);
			break;
		case '%':
			printed = print_percent(spec);
			break;
		case 'd':
			d = va_arg(*args, int);
			printed += print_integer(d);
			break;
		case 'i':
			i = va_arg(*args, int);
			printed += print_integer(i);
			break;
		default:
			return -1;
	}
	return printed;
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
	va_list args;
	char next_char;
	int total_print;
	int rslt;

	i = 0;
	total_print = 0;
	rslt = 0;

	va_start(args, format);

	if (format == NULL)
		return (-1);

	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{	
			next_char = format[i + 1];
			if (next_char != 'd' && next_char != 'c' && next_char != 'i' && next_char != 's' && next_char != '%')
			{
				write(1, "%", 1);
				write(1, &format[i + 1], 1);
				total_print++;
				i += 2;
			}
			else
			{
				rslt = spec_handler(next_char, &args);
				if (rslt == -1)
				{
					break;
				} 
				total_print += rslt;
				i += 2;
			}
		}
		write(1, &format[i], 1);
		total_print++;
		i++;
	}
	va_end(args);
	return (total_print);
}
