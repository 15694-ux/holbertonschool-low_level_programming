#include "hash_tables.h"
/**
 * create_node - Creates a hash table node
 * @key: Key stored in a node
 * @value: Value stored in the node
 * Return: Pointer to a node, else NULL on fail
 */
static hash_node_t *create_node(const char *key, const char *value)
{
	hash_node_t *new;

	new = malloc(sizeof(hash_node_t));
	if (new == NULL)
		return (NULL);
	new->key = strdup(key);
	new->value = strdup(value);
	if (new->key == NULL || new->value == NULL)
	{
		free(new->value);
		free(new->key);
		free(new);
		return (NULL);
	}
	return (new);
}
/**
 * hash_table_set - Adds to or updates an element of a hash table
 * @ht: Points to hash table
 * @key: Key connected to an element
 * @value: Value of the key
 * Return: 1 on success, else 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *new, *temp;
	unsigned long int index;
	char *copy;

	if (ht == NULL || key == NULL || *key == '\0' || value == NULL)
		return (0);
	index = key_index((const unsigned char *)key, ht->size);
	temp = ht->array[index];
	while (temp != NULL)
	{
		if (strcmp(temp->key, key) == 0)
		{
			copy = strdup(value);
			if (copy == NULL)
			{
				return (0);
			}
			free(temp->value);
			temp->value = copy;
			return (1);
		}
		temp = temp->next;
	}
	new = create_node(key, value);
	if (new == NULL)
		return (0);
	new->next = ht->array[index];
	ht->array[index] = new;
	return (1);
}
