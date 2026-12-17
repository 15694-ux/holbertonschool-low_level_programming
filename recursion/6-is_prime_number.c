#include "main.h"

/**
 * prime_helper - searches for a divisor of n, starting from i
 * @n: number being tested
 * @i: current divisor being tested
 *
 * Return: 1 if n is prime, otherwise 0
 */
int prime_helper(int n, int i)
{
	/* return 1 if the square of i is greater than n */
	if (((long)i * i) > n)
		return (1);
	/* return 0 if n is divisible by i */
	if ((n % i) == 0)
		return (0);
	/* test the next divisor */
	return (prime_helper(n, i + 1));
}

/**
 * is_prime_number - determines whether a number is prime
 * @n: number to be tested
 *
 * Return: 1 if n is prime, otherwise 0
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	return (prime_helper(n, 2));
}
