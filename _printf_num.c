#include "main.h"

/**
 * print_digits - recursively print an unsigned number, most significant
 * digit first
 *
 * @n: number to print
 *
 * Return: number of digits printed
 */
int print_digits(unsigned int n)
{
	int printed;

	printed = 0;

	if (n >= 10)
		printed += print_digits(n / 10);

	printed += print_char('0' + (n % 10));
	return (printed);
}

/**
 * print_int - print a signed integer in base 10
 *
 * @n: integer to print
 *
 * Return: number of characters printed (including the sign)
 */
int print_int(int n)
{
	int printed;
	unsigned int num;

	printed = 0;

	if (n < 0)
	{
		printed += print_char('-');
		num = -(unsigned int)n;
	}
	else
	{
		num = n;
	}

	printed += print_digits(num);
	return (printed);
}
