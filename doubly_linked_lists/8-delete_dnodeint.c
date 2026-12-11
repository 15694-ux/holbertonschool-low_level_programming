#include "lists.h"
/**
 * delete_dnodeint_at_index - Deletes node at specific index
 * @head: Pointer to first nodes pointer
 * @index: Index of node to delete
 * Return: 1 on success, -1 on fail
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *temp;
	unsigned int i;

	temp = *head;
	i = 0;
	if (temp == NULL)
	{
		return (-1);
	}
	while (temp != NULL && i < index)
	{
		temp = temp->next;
		i = i + 1;
	}
	if (temp == NULL)
	{
		return (-1);
	}
	if (temp->prev != NULL)
	{
		temp->prev->next = temp->next;
	}
	else
	{
		*head = temp->next;
	}
	if (temp->next != NULL)
	{
		temp->next->prev = temp->prev;
	}
	free(temp);
	return (1);
}
