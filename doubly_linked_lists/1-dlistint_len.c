#include "lists.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
/**
 * dlistint_len - Counts nodes of doubly linked lists
 * @h: Header to point to
 * Return: Count
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t count = 0;

	while (h != NULL)
	{
		h = h->next;
		count = count + 1;
	}
	return (count);
}
