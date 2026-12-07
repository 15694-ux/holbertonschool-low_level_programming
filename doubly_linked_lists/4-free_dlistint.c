#include "lists.h"
/**
 * free_dlistint - Frees nodes in a linked list
 * @head: First node of linked list
 * Return: No value required
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *temp;

	while (head != NULL)
	{
		temp = head->next;
		free(head);
		head = temp;
	}
}
