#include "hash_tables.h"
/**
 * hash_djb2 - Generates a hash using given algorithm
 * @str: String used to generate hash
 * Return: Generated hash
 */
unsigned long int hash_djb2(const unsigned char *str)
{
	unsigned long int hash;
	int c;

	hash = 5381;
	while (*str != '\0')
	{
		c = *str;
		hash = (hash * 33) + c;
		str = str + 1;
	}
	return (hash);
}
