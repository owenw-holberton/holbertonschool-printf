#include <unistd.h>
/**
 * print_integer - prints positive or negative integers and
 * handles bothe signed and decimal integers
 * 
 * @d: integer to write
 * 
 * Return: 1 on success, -1 on error
 */
int print_integer(int d)
{
    int rslt;
    int i;
    char buffer[20];
    int printed;

    rslt = 0;
    i = 0;

    if (d == 0) /*NEEDS A GUARD FOR INPUT OF 012*/
    {
        rslt = write(1, "0", 1);
        if (rslt == 1)
        {
            return (1);
        }
        else
        {
            return (-1);
        }
    }
    if (d < 0)
    {
        write(1, "-", 1);
        d = -d;
    }
    while (d > 0)
    {
        buffer[i] = d % 10 + '0';
        d = d / 10;
        i++;
    }
    i--;
    while (i >= 0)
    {
        rslt = write(1, &buffer[i], 1);
        if (rslt == 1)
        {
            printed += 1;
        }
        else
        {
            return (-1);
        }
    i--;
    }
    return (printed);
}
