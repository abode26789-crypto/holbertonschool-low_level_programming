#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - insert a node at a given position
 * @h: address of the head pointer
 * @idx: zero-based insertion position
 * @n: value to store
 *
 * Return: new node, or NULL on failure
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *previous, *node;

	if (h == NULL)
		return (NULL);
	if (idx == 0)
		return (add_dnodeint(h, n));

	previous = *h;
	while (previous != NULL && idx > 1)
	{
		previous = previous->next;
		idx--;
	}
	if (previous == NULL)
		return (NULL);
	if (previous->next == NULL)
		return (add_dnodeint_end(h, n));

	node = malloc(sizeof(*node));
	if (node == NULL)
		return (NULL);

	node->n = n;
	node->prev = previous;
	node->next = previous->next;
	node->next->prev = node;
	previous->next = node;

	return (node);
}
