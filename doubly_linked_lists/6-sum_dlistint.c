#include "lists.h"

/**
 * sum_dlistint - add the values stored in a list
 * @head: first node
 *
 * Return: sum of the values, or 0 for an empty list
 */
int sum_dlistint(dlistint_t *head)
{
	int sum = 0;

	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}

	return (sum);
}
