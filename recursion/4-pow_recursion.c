#include <limits.h>
#include "main.h"

/**
 * checked_power - Compute a nonnegative integer power by squaring.
 * @x: Base.
 * @y: Nonnegative exponent.
 * @result: Destination for the power.
 *
 * Return: 1 on success, or 0 when the power cannot fit in an int.
 */
static int checked_power(int x, int y, int *result)
{
	int half;
	long int value;

	if (y == 0)
	{
		*result = 1;
		return (1);
	}
	if (!checked_power(x, y / 2, &half))
		return (0);

	value = (long int)half * half;
	if (value > INT_MAX)
		return (0);
	if (y % 2 != 0)
		value *= x;
	if (value < INT_MIN || value > INT_MAX)
		return (0);

	*result = (int)value;
	return (1);
}

/**
 * _pow_recursion - Raise an integer to an integer power.
 * @x: Base.
 * @y: Exponent.
 *
 * Return: x raised to y, or -1 for an invalid or unrepresentable result.
 */
int _pow_recursion(int x, int y)
{
	int result;

	if (y < 0 || !checked_power(x, y, &result))
		return (-1);

	return (result);
}
