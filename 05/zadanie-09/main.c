
#include <stdio.h>

#define SIZE 6

void read_matrix(int matrix[SIZE][SIZE], int *rows, int *cols);
void display_matrix(int matrix[SIZE][SIZE], int rows, int cols);

int main()
{
	int matrix[SIZE][SIZE];
	int rows, cols;

	read_matrix(matrix, &rows, &cols);

	printf("\nWczytana macierz:\n");
	display_matrix(matrix, rows, cols);

	return 0;
}


void read_matrix(int matrix[SIZE][SIZE], int *rows, int *cols)
{
	int i, j;

	printf("Podaj liczbe wierszy (1-6): ");
	scanf("%d", rows);

	printf("Podaj liczbe kolumn (1-6): ");
	scanf("%d", cols);

	if(*rows < 1 || *rows > SIZE || *cols < 1 || *cols > SIZE)
	{
		printf("Niepoprawny rozmiar macierzy!\n");
		*rows = 0;
		*cols = 0;
		return;
	}

	for(i = 0; i < *rows; i++)
	{
		for(j = 0; j < *cols; j++)
		{
			printf("Podaj element [%d][%d]: ", i, j);
			scanf("%d", &matrix[i][j]);
		}
	}
}


void display_matrix(int matrix[SIZE][SIZE], int rows, int cols)
{
	int i, j;

	for(i = 0; i < rows; i++)
	{
		for(j = 0; j < cols; j++)
		{
			printf("%4d", matrix[i][j]);
		}

		printf("\n");
	}
}

