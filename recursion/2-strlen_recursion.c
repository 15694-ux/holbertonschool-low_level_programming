#include "main.h"

/**
 * _strlen_recursion - Returns length of a string
 * @s: Pointer to string
 *
 * Return: length of the string
 */
int _strlen_recursion(char *s)
{
	/* Base case: '\0' is the end of the string, so count nothing */
	if (*s == '\0')
	{
		return (0);
	}
	/* Count the rest of the string, then add 1 for this character */
	return (_strlen_recursion(s + 1) + 1);
}
