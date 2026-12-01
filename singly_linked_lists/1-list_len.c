#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "lists.h"
/**
 * list_len - Prints the length of the list
 * @h: Header to point to
 * Return: Count
 */
size_t list_len(const list_t *h)
{
	size_t count = 0;

	while (h != NULL)
	{
		if (h->str == NULL)
			return (1);
		h = h->next;
		count = count + 1;
	}
	return (count);
}
