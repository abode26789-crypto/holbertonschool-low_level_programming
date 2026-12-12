#include "main.h"

/**
 * check_divisors - Test odd divisors up to the square root of n.
 * @n: Positive odd number being tested.
 * @divisor: Current odd candidate.
 *
 * Return: 1 if no divisor exists, otherwise 0.
 */
static int check_divisors(int n, int divisor)
{
	if (divisor > n / divisor)
		return (1);
	if (n % divisor == 0)
		return (0);

	return (check_divisors(n, divisor + 2));
}

/**
 * is_prime_number - Determine whether an integer is prime.
 * @n: Integer to test.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	if (n % 2 == 0)
		return (n == 2);

	return (check_divisors(n, 3));
}
