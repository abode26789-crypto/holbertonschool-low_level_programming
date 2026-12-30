#include "main.h"

/**
 * create_file - Create or truncate a file.
 * @filename: Destination path.
 * @text_content: Optional text to write.
 *
 * Return: 1 on success or -1 on failure.
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t len = 0;
	ssize_t written = 0;

	if (!filename)
		return (-1);
	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);
	if (text_content)
	{
		while (text_content[len])
			len++;
		written = write(fd, text_content, len);
	}
	if (close(fd) == -1 || written != (ssize_t)len)
		return (-1);
	return (1);
}
