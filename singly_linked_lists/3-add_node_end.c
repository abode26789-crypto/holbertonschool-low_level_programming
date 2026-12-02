#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "lists.h"

/**
 * add_node_end - Append a node to a list.
 * @head: Address of the list's first-node pointer.
 * @str: String to copy into the new node.
 *
 * Return: Address of the inserted node, or NULL on failure.
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *node;
	size_t len = 0;

	if (head == NULL || str == NULL)
		return (NULL);
	while (str[len] != '\0')
		len++;
	if (len > UINT_MAX)
		return (NULL);

	node = malloc(sizeof(*node));
	if (node == NULL)
		return (NULL);
	node->str = strdup(str);
	if (node->str == NULL)
	{
		free(node);
		return (NULL);
	}
	node->len = (unsigned int)len;
	node->next = NULL;
	while (*head != NULL)
		head = &(*head)->next;
	*head = node;
	return (node);
}
