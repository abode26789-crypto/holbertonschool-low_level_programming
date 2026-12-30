#include "main.h"

/**
 * read_textfile - Print a prefix of a text file to standard output.
 * @filename: Path to read.
 * @letters: Maximum number of bytes.
 *
 * Return: Bytes printed, or zero on error.
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	char *buf;
	ssize_t count;

	if (!filename || !letters)
		return (0);
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);
	buf = malloc(letters);
	if (!buf)
	{
		close(fd);
		return (0);
	}
	count = read(fd, buf, letters);
	close(fd);
	if (count < 0 || write(STDOUT_FILENO, buf, count) != count)
		count = 0;
	free(buf);
	return (count);
}
