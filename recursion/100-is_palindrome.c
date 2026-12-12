#include "main.h"

/**
 * string_end - Find the terminator of a string.
 * @s: Current character.
 *
 * Return: Pointer to the terminator.
 */
static char *string_end(char *s)
{
	if (*s == '\0')
		return (s);

	return (string_end(s + 1));
}

/**
 * check_ends - Compare characters from the ends of a string range.
 * @first: First character in the range.
 * @end: Pointer one past the last character in the range.
 *
 * Return: 1 if the range is a palindrome, otherwise 0.
 */
static int check_ends(const char *first, const char *end)
{
	if (end - first < 2)
		return (1);
	if (*first != *(end - 1))
		return (0);

	return (check_ends(first + 1, end - 1));
}

/**
 * is_palindrome - Determine whether a string reads the same both ways.
 * @s: String to test.
 *
 * Return: 1 if s is a palindrome, otherwise 0.
 */
int is_palindrome(char *s)
{
	return (check_ends(s, string_end(s)));
}
