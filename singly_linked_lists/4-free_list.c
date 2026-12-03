#include <stdlib.h>
#include "lists.h"
/**
 * free_list - Frees nodes in a linked list
 * @head: Head of linked list
 * Return: No value required
 */
void free_list(list_t *head)
{
	list_t *temp;

	while (head != NULL)
	{
		temp = head->next;
		free(head->str);
		free(head);
		head = temp;
	}
}
