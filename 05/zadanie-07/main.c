#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE_OF_DIMENSIONS 10

void fill_cube(
	int cube
	[SIZE_OF_DIMENSIONS]
	[SIZE_OF_DIMENSIONS]
	[SIZE_OF_DIMENSIONS]);

void print_cube(int cube[SIZE_OF_DIMENSIONS][SIZE_OF_DIMENSIONS][SIZE_OF_DIMENSIONS]);

int main()
{
	srand(time(NULL));
	int cube[10][10][10];
	fill_cube(cube);
	print_cube(cube);

	return 0;
}

void fill_cube(int cube[SIZE_OF_DIMENSIONS][SIZE_OF_DIMENSIONS][SIZE_OF_DIMENSIONS])
{
	int i,j,k;
	for(i=0;i<SIZE_OF_DIMENSIONS;i++)
		for(j=0;j<SIZE_OF_DIMENSIONS;j++)
			for(k=0;k<SIZE_OF_DIMENSIONS;k++)
				cube[i][j][k]=rand()%10;
}

void print_cube(int cube[SIZE_OF_DIMENSIONS][SIZE_OF_DIMENSIONS][SIZE_OF_DIMENSIONS])
{
    int i, j, k;

    for(i=0;i<10;i++)
    {
        printf("Warstwa %d:\n\n",i+1);
        for(j=0;j<10;j++)
        {
            printf("|");
            for(k=0;k<10;k++)
            {
                printf(" %d |",cube[i][j][k]);
            }
            printf("\n\n");
        }
    }
}

