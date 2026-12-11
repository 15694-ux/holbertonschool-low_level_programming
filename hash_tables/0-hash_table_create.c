#include "hash_tables.h"
/**
 * hash_table_create - Creates a hash table
 * @size: Size of hash tables array
 * Return: Pointer of hash table, else 0 on fail
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *hasht;
	unsigned long int i;

	if (size == 0)
	{
		return (NULL);
	}
	hasht = malloc(sizeof(hash_table_t));
	if (hasht == NULL)
	{
		return (NULL);
	}
	hasht->array = malloc(size * sizeof(hash_node_t *));
	if (hasht->array == NULL)
	{
		free(hasht);
		return (NULL);
	}
	hasht->size = size;
	i = 0;
	while (i < size)
	{
		hasht->array[i] = NULL;
		i = i + 1;
	}
	return (hasht);
}
