#include <stdlib.h>
#include "lists.h"

/**
 * free_list - Release all string copies and nodes in a list.
 * @head: First node in the list.
 */
void free_list(list_t *head)
{
	list_t *next;

	while (head != NULL)
	{
		next = head->next;
		free(head->str);
		free(head);
		head = next;
	}
}
