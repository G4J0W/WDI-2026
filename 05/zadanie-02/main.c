#include <stdio.h>

void int_to_char(int x, char wynik[]);

int main()
{
	int x;
	char napis[20];

	printf("Podaj jakas liczbe calkowita: ");
	scanf("%d", &x);

	int_to_char(x, napis);

	printf("Jako lancuch znakow: %s\n", napis);

	return 0;
}

void int_to_char(int x, char wynik[])
{
	int i, j, temp, znak;
	i = 0;
	znak = 0;

	if (x == 0)
	{
		wynik[0] = '0';
		wynik[1] = '\0';
		return;
	}

	if (x < 0)
	{
		znak = 1;
		x = -x;
	}

	while (x > 0)
	{
		wynik[i] = (x % 10) + '0';
		x = x / 10;
		i++;
	}

	if (znak == 1)
	{
		wynik[i] = '-';
		i++;
	}

	wynik[i] = '\0';

	for (j = 0; j < i / 2; j++)
	{
		temp = wynik[j];
		wynik[j] = wynik[i - 1 - j];
		wynik[i - 1 - j] = temp;
	}
}
