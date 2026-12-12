#include <stdlib.h>
#include "hash_tables.h"

/**
 * hash_table_create - Allocate a table with empty buckets
 * @size: Number of buckets
 *
 * Return: The new table, or NULL on failure
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *table;

	if (size == 0 || size > (size_t)-1 / sizeof(*table->array))
		return (NULL);
	table = malloc(sizeof(*table));
	if (table == NULL)
		return (NULL);

	table->array = calloc(size, sizeof(*table->array));
	if (table->array == NULL)
	{
		free(table);
		return (NULL);
	}
	table->size = size;
	return (table);
}
