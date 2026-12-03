#include <stdio.h>

void fill_matrix(int matrix[4][4]);

void print_matrix(int matrix[4][4]);

void sort_matrix_by_rows(int matrix[4][4]);

void quick_sort(int tab[], int left, int right);

int main()
{
	int matrix[4][4];
	
	fill_matrix(matrix);
    print_matrix(matrix);
	sort_matrix_by_rows(matrix);
	printf("Posortowana macierz\n");
	print_matrix(matrix);
	return 0;
}

void fill_matrix(int matrix[4][4])
{
	int i,j;
	for(i=0;i<4;i++)
		for(j=0;j<4;j++)
		{
			printf("Podaj liczbe dla wspolrzednych %d x %d\n",i,j);
			scanf("%d",&matrix[i][j]);
		}
}

void print_matrix(int matrix[4][4])
{
    int i, j;

    printf("\nMacierz:\n");
    for(i=0;i<4;i++)
    {
        for(j=0;j<4;j++)
        {
            printf("%d\t",matrix[i][j]);
        }
        printf("\n");
    }
}

void sort_matrix_by_rows(int matrix[4][4])
{
	int i;

	for(i=0;i<4;i++)
		quick_sort(matrix[i],0,3);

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

