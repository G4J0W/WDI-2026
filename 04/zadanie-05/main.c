#include <stdio.h>

#define SIZE 20

int is_number(const char str[]);
int to_int(const char str[]);

int main(void)
{
	char text[SIZE];
	int value;

	printf("Podaj ciag znakow: ");
	if (scanf("%19s", text) != 1)
	{
		return 1;
	}

	if (is_number(text))
	{
		value = to_int(text);
		printf("Podany ciag jest liczba calkowita: %d\n", value);
	}
	else
	{
		printf("Podany ciag NIE jest liczba calkowita.\n");
	}

	return 0;
}

int is_number(const char str[])
{
	int i = 0;

	if (str[0] == '-' || str[0] == '+')
	{
		i = 1;
	}

	if (str[i] == '\0')
	{
		return 0;
	}

	while (str[i] != '\0')
	{
		if (str[i] < 48 || str[i] > 57)
		{
			return 0;
		}
		i++;
	}

	return 1;
}

int to_int(const char str[])
{
	int i = 0;
	int sign = 1;
	int result = 0;

	if (str[0] == '-')
	{
		sign = -1;
		i = 1;
	}
	else if (str[0] == '+')
	{
		i = 1;
	}

	while (str[i] != '\0')
	{
		result = result * 10 + (str[i] - 48);
		i++;
	}

	return result * sign;
}
