#include <stdio.h>

#define SIZE 10

void quick_sort(int tab[], int left, int right);

int main(void) 
{
	int tab[SIZE];
	int i;

	printf("Podaj 10 liczb calkowitych:\n");
	for (i = 0; i < SIZE; i++) {
		if (scanf("%d", &tab[i]) != 1) {
			return 1;
		}
	}

	quick_sort(tab, 0, SIZE - 1);

	printf("Posortowana tablica:\n");
	for (i = 0; i < SIZE; i++) {
		printf("%d ", tab[i]);
	}
	printf("\n");

	return 0;
}

void quick_sort(int tab[], int left, int right) 
{
	int i = left;
	int j = right;
	int pivot = tab[(left + right) / 2];
	int temp;

	while (i <= j) {
		while (tab[i] < pivot) {
			i++;
		}
		while (tab[j] > pivot) {
			j--;
		}
		if (i <= j) {
			temp = tab[i];
			tab[i] = tab[j];
			tab[j] = temp;
			i++;
			j--;
		}
	}

	if (left < j) {
		quick_sort(tab, left, j);
	}
	if (i < right) {
		quick_sort(tab, i, right);
	}
}
