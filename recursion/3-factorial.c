#include <limits.h>
#include "main.h"

/**
 * multiply_factors - Accumulate the remaining factorial factors.
 * @factor: Next positive factor to multiply.
 * @n: Final factor.
 * @product: Product of all preceding factors.
 *
 * Return: Final product, or -1 if it exceeds INT_MAX.
 */
static int multiply_factors(int factor, int n, int product)
{
	if (factor > n)
		return (product);
	if (product > INT_MAX / factor)
		return (-1);

	return (multiply_factors(factor + 1, n, product * factor));
}

/**
 * factorial - Calculate the factorial of an integer.
 * @n: Integer to evaluate.
 *
 * Return: n factorial, or -1 for negative or unrepresentable results.
 */
int factorial(int n)
{
	if (n < 0)
		return (-1);

	return (multiply_factors(2, n, 1));
}
