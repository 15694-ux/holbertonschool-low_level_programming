#include "main.h"

/**
 * _puts_recursion - Prints a string, followed by a new line.
 * @s: Pointer to the string to print
 *
 * Return: nothing
 */
void _puts_recursion(char *s)
{
	/* '\0' marks the end of a string, so check we aren't there yet */
	if (*s != '\0')
	{
		/* Print the character that s is pointing to right now */
		_putchar(*s);

		/* Move s to the next character, then call this function again
		 Unlike i++ (i = i + 1) this iterates before loop*/
		_puts_recursion(++s);
	}
	else
	{
		/* Base case: end of the string, print a new line and stop */
		_putchar('\n');
	}
}
