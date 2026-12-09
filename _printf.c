#include <stdio.h>
#include <unistd.h>
#include <stdarg.h>

int write_count(const char *arg_ptr)
{
	write(1, arg_ptr, 1);
	return(1);
}

int _printf(const char *format, ...)
{
	int i; /* index to iterate through the input */
	int j; /* index for iterating string */
	/* different data for specifier */
	char c_arg;
	char *s_arg;
	char buffer[20];
	int d_arg;
	va_list args;
	char next_char;
	int total_print;

	i = 0;
	j = 0;
	total_print = 0;

	/* go through arguments */
	va_start(args, format);
	
	/* iterate through the input */
	while(format[i])
	{
		/* run into specifier prefix */
		if (format[i] == '%')
		{
			next_char = format[i+1];
			switch (next_char) {
				case '%':
						total_print = total_print + write_count("%");
						break;
				case 's':
						s_arg = va_arg(args, char *);
						while (s_arg[j] != '\0')
						{
							total_print = total_print + write_count(&s_arg[j]);
							j++;
						}
					break;
				case 'c':
						c_arg = va_arg(args, int);
						total_print = total_print + write_count(&c_arg);
						break;
				case 'd':
						d_arg = va_arg(args, int);
						if (d_arg == 0)
						{
							write(1, "0", 1);
							total_print++;
						}
						if (d_arg < 0)
						{
							write(1, "-", 1);
							d_arg = -d_arg;
						}
						while (d_arg > 0)
						{
							buffer[j] = d_arg % 10 + '0';
							d_arg = d_arg / 10;
							j++;
						}
						j--;
						while (j >= 0)
						{
							write(1, &buffer[j], 1);
							total_print++;
							j--;
						}
						break;
				}	
			/* reset j */
			j = 0;
			i = i + 2; /* specifer has 2 char; %<type> */
		}
		else
		{
			total_print = total_print + write_count(&format[i]);
			i = i + 1;
		}
	}
	va_end(args);
	return total_print;
}
