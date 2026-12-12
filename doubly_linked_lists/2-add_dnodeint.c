#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint - add a node at the start of the list
 * @head: address of the head pointer
 * @n: value to store
 *
 * Return: new node, or NULL on failure
 */
dlistint_t *add_dnodeint(dlistint_t **head, const int n)
{
	dlistint_t *node;

	if (head == NULL)
		return (NULL);

	node = malloc(sizeof(*node));
	if (node == NULL)
		return (NULL);

	node->n = n;
	node->prev = NULL;
	node->next = *head;
	if (*head != NULL)
		(*head)->prev = node;
	*head = node;

	return (node);
}
