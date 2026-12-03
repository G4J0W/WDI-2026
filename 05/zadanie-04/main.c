#include <stdio.h>
#include <ctype.h>

int count_vowels(char txt[]);

int main()
{
    char txt[21];
    int vowels;

    printf("Podaj slowo max 20 znakow: ");
    scanf("%20s", txt);

    vowels = count_vowels(txt);

    printf("Liczba samoglosek: %d\n", vowels);

    return 0;
}

int count_vowels(char txt[])
{
    int i, count;
    char c;
    count = 0;

    for(i = 0; txt[i] != '\0'; i++)
    {
        c = tolower((unsigned char)txt[i]);

        if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y')
        {
            count++;
        }
    }

    return count;
}
