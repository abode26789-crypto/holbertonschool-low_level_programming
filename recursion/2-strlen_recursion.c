#include "main.h"

/**
 * _strlen_recursion - Count characters in a string.
 * @s: String to measure.
 *
 * Return: Number of characters before the terminator.
 */
int _strlen_recursion(char *s)
{
	if (*s == '\0')
		return (0);

	return (1 + _strlen_recursion(s + 1));
}
