#include "main.h"

/**
 * _print_rev_recursion - prints a string in reverse
 * @s: pointer to the string to print
 *
 * Return: nothing
 */
void _print_rev_recursion(char *s)
{
	if (*s != '\0')
	{
		/* first, deal with all the characters after this one */
		_print_rev_recursion(s + 1);

		/* then print this one, so it comes out after them */
		_putchar(*s);
	}
}
