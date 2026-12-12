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

	printed = 0;

	switch (spec)
	{
		case 's':
			printed += print_string(va_arg(*args, char *));
			break;
		case 'c':
			printed += print_char(va_arg(*args, int));
			break;
		case 'd':
			printed += print_int(va_arg(*args, int));
			break;
		case 'i':
			printed += print_int(va_arg(*args, int));
			break;
		case '%':
			printed = print_percent();
			break;
		case '\0':
			return (-1);
		default:
			printed += print_percent();
			printed += print_char(spec);
			break;
	}
	return (printed);
}

/**
 * _printf - produces output according to a format
 * @format: the format string, handles %c and %s
 *
 * Return: the number of characters printed
 */
int _printf(const char *format, ...)
{
	int i = 0;
	va_list args;
	int total_print = 0;
	int rslt = 0;

	va_start(args, format);

	if (format == NULL)
		return (-1);

	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			rslt = spec_handler(format[i + 1], &args);
			if (rslt == -1)
			{
				return (-1);
			}
			total_print += rslt;
			i += 2;
		}
		else
		{
			write(1, &format[i], 1);
			total_print++;
			i++;
		}
	}
	va_end(args);
	return (total_print);
}
