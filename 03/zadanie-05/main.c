#include <stdio.h>

void display_tab_for(int tab[],int n);

void display_tab_for_r(int tab[],int n);

void display_tab_while(int tab[],int n);

void display_tab_while_r(int tab[],int n);

void display_tab_do(int tab[],int n);

void display_tab_do_r(int tab[],int n);

int main()
{
	int tab[] = {0,10,20,30,40,50,60,70,80,90};
	int n = sizeof(tab)/sizeof(tab[0]);

	printf("--- FOR (rosnaco) ---\n");
	display_tab_for(tab, n);

	printf("\n--- FOR (malejaco) ---\n");
	display_tab_for_r(tab, n);

	printf("\n--- WHILE (rosnaco) ---\n");
	display_tab_while(tab, n);

	printf("\n--- WHILE (malejaco) ---\n");
	display_tab_while_r(tab, n);

	printf("\n--- DO-WHILE (rosnaco) ---\n");
	display_tab_do(tab, n);

	printf("\n--- DO-WHILE (malejaco) ---\n");
	display_tab_do_r(tab, n);

	return 0;
}

void display_tab_for(int tab[],int n)
{
	int i;
	for(i=0;i<n;i++)
	{
		printf("%d => %d\n",i,tab[i]);
	}
}

void display_tab_for_r(int tab[], int n)
{
	int i;
	for(i=n-1;i>=0;i--)
	{
		printf("%d => %d\n",i,tab[i]);
	}
}

void display_tab_while(int tab[],int n)
{
	int i =0;
	while(i<n)
	{
		printf("%d => %d\n",i,tab[i]);
		i++;
	}
}

void display_tab_while_r(int tab[],int n)
{
	while(n>0)
	{
		printf("%d => %d\n",n-1,tab[n-1]);
		n--;
	}
}

void display_tab_do(int tab[],int n)
{
	int i = 0;
	do
	{	
		printf("%d => %d\n",i,tab[i]);
		i++;

	}while(i<n);
}

void display_tab_do_r(int tab[],int n)
{
	do
	{
		printf("%d => %d\n",n-1,tab[n-1]);
		n--;
	}while(n>0);

}
