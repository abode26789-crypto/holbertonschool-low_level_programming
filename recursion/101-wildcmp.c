#include "main.h"

/**
 * match_pattern - Compare text with a pattern that supports asterisks.
 * @text: Unmatched text.
 * @pattern: Unmatched pattern.
 * @star_text: Last text position assigned to the most recent asterisk.
 * @star_tail: Pattern immediately after the most recent asterisk.
 *
 * Return: 1 if the pattern matches all of the text, otherwise 0.
 */
static int match_pattern(const char *text, const char *pattern,
			 const char *star_text, const char *star_tail)
{
	if (*pattern == '*')
		return (match_pattern(text, pattern + 1, text, pattern + 1));
	if (*text == '\0')
		return (*pattern == '\0');
	if (*text == *pattern)
		return (match_pattern(text + 1, pattern + 1, star_text,
				      star_tail));
	if (star_tail && *star_text != '\0')
		return (match_pattern(star_text + 1, star_tail, star_text + 1,
				      star_tail));

	return (0);
}

/**
 * wildcmp - Compare a string to a pattern containing asterisks.
 * @s1: Text to match.
 * @s2: Pattern, in which an asterisk matches any number of characters.
 *
 * Return: 1 if the pattern matches, otherwise 0.
 */
int wildcmp(char *s1, char *s2)
{
	return (match_pattern(s1, s2, 0, 0));
}
