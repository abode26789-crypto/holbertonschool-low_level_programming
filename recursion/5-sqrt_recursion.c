#include "main.h"

/**
 * find_root - Search a range for the exact integer square root.
 * @n: Positive number whose root is sought.
 * @low: Smallest candidate, at least one.
 * @high: Largest candidate.
 *
 * Return: Exact square root, or -1 if there is none.
 */
static int find_root(int n, int low, int high)
{
	int mid, quotient;

	if (low > high)
		return (-1);

	mid = low + (high - low) / 2;
	quotient = n / mid;
	if (mid == quotient && n % mid == 0)
		return (mid);
	if (mid > quotient)
		return (find_root(n, low, mid - 1));

	return (find_root(n, mid + 1, high));
}

/**
 * _sqrt_recursion - Find the natural square root of an integer.
 * @n: Integer to evaluate.
 *
 * Return: Exact square root, or -1 if there is none.
 */
int _sqrt_recursion(int n)
{
	if (n < 2)
		return (n < 0 ? -1 : n);

	return (find_root(n, 1, n / 2));
}
