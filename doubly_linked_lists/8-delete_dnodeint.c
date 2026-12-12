#include <stdlib.h>
#include "lists.h"

/**
 * delete_dnodeint_at_index - remove a node at a given position
 * @head: address of the head pointer
 * @index: zero-based position of the node to remove
 *
 * Return: 1 on success, or -1 if the index is invalid
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *node;

	if (head == NULL)
		return (-1);

	node = *head;
	while (node != NULL && index > 0)
	{
		node = node->next;
		index--;
	}
	if (node == NULL)
		return (-1);

	if (node->prev != NULL)
		node->prev->next = node->next;
	else
		*head = node->next;
	if (node->next != NULL)
		node->next->prev = node->prev;
	free(node);

	return (1);
}
