#ifndef MAIN_H
#define MAIN_H
/*
 * _putchar - _putchar - writes the character c to stdout
 *
 * _puts_recursion - function that prints a string, followed by a new line.
 *
 * _print_rev_recursion - function that prints a string in reverse.
 *
 * _strlen_recursion - function that returns the length of a string.
 *
 * factorial - function that returns the factorial of a given number.
 *
 * _pow_recursion - function that returns the value of x raised to the power of
 *	y.
 * _sqrt_recursion - function that returns the natural square root of a number.
 *
 * is_prime_number - function that determines if a number is prime.
 */
int _putchar(char c);
void _puts_recursion(char *s);
void _print_rev_recursion(char *s);
int _strlen_recursion(char *s);
int factorial(int n);
int _pow_recursion(int x, int y);
int _sqrt_recursion(int n);
int is_prime_number(int n);

#endif