#include <stdio.h>
#include <ctype.h>

void count_repetition(char txt[]);

int main()
{
	char txt[20];
	printf("Podaj ciag znakow BEZ SPACJI max 20 znakow: ");
	scanf("%19s",txt);

	count_repetition(txt);

	return 0;
}

void count_repetition(char txt[])
{
	int znaki[26][2],i,j;
	for(i=0;i<26;i++)
	{
		znaki[i][0]=i+97;
		znaki[i][1]=0;
	}

	for(i=0;i<20 && txt[i]!='\0';i++) {
		txt[i] = tolower((unsigned int)txt[i]);
	}

	for(i=0;i<20;i++)
	{
		for(j=0;j<26 && txt[i] != '\0'; j++)
		{
			if(txt[i]==znaki[j][0])
				znaki[j][1]++;
		}
	}

	printf("\n--- Zestawienie wystapien liter ---\n");
	for(i=0;i<26;i++)
	{
		if(znaki[i][1]>0)
		{
			printf("Litera '%c': %d raz(y)\n", znaki[i][0], znaki[i][1]);
		}
	}
}
