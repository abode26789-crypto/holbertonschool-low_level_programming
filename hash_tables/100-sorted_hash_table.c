#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * shash_table_create - Allocate an empty sorted hash table
 * @size: Number of buckets
 *
 * Return: The new table, or NULL on failure
 */
shash_table_t *shash_table_create(unsigned long int size)
{
	shash_table_t *ht;

	if (size == 0 || size > (size_t)-1 / sizeof(*ht->array))
		return (NULL);
	ht = malloc(sizeof(*ht));
	if (ht == NULL)
		return (NULL);
	ht->array = calloc(size, sizeof(*ht->array));
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);
	}
	ht->size = size;
	ht->shead = NULL;
	ht->stail = NULL;
	return (ht);
}

/**
 * link_in_order - Insert a new node into the sorted list
 * @ht: Table that owns the list
 * @node: New entry to link
 */
static void link_in_order(shash_table_t *ht, shash_node_t *node)
{
	shash_node_t *prev = NULL, *next = ht->shead;

	while (next != NULL && strcmp(next->key, node->key) < 0)
	{
		prev = next;
		next = next->snext;
	}
	node->sprev = prev;
	node->snext = next;
	if (prev != NULL)
		prev->snext = node;
	else
		ht->shead = node;
	if (next != NULL)
		next->sprev = node;
	else
		ht->stail = node;
}

/**
 * new_sorted_entry - Allocate an entry and copy its key
 * @key: Key to copy
 * @copy: Owned value to transfer on success
 *
 * Return: New node, or NULL on allocation failure
 */
static shash_node_t *new_sorted_entry(const char *key, char *copy)
{
	shash_node_t *node = malloc(sizeof(*node));

	if (node == NULL)
		return (NULL);
	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(node);
		return (NULL);
	}
	node->value = copy;
	return (node);
}

/**
 * shash_table_set - Insert or update a key and value
 * @ht: Table to modify
 * @key: Nonempty key
 * @value: String to copy
 *
 * Return: 1 on success, or 0 on failure
 */
int shash_table_set(shash_table_t *ht, const char *key, const char *value)
{
	unsigned long int i;
	shash_node_t *node;
	char *copy;

	if (ht == NULL || ht->size == 0 || ht->array == NULL ||
	    key == NULL || *key == '\0' || value == NULL)
		return (0);

	copy = strdup(value);
	if (copy == NULL)
		return (0);
	i = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[i]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			free(node->value);
			node->value = copy;
			return (1);
		}
	}
	node = new_sorted_entry(key, copy);
	if (node == NULL)
	{
		free(copy);
		return (0);
	}
	node->next = ht->array[i];
	ht->array[i] = node;
	link_in_order(ht, node);
	return (1);
}

/**
 * shash_table_get - Look up a key in its bucket
 * @ht: Table to search
 * @key: Nonempty key to find
 *
 * Return: The stored value, or NULL if absent
 */
char *shash_table_get(const shash_table_t *ht, const char *key)
{
	unsigned long int i;
	shash_node_t *node;

	if (ht == NULL || ht->size == 0 || ht->array == NULL ||
	    key == NULL || *key == '\0')
		return (NULL);
	i = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[i]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
			return (node->value);
	}
	return (NULL);
}

/**
 * print_sorted - Print a sorted list from one end
 * @node: First node to print
 * @reverse: Whether to traverse backward
 */
static void print_sorted(const shash_node_t *node, int reverse)
{
	const char *separator = "";

	printf("{");
	while (node != NULL)
	{
		printf("%s'%s': '%s'", separator, node->key, node->value);
		separator = ", ";
		node = reverse ? node->sprev : node->snext;
	}
	printf("}\n");
}

/**
 * shash_table_print - Print entries in ascending key order
 * @ht: Table to print
 */
void shash_table_print(const shash_table_t *ht)
{
	if (ht != NULL)
		print_sorted(ht->shead, 0);
}

/**
 * shash_table_print_rev - Print entries in descending key order
 * @ht: Table to print
 */
void shash_table_print_rev(const shash_table_t *ht)
{
	if (ht != NULL)
		print_sorted(ht->stail, 1);
}

/**
 * shash_table_delete - Release the sorted table and its entries
 * @ht: Table to release
 */
void shash_table_delete(shash_table_t *ht)
{
	shash_node_t *node, *next;

	if (ht == NULL)
		return;
	for (node = ht->shead; node != NULL; node = next)
	{
		next = node->snext;
		free(node->key);
		free(node->value);
		free(node);
	}
	free(ht->array);
	free(ht);
}
