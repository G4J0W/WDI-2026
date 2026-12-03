#include <stdio.h>

int condition_one(int x);

int condition_two(int x);

int main()
{
	int x;

	printf("Podaj jakas liczbe calkowita: ");
	scanf("%d",&x);

	if(condition_one(x) == 1 && condition_two(x) == 1)
	{
		printf("Liczba spelnia oba warunki\n");
	}
	else if(condition_one(x) == 1)
	{
		printf("Liczba spelnia warunek I\n");
	}
	else if(condition_two(x) == 1)
	{
		printf("Liczba spelnia warunek II\n");
	}
	else
	{
		printf("Liczba nie spelnia zadnego warunku\n");
	}

	return 0;
}

int condition_one(int x)
{
	int temp, sum;
	temp = x;
	sum = 0;

	while(temp != 0)
	{
		sum += temp % 10;
		temp /= 10;
	}

	if(sum == x)
		return 1;
	else
		return 0;
}

int condition_two(int x)
{
	int temp, sum;
	temp = x;
	sum = 1;

	if(temp == 0)
		sum = 0;	

	while(temp != 0)
	{
		sum *= temp % 10;
		temp /= 10;
	}

	if(sum == x)
		return 1;
	else
		return 0;
}

