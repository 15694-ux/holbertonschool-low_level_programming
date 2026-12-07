#include <stdio.h>
#include <stdarg.h>
#include "main.h"
/**
 * main - Prints number of arguments passed
 * @argc: Number of command line arguments
 * @argv: Array of command line argument strings
 * Return: Always 0
 */
int main(int argc, char *argv[])
{
	(void)argv; /** argv unusued, this prevents the unused parameter from erroring compiler **/
	printf("%d\n", argc - 1); /** argc - 1 prevent program from printing program name **/
	return (0);
}
