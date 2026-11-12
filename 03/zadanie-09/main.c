#include <stdio.h>

void bubble_sort(int tab[], int n);

void swap(int *num1,int *num2);

int main(void)
{
	int tab[10];
	int n = sizeof(tab) / sizeof(tab[0]);
	int i;

	for (i = 0; i < n; i++)
	{
		printf("Enter element [%d]: ", i);
		scanf("%d", &tab[i]);
	}

	bubble_sort(tab, n);

	for (i = 0; i < n; i++)
	{
		printf("[%d] ", tab[i]);
	}

	printf("\n");

	return 0;
}

void bubble_sort(int tab[], int n)
{
	int i,j;
	for (i = 0; i < n - 1; ++i) {
		for (j = 0; j < n - i - 1; ++j) {
			if (tab[j] > tab[j + 1]) {
				swap(&tab[j], &tab[j + 1]);
			}
		}
	}
}

void swap(int *num1,int *num2)
{
	int temp = *num1;
	*num1 = *num2;
	*num2 = temp;
}
