#include <stdlib.h>
#include "hash_tables.h"

/**
 * hash_table_delete - Release the table and every entry it owns
 * @ht: Table to release
 */
void hash_table_delete(hash_table_t *ht)
{
	unsigned long int index;
	hash_node_t *node, *next;

	if (ht == NULL)
		return;

	for (index = 0; index < ht->size; index++)
	{
		for (node = ht->array[index]; node != NULL; node = next)
		{
			next = node->next;
			free(node->key);
			free(node->value);
			free(node);
		}
	}
	free(ht->array);
	free(ht);
}
