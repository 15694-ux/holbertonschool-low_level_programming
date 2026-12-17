#include "main.h"

/**
 * _pow_recursion - returns x raised to the power of y
 * @x: base number
 * @y: exponent
 *
 * Return: x to the power of y, or -1 if y is negative
 */
int _pow_recursion(int x, int y)
{
	/* A negative power can't give a whole number, so return -1 */
	if (y < 0)
		return (-1);

	/* Base case: Anything to the power of 0 is 1, so stop here */
	if (y == 0)
		return (1);

	/* Multiply x by x raised to one power lower */
	return (x * _pow_recursion(x, y - 1));
}
