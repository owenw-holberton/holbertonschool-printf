#include <unistd.h>

/**
 * print_string - iterate through array of char one and write one out one at
 * a time
 *
 * @s: string to write
 *
 * Return: number of char printed or -1 on error
 */
int print_string(char *s)
{
	int i;
	int printed;
	int rslt;

	i = 0;
	printed = 0;
	rslt = 0;
	
	if (s == NULL)
	{
		s = "(null)";
	}

	while (s[i] != '\0')
	{
		rslt = write(1, &s[i], 1);
		if (rslt == 1)
		{
			printed += 1;
		}
		else
		{
			return (-1);
		}
		i++;
	}
	return (printed);
}

/**
 * print_char - print a char
 *
 * @c: char to write
 *
 * Return: 1 on success, -1 on error
 */
int print_char(char c)
{
	int rslt;

	rslt = 0;
	rslt = write(1, &c, 1);
	if (rslt == -1)
	{
		return (-1);
	}
	else
	{
		return (1);
	}
}

/**
 * print_percent - print a percent sign
 *
 * @percent: the percent character to write
 *
 * Return: 1 on success, -1 on error
 */
int print_percent(char percent)
{
	int rslt;

	rslt = 0;
	rslt = write(1, &percent, 1);
	if (rslt == 1 && percent == '%')
	{
		return (1);
	}
	else
	{
		return (-1);
	}
}
