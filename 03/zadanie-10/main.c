#include <stdio.h>

void merge(int tab[], int temp[], int left_start, int left_end, int right_end);

void merge_sort(int tab[], int n);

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

	merge_sort(tab, n);

	for (i = 0; i < n; i++)
	{
		printf("[%d] ", tab[i]);
	}

	printf("\n");

	return 0;
}

/*
SCALAJ_SORT(T)

    n = długość(T)
    rozmiar = 1

    DOPÓKI rozmiar < n:

        i = 0

        DOPÓKI i < n:

            lewy_poczatek = i
            lewy_koniec = min(i + rozmiar - 1, n - 1)

            prawy_poczatek = lewy_koniec + 1
            prawy_koniec = min(i + 2 * rozmiar - 1, n - 1)

            JEŻELI prawy_poczatek < n:
                SCALAJ(T, lewy_poczatek, lewy_koniec, prawy_koniec)

            i = i + 2 * rozmiar

        rozmiar = rozmiar * 2
*/

void merge_sort(int tab[], int n)
{
	int x = 1, i;
	int temp[10];
	int left_start, left_end;
	int right_end;

	while (x < n)
	{
		i = 0;

		while (i < n)
		{
			left_start = i;
			left_end = i + x - 1;

			if (left_end >= n)
				left_end = n - 1;

			right_end = i + 2 * x - 1;

			if (right_end >= n)
				right_end = n - 1;

			if (left_end + 1 < n)
			{
				merge(tab, temp, left_start, left_end, right_end);
			}

			i = i + 2 * x;
		}

		x = x * 2;
	}
}

void merge(int tab[], int temp[], int left_start, int left_end, int right_end)
{
	int i = left_start;
	int j = left_end + 1;
	int k = left_start;
	int x;

	while (i <= left_end && j <= right_end)
	{
		if (tab[i] <= tab[j])
		{
			temp[k] = tab[i++];
		}
		else
		{
			temp[k] = tab[j++];
		}

		k++;
	}

	while (i <= left_end)
		temp[k++] = tab[i++];

	while (j <= right_end)
		temp[k++] = tab[j++];

	for (x = left_start; x <= right_end; x++)
		tab[x] = temp[x];
}
