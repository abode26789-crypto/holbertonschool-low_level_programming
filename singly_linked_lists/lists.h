#ifndef LISTS_H
#define LISTS_H

#include <stddef.h>

/**
 * struct list_s - Node in a singly linked list of strings.
 * @str: Owned copy of the string.
 * @len: String length, excluding the terminating null byte.
 * @next: Next node, or NULL at the end.
 */
typedef struct list_s
{
	char *str;
	unsigned int len;
	struct list_s *next;
} list_t;

size_t print_list(const list_t *h);
size_t list_len(const list_t *h);
list_t *add_node(list_t **head, const char *str);
list_t *add_node_end(list_t **head, const char *str);
void free_list(list_t *head);

#endif
