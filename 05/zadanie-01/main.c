#include <stdio.h>

int is_reverse(int a, int b);

int main()
{
	int a,b;

	printf("Podaj pierwsza liczbe: ");
	scanf("%d",&a);
	printf("Podaj druga liczbe: ");
	scanf("%d",&b);
	
	if (is_reverse(a, b) == 1)
        printf("Liczby sa lustrzane\n");
    else
        printf("Liczby nie sa lustrzane\n");


	return 0;
}

int is_reverse(int a, int b)
{
	int reverse = 0;

	while (a != 0)
	{
		reverse = reverse * 10 + (a % 10);
		a = a / 10;
	}

	if (reverse == b)
		return 1;
	else
		return 0;
}

