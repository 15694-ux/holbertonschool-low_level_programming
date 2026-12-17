#include "main.h"

/**
 * sqrt_helper - searches for the natural square root of n
 * @n: number to find the square root of
 * @i: current number being tested
 *
 * Return: natural square root of n, or -1 if none exists
 */
int sqrt_helper(int n, int i)
{
	/* return i if the square of i equals n */
	if (((long)i * i) == n)
		return (i);

	/* return -1 if the square of i is greater than n */
	if (((long)i * i) > n)
		return (-1);

	/* test the next value of i */
	return (sqrt_helper(n, i + 1));
}

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: number to calculate the square root of
 *
 * Return: natural square root of n, or -1 if none exists
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	if (n == 0)
		return (0);

	return (sqrt_helper(n, 1));
}
