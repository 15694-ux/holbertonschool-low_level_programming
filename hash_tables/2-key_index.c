#include "hash_tables.h"
/**
 * key_index - Generates array index of given key
 * @key: Key to generate an index for
 * @size: Size of hash table array
 * Return: Index of the key/value
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash;

	hash = (hash_djb2(key) % size);
	return (hash);
}
