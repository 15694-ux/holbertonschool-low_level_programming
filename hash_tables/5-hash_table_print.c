#include "hash_tables.h"
/**
 * hash_table_print - Prints the elements of a hash table
 * @ht: Points to hash table
 * Return: nil
 */
void hash_table_print(const hash_table_t *ht)
{
	hash_node_t *temp;
	unsigned long int i;
	int print;

	if (ht == NULL)
		return;
	i = 0;
	printf("{");
	while (i < ht->size)
	{
		temp = ht->array[i];
		while (temp != NULL)
		{
			if (print == 1)
			{
				printf(", ");
			}
			printf("'%s': '%s'", temp->key, temp->value);
			print = 1;
			temp = temp->next;
		}
		i = i + 1;
	}
	printf("}\n");
}
