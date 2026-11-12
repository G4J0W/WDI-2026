#include <stdio.h>
#define ROZMIAR 10

double tab_avg(double tab[]);

void tab_over_avg(double tab[]);

void tab_min_max(double tab[]);

int tab_sum_odd(double tab[]);

double tab_last(double tab[]);

int main()
{
	double tab[ROZMIAR];
	int i;
	printf("Podaj 10 liczb\n");
	for(i=0;i<ROZMIAR;i++)
	{
		printf("Podaj %d liczbe: ",i+1);
		scanf("%lf",&tab[i]);
	}

	tab_over_avg(tab);
	tab_min_max(tab);
	printf("Suma wszystkich liczb nieparzystych wynosi: %d\n",tab_sum_odd(tab));
	tab_last(tab);

	return 0;
}

double tab_avg(double tab[])
{
	int i;
	double avg=0.0;
	for(i=0;i<ROZMIAR;i++)
	{
		avg+=tab[i];
	}
	avg/=10.0;
	return avg;
}

void tab_over_avg(double tab[])
{
	int i;
	double avg = tab_avg(tab);
	printf("Srednia wynosi: %f\nLiczby wieksze od niej to: \n",avg);
	for(i=0;i<ROZMIAR;i++)
	{
		if(tab[i]>avg)
			printf("%f\n",tab[i]);
	}
}

void tab_min_max(double tab[])
{
	int i;
	double min=tab[0],max=tab[0];
	for(i=0;i<ROZMIAR;i++)
	{
		if(tab[i]>max) max = tab[i];
		else if(tab[i]<min) min = tab[i];
	}
	printf("Max: %.2f\nMin: %.2f\n",max,min);
}

int tab_sum_odd(double tab[])
{
	int i;
	int sum=0;
	for(i=0;i<ROZMIAR;i++)
	{
		if ((int)tab[i] % 2 != 0)
			sum += (int)tab[i];
	}
	return sum;
}

double tab_last(double tab[])
{	
	printf("Ostatni element tablicy to: %f\n",tab[ROZMIAR-1]);
	return tab[ROZMIAR-1];
}

