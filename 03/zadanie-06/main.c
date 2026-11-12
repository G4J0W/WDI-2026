#include <stdio.h>

void osobna_funkcja(int tab[]);

int main()
{
	int tab[5],i=0;

	printf("Podaj 5 liczb calkowitych\n");
	for(;i<5;i++)
	{	
		printf("%d: ",i+1);
		scanf("%d",&tab[i]);
	}

	osobna_funkcja(tab);

	return 0;
}

void osobna_funkcja(int tab[])
{
	double avg=0.0;
	int i;
	for(i=0;i<5;i++)
	{
		avg+=tab[i];
	}
	avg/=5.0;

	printf("Srednia wynosi: %.2f\n",avg);
	printf("Liczby to:\n");
	for(i=0;i<5;i++)
	{	
		if(tab[i]>avg)
			printf("%d\n",tab[i]);
	}
}
