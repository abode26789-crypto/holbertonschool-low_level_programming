#include <stdlib.h>
#include "lists.h"

/**
 * free_dlistint - release each node in a list
 * @head: first node
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *next;

	while (head != NULL)
	{
		next = head->next;
		free(head);
		head = next;
	}
}
