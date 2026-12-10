
#include <stdio.h>

#define SIZE 6

void read_matrix(int matrix[SIZE][SIZE], int *rows, int *cols);
void display_matrix(int matrix[SIZE][SIZE], int rows, int cols);
int cauchy_multiply(int matrix_one[SIZE][SIZE],int matrix_two[SIZE][SIZE],int multiplied_matrix[SIZE][SIZE],int a, int b, int x, int y);

int main()
{
	int matrix_one[SIZE][SIZE];
	int matrix_two[SIZE][SIZE];
	int multiplied_matrix[SIZE][SIZE];
	int rows1, cols1;
	int rows2, cols2;
	int rows_multi, cols_multi;

	printf("--- Macierz 1 ---\n");
	read_matrix(matrix_one, &rows1, &cols1);
	if (rows1 == 0) return 1;

	printf("\n--- Macierz 2 ---\n");
	read_matrix(matrix_two, &rows2, &cols2);
	if (rows2 == 0) return 1;

	if (cauchy_multiply(matrix_one, matrix_two, multiplied_matrix, rows1, cols1, rows2, cols2) == -1)
	{
		printf("\nNie mozna pomnozyc macierzy! Liczba kolumn pierwszej musi rownac sie liczbie wierszy drugiej.\n");
		return 1;
	}

	rows_multi = rows1;
	cols_multi = cols2;

	printf("--- Macierz 1 ---\n");
	display_matrix(matrix_one,rows1,cols1);

	printf("--- Macierz 2 ---\n");
	display_matrix(matrix_two,rows2,cols2);

	printf("\n---pomnozona Macierz---:\n");
	display_matrix(multiplied_matrix, rows_multi, cols_multi);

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
			printf("%6d ", matrix[i][j]);
		}

		printf("\n");
	}
}

int cauchy_multiply(int matrix_one[SIZE][SIZE],int matrix_two[SIZE][SIZE],int multiplied_matrix[SIZE][SIZE],int a, int b, int x, int y)
{
	if(b!=x) return -1;


	int i,j,k;

	for(i=0;i<a;i++)
		for(j=0;j<y;j++)
		{
			multiplied_matrix[i][j] = 0;
			for(k=0;k<b;k++)
				multiplied_matrix[i][j] += matrix_one[i][k] * matrix_two[k][j];
		}

	return 0;

}
