#include "lists.h"
/**
 * insert_dnodeint_at_index - Inserts node a specific index
 * @h: Pointer to the first nodes pointer
 * @idx: Index of where to insert new node
 * @n: Integer to store in node
 * Return: Address of new node, or NULL on fail
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *new, *temp;
	unsigned int i;

	if (idx == 0)
	{
		return (add_dnodeint(h, n));
	}
	temp = *h;
	i = 0;
	while (temp != NULL && i < idx)
	{
		temp = temp->next;
		i = i + 1;
	}
	if (i != idx)
	{
		return (NULL);
	}
	if (temp == NULL)
	{
		return (add_dnodeint_end(h, n));
	}
	new = malloc(sizeof(dlistint_t));
	if (new == NULL)
	{
		return (NULL);
	}
	new->n = n;
	new->next = temp;
	new->prev = temp->prev;
	temp->prev->next = new;
	temp->prev = new;
	return (new);
}
