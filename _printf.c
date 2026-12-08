#include <stdio.h>
#include <unistd.h>
#include <stdarg.h>

/**
* base code for printf
*/

int _printf(const char *format, ...)
{
	int i; // index to iterate through the input
	int j; // index for iterating string
	// different data for specifier
	char c;
	char *s;
	va_list args;
	char next_char;
	int total_print;

	i = 0;
	j = 0;
	total_print = 0;

	// go through arguments
	va_start(args, format);
	
	// iterate through the input
	while(format[i])
	{
		// run into specifier prefix
		if (format[i] == '%')
		{
			next_char = format[i+1];
			switch (next_char) {
				case 's':
					s = va_arg(args, char *);
					// iterate through string
					while (s[j] != '\0')
					{
						write(1, &s[j], 1);
						total_print++;
						j++;
					}
					break;
				case 'c':
					c = va_arg(args, int);
					total_print++;
					write(1, &c, 1);
					break;
			}
			// reset j
			j = 0;
			i = i + 2; // specifer has 2 char; %<type>
		}
		else
		{
			write(1, &format[i], 1);
			total_print++;
			i = i + 1;
		}
	}
	va_end(args);
	return total_print;
}
