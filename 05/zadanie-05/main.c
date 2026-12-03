#include <stdio.h>

void fill_matrix(int matrix[4][4]);

void print_matrix(int matrix[4][4]);

int main()
{
	int matrix[4][4],i,j;
	
	fill_matrix(matrix);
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
