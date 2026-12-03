
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void fill_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE]);
void clear_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE]);
void display_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE], int level);
void edit_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE], int level);

int main()
{
    int tab[SIZE][SIZE][SIZE][SIZE][SIZE];
    int choice, level;

    srand(time(NULL));
    fill_five_dim(tab);

    do
    {
        printf("\n===== MENU =====\n");
        printf("1. Wyswietl wybrany poziom\n");
        printf("2. Edytuj wybrany poziom\n");
        printf("3. Wyswietl cala tablice\n");
        printf("4. Wyzeruj cala tablice\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");
        scanf("%d", &choice);

        if(choice == 1 || choice == 2)
        {
            printf("\nWybierz poziom:\n");
            printf("1 - ZBIOR\n");
            printf("2 - ZESTAW\n");
            printf("3 - KOSTKA\n");
            printf("4 - WARSTWA\n");
            printf("5 - WIERSZ\n");
            printf("Poziom: ");
            scanf("%d", &level);
        }

        switch(choice)
        {
            case 1:
                display_five_dim(tab, level);
                break;

            case 2:
                edit_five_dim(tab, level);
                break;

            case 3:
                display_five_dim(tab, 0);
                break;

            case 4:
                clear_five_dim(tab);
                printf("Tablica zostala wyzerowana!\n");
                break;

            case 0:
                break;

            default:
                printf("Niepoprawny wybor!\n");
        }

    } while(choice != 0);

    return 0;
}


void fill_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE])
{
    int i, j, k, l, m;

    for(i = 0; i < SIZE; i++)
        for(j = 0; j < SIZE; j++)
            for(k = 0; k < SIZE; k++)
                for(l = 0; l < SIZE; l++)
                    for(m = 0; m < SIZE; m++)
                        tab[i][j][k][l][m] = rand() % 101;
}


void clear_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE])
{
    int i, j, k, l, m;

    for(i = 0; i < SIZE; i++)
        for(j = 0; j < SIZE; j++)
            for(k = 0; k < SIZE; k++)
                for(l = 0; l < SIZE; l++)
                    for(m = 0; m < SIZE; m++)
                        tab[i][j][k][l][m] = 0;
}


void display_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE], int level)
{
    int i, j, k, l, m;
    int a, b, c, d, e;

    if(level < 0 || level > 5)
    {
        printf("Niepoprawny poziom!\n");
        return;
    }

    if(level == 0)
    {
        a = b = c = d = e = 0;
    }
    else
    {
        printf("Podaj indeksy (0-2):\n");

        printf("ZBIOR: ");
        scanf("%d", &a);

        if(level >= 2)
        {
            printf("ZESTAW: ");
            scanf("%d", &b);
        }
        else b = -1;

        if(level >= 3)
        {
            printf("KOSTKA: ");
            scanf("%d", &c);
        }
        else c = -1;

        if(level >= 4)
        {
            printf("WARSTWA: ");
            scanf("%d", &d);
        }
        else d = -1;

        if(level >= 5)
        {
            printf("WIERSZ: ");
            scanf("%d", &e);
        }
        else e = -1;
    }

    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            for(k = 0; k < SIZE; k++)
            {
                for(l = 0; l < SIZE; l++)
                {
                    for(m = 0; m < SIZE; m++)
                    {
                        if(level == 0 ||
                           (level < 1 || i == a) &&
                           (level < 2 || j == b) &&
                           (level < 3 || k == c) &&
                           (level < 4 || l == d) &&
                           (level < 5 || m == e))
                        {
                            printf("[%d][%d][%d][%d][%d] = %3d\n",
                                   i, j, k, l, m, tab[i][j][k][l][m]);
                        }
                    }
                }
            }
        }
    }
}


void edit_five_dim(int tab[SIZE][SIZE][SIZE][SIZE][SIZE], int level)
{
    int i, j, k, l, m;
    int a, b, c, d, e;

    if(level < 1 || level > 5)
    {
        printf("Niepoprawny poziom!\n");
        return;
    }

    printf("Podaj indeksy (0-2):\n");

    printf("ZBIOR: ");
    scanf("%d", &a);

    if(level >= 2)
    {
        printf("ZESTAW: ");
        scanf("%d", &b);
    }
    else b = -1;

    if(level >= 3)
    {
        printf("KOSTKA: ");
        scanf("%d", &c);
    }
    else c = -1;

    if(level >= 4)
    {
        printf("WARSTWA: ");
        scanf("%d", &d);
    }
    else d = -1;

    if(level >= 5)
    {
        printf("WIERSZ: ");
        scanf("%d", &e);
    }
    else e = -1;

    for(i = 0; i < SIZE; i++)
        for(j = 0; j < SIZE; j++)
            for(k = 0; k < SIZE; k++)
                for(l = 0; l < SIZE; l++)
                    for(m = 0; m < SIZE; m++)
                    {
                        if(i == a &&
                           (level < 2 || j == b) &&
                           (level < 3 || k == c) &&
                           (level < 4 || l == d) &&
                           (level < 5 || m == e))
                        {
                            printf("Podaj nowa wartosc dla [%d][%d][%d][%d][%d]: ",
                                   i, j, k, l, m);

                            scanf("%d", &tab[i][j][k][l][m]);
                        }
                    }

    printf("Tablica zostala zaktualizowana!\n");
}

