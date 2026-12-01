#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "lists.h"
/**
 * add_node_end - Adds a node to the end of a linked list
 * @head: Head of list
 * @str: To be added at end
 * Return: Address of new node, NULL if invalid
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new, *current;
	unsigned int len;

	if (head == NULL || str == NULL)
	{
		return (NULL);
	}
	len = 0;
	while (str[len])
	{
		len = len + 1;
	}
	new = malloc(sizeof(list_t)); /* Allocate mem */
	if (new == NULL)
	{
		return (NULL);
	}
	new->str = strdup(str);
	if (new->str == NULL)
	{
		free(new);
		return (NULL);
	}
	new->len = len;
	new->next = NULL;

	if (*head == NULL)
	{
		*head = new;
		return (new);
	}
	current = *head;
	while (current->next)
	{
		current = current->next;
	}
	current->next = new;
	return (new);
}
