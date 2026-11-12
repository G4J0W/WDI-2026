#include <stdio.h>
#include <math.h>

int suma_cyfr(unsigned int x);


int main()
{
	int x;
	printf("Podaj jakos liczbe calkowita nie ujemna: ");
	scanf("%d",&x);
	printf("Syma cyfr liczby %d wynosi: %d\n",x,suma_cyfr(x));

	return 0;
}

int suma_cyfr(unsigned int x)
{
	if(x==0) return 0;
	int i,n;
	for(i=1;;i++)
	{
		if(x<pow(10,i)) break;
	}

	n=x/pow(10,i-1);
	printf("i => %d\n",i);
	printf("n => %d\n",n);
	return n + suma_cyfr(x-((pow(10,i-1))*n));

	/*
	 * Wiem, ze mozna to inaczej, szybciej zrobic ale na start na to nie wpadlem ale jestem zadowolony z wlasnej metody no i skoro dziala to nie zamierzam zmieniac. :)
	 * */
}
