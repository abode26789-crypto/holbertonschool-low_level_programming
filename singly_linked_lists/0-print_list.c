#include <stdio.h>
#include "lists.h"

/**
 * print_list - Print the length and text of each node.
 * @h: First node in the list.
 *
 * Return: Number of nodes visited.
 */
size_t print_list(const list_t *h)
{
	size_t count = 0;

	for (; h != NULL; h = h->next)
	{
		if (h->str != NULL)
			printf("[%u] %s\n", h->len, h->str);
		else
			printf("[0] (nil)\n");
		count++;
	}
	return (count);
}
