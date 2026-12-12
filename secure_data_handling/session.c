#include <stdlib.h>
#include <string.h>
#include "session.h"

session_t *session_create(const char *id, unsigned int uid,
			  const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t id_len;

	if (id == NULL || (data == NULL && data_len != 0))
		return NULL;

	s = malloc(sizeof(*s));
	if (s == NULL)
		return NULL;

	id_len = strlen(id) + 1;
	s->id = malloc(id_len);
	if (s->id == NULL) {
		free(s);
		return NULL;
	}
	memcpy(s->id, id, id_len);
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	if (!session_set_data(s, data, data_len)) {
		session_destroy(s);
		return NULL;
	}
	return s;
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *replacement = NULL;

	if (s == NULL || (data == NULL && data_len != 0))
		return 0;

	if (data_len != 0) {
		replacement = malloc(data_len);
		if (replacement == NULL)
			return 0;
		memcpy(replacement, data, data_len);
	}

	free(s->data);
	s->data = replacement;
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (s == NULL)
		return;

	free(s->id);
	free(s->data);
	free(s);
}
