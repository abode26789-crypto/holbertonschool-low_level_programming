#include "main.h"
#include <stdio.h>

/**
 * fail - Report a file access error and exit.
 * @code: Exit status.
 * @path: Name of the affected file.
 */
void fail(int code, char *path)
{
	if (code == 98)
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", path);
	else
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", path);
	exit(code);
}

/**
 * close_checked - Close one descriptor or report an error.
 * @fd: Open descriptor.
 */
void close_checked(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * main - Copy a file in blocks of at most 1024 bytes.
 * @argc: Argument count.
 * @argv: Program name and the two paths.
 *
 * Return: Zero on success, or 97 for invalid arguments.
 */
int main(int argc, char **argv)
{
	int src, dst;
	char buf[1024];
	ssize_t n;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		return (97);
	}
	src = open(argv[1], O_RDONLY);
	if (src == -1)
		fail(98, argv[1]);
	n = read(src, buf, sizeof(buf));
	if (n < 0)
		fail(98, argv[1]);
	dst = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (dst == -1)
		fail(99, argv[2]);
	while (n > 0)
	{
		if (write(dst, buf, n) != n)
			fail(99, argv[2]);
		n = read(src, buf, sizeof(buf));
	}
	if (n < 0)
		fail(98, argv[1]);
	close_checked(src);
	close_checked(dst);
	return (0);
}
