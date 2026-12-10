#include <stdio.h>

#define SIZE 3

void read_matrix(int matrix[SIZE][SIZE]);
void transpose_matrix(const int input[SIZE][SIZE], int output[SIZE][SIZE]);
void print_matrix(const int matrix[SIZE][SIZE], const char *title);

int main(void)
{
    int matrix[SIZE][SIZE];
    int transposed[SIZE][SIZE];

    read_matrix(matrix);
    print_matrix(matrix, "Original matrix:");
    transpose_matrix(matrix, transposed);
    print_matrix(transposed, "Transposed matrix:");

    return 0;
}

void read_matrix(int matrix[SIZE][SIZE])
{
    int i;
    int j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
    printf("\n");
}

void transpose_matrix(const int input[SIZE][SIZE], int output[SIZE][SIZE])
{
    int i;
    int j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            output[j][i] = input[i][j];
        }
    }
}

void print_matrix(const int matrix[SIZE][SIZE], const char *title)
{
    int i;
    int j;

    printf("%s\n", title);
    for (i = 0; i < SIZE; i++)
    {
        printf("[");
        for (j = 0; j < SIZE; j++)
        {
            printf("%4d", matrix[i][j]);
        }
        printf(" ]\n");
    }
    printf("\n");
}
