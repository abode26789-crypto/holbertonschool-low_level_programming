#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint_end - add a node at the end of the list
 * @head: address of the head pointer
 * @n: value to store
 *
 * Return: new node, or NULL on failure
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *node, *tail;

	if (head == NULL)
		return (NULL);

	node = malloc(sizeof(*node));
	if (node == NULL)
		return (NULL);

	node->n = n;
	node->next = NULL;
	tail = *head;
	if (tail != NULL)
	{
		while (tail->next != NULL)
			tail = tail->next;
		tail->next = node;
	}
	else
		*head = node;
	node->prev = tail;

	return (node);
}
