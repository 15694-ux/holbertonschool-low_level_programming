#include "lists.h"
/**
 * get_dnodeint_at_index - Detects specified node in list
 * @head: Head of list
 * @index: Specified location
 * Return: Index, else NULL
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int i;

	i = 0;
	while (head != NULL)
	{
		if (i == index)
		{
			return (head);
		}
		else
		{
			i = i + 1;
			head = head->next;
		}
	}
	return (NULL);
}
