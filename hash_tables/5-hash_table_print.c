#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - Print entries in bucket and chain order
 * @ht: Table to print
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int index;
	hash_node_t *node;
	const char *separator = "";

	if (ht == NULL)
		return;

	printf("{");
	for (index = 0; index < ht->size; index++)
	{
		for (node = ht->array[index]; node != NULL; node = node->next)
		{
			printf("%s'%s': '%s'", separator, node->key, node->value);
			separator = ", ";
		}
	}
	printf("}\n");
}
