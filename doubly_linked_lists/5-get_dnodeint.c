#include "lists.h"

/**
 * get_dnodeint_at_index - find a node by its position
 * @head: first node
 * @index: zero-based position
 *
 * Return: node at index, or NULL if it is missing
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	while (head != NULL && index > 0)
	{
		head = head->next;
		index--;
	}

	return (head);
}
