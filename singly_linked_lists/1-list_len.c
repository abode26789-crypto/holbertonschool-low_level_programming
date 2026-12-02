#include "lists.h"

/**
 * list_len - Count the nodes in a list.
 * @h: First node in the list.
 *
 * Return: Number of nodes.
 */
size_t list_len(const list_t *h)
{
	size_t count = 0;

	for (; h != NULL; h = h->next)
		count++;
	return (count);
}
