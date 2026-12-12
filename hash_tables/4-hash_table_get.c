#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_get - Find the value stored for a key
 * @ht: Table to search
 * @key: Nonempty key to find
 *
 * Return: The borrowed value, or NULL if the key is missing
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	hash_node_t *node;

	if (ht == NULL || ht->size == 0 || ht->array == NULL ||
	    key == NULL || *key == '\0')
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);
	for (node = ht->array[index]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
			return (node->value);
	}
	return (NULL);
}
