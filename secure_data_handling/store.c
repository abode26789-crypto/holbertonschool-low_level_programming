#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st != NULL)
		st->head = NULL;
}

/* Takes ownership of a newly created session, even if insertion fails. */
int store_add(store_t *st, session_t *s)
{
	node_t *node, *cur;

	if (s == NULL)
		return 0;

	if (st != NULL) {
		for (cur = st->head; cur != NULL; cur = cur->next) {
			if (cur->sess == s)
				return 0;
			if (s->id != NULL && cur->sess != NULL &&
			    cur->sess->id != NULL &&
			    strcmp(cur->sess->id, s->id) == 0)
				break;
		}
		if (cur == NULL && s->id != NULL) {
			node = malloc(sizeof(*node));
			if (node != NULL) {
				node->sess = s;
				node->next = st->head;
				st->head = node;
				return 1;
			}
		}
	}

	session_destroy(s);
	return 0;
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (st == NULL || id == NULL)
		return NULL;

	for (cur = st->head; cur != NULL; cur = cur->next) {
		if (cur->sess != NULL && cur->sess->id != NULL &&
		    strcmp(cur->sess->id, id) == 0)
			return cur->sess;
	}
	return NULL;
}

int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t **link, *node;
	session_t *session;

	if (out != NULL)
		*out = NULL;
	if (st == NULL || id == NULL)
		return 0;

	for (link = &st->head; *link != NULL; link = &(*link)->next) {
		node = *link;
		session = node->sess;
		if (session != NULL && session->id != NULL &&
		    strcmp(session->id, id) == 0) {
			*link = node->next;
			free(node);
			if (out != NULL)
				*out = session;
			else
				session_destroy(session);
			return 1;
		}
	}
	return 0;
}

void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (st == NULL)
		return;

	cur = st->head;
	st->head = NULL;
	while (cur != NULL) {
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
		cur = next;
	}
}
