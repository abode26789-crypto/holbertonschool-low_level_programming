#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * new_entry - Allocate a hash node and copy its key
 * @key: Key to copy
 * @value: Owned value to transfer on success
 * @next: Current head of the bucket
 *
 * Return: The new entry, or NULL on failure
 */
static hash_node_t *new_entry(const char *key, char *value, hash_node_t *next)
{
	hash_node_t *node = malloc(sizeof(*node));

	if (node == NULL)
		return (NULL);
	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(node);
		return (NULL);
	}
	node->value = value;
	node->next = next;
	return (node);
}

/**
 * hash_table_set - Insert or replace an entry
 * @ht: Table to modify
 * @key: Nonempty key
 * @value: String to copy into the table
 *
 * Return: 1 on success, or 0 on failure
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *node;
	char *copy;

	if (ht == NULL || ht->size == 0 || ht->array == NULL ||
	    key == NULL || *key == '\0' || value == NULL)
		return (0);
	copy = strdup(value);
	if (copy == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[index]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = copy;
			return (1);
		}
	}

	node = new_entry(key, copy, ht->array[index]);
	if (node == NULL)
	{
		free(copy);
		return (0);
	}
	ht->array[index] = node;
	return (1);
}
