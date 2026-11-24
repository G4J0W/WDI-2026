#include <stdio.h>
#include <ctype.h>

void capital_ctype(char imie[]);

void capital_without_ctype(char imie[]);

int main()
{
	char imie1[20],imie2[20];

	printf("Podaj swoje imie (max 20 znakow): ");
	scanf("%19s",imie1);

	printf("Imie: %s\n",imie1);
	capital_ctype(imie1);
	printf("Uzycie funkcji <capital_ctype>: %s\n",imie1);

	printf("Podaj swoje imie (max 20 znakow): ");
	scanf("%19s",imie2);

	printf("Imie: %s\n",imie1);
	capital_without_ctype(imie2);
	printf("Uzycie funkcji <capital_without_ctype>: %s\n",imie2);


	return 0;
}

void capital_ctype(char imie[])
{
	int i;
	if(islower(imie[0]))
		imie[0]=toupper(imie[0]);

	for(i=1; imie[i] != '\0'; i++)
	{
		if(isupper(imie[i]))
			imie[i]=tolower(imie[i]);
	}
}

void capital_without_ctype(char imie[])
{
	int i;
	if(imie[0]>=97 && imie[0]<=122)
		imie[0]=(int)imie[0]-32;

	for(i=1; imie[i] != '\0';i++)
	{
		if(imie[i]>=65 && imie[i]<=90)
			imie[i]=imie[i]+32;
	}
}
