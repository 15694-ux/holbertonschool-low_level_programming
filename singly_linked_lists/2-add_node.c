#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lists.h"
/**
 * add_node - Places a new node at the top of a link list
 * @head: Head of list
 * @str: String to move
 * Return: Address of new element, NULL if failed
 */
list_t *add_node(list_t **head, const char *str)
{
	list_t *new; /* Pointer to node to be created */
	char *dup; /* Pointer to duplicated string */
	unsigned int len; /* Holds length of string */

	len = 0;

	if (head == NULL || str == NULL) /* Validate inputs, won't dereference NULL */
		return (NULL);

	new = malloc(sizeof(list_t)); /* Allocate memory for node */

	if (new == NULL) /* If malloc fails, nothing to clean up, just failure */
		return (NULL);

	dup = strdup(str); /* Duplicate string to its own node */

	if (dup == NULL) /* In case strdup fails, release memory */
	{
		free(new);
		return (NULL);
	}

	while (dup[len]) /*Counts characters in dup string */
		len = len + 1;

	new->str = dup; /* Stores duplicated string */
	new->len = len; /* Stores strings length */
	new->next = *head; /* Links the new node to current first node */

	*head = new; /* Makes the new node the head of the list */

	return (new); /* Returns the address of the new node */
}
