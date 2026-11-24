#include <stdio.h>

#define SIZE 100
#define ALPHABET_SIZE 26

void encrypt_caesar(char text[], int shift);
void decrypt_caesar(char text[], int shift);
void print_result(const char label[], const char text[]);
void clear_buffer(void);

int main(void)
{
	char text[SIZE];
	int choice = 0;
	int key = 3;
	int i;

	while (choice != 4)
	{
		printf("\n--- SZYFR CEZARA (aktualny klucz: %d) ---\n", key);
		printf("1. Szyfruj tekst\n");
		printf("2. Deszyfruj tekst\n");
		printf("3. Zmien klucz szyfrujacy\n");
		printf("4. Wyjscie\n");
		printf("Wybierz opcje: ");

		if (scanf("%d", &choice) != 1)
		{
			clear_buffer();
			choice = 0;
			continue;
		}
		clear_buffer();

		if (choice == 1)
		{
			printf("Podaj tekst do zaszyfrowania: ");
			if (fgets(text, SIZE, stdin) != NULL)
			{
				for (i = 0; text[i] != '\0'; i++)
				{
					if (text[i] == '\n')
					{
						text[i] = '\0';
						break;
					}
				}
				encrypt_caesar(text, key);
				print_result("ZASZYFROWANY TEKST", text);
			}
		}
		else if (choice == 2)
		{
			printf("Podaj tekst do odszyfrowania: ");
			if (fgets(text, SIZE, stdin) != NULL)
			{
				for (i = 0; text[i] != '\0'; i++)
				{
					if (text[i] == '\n')
					{
						text[i] = '\0';
						break;
					}
				}
				decrypt_caesar(text, key);
				print_result("ODSZYFROWANY TEKST", text);
			}
		}
		else if (choice == 3)
		{
			printf("Podaj nowy klucz szyfrujacy: ");
			if (scanf("%d", &key) != 1)
			{
				printf("Nieprawidlowy klucz.\n");
			}
			clear_buffer();
		}
		else if (choice == 4)
		{
			printf("Koniec programu.\n");
		}
		else
		{
			printf("Nieprawidlowa opcja.\n");
		}
	}

	return 0;
}

void encrypt_caesar(char text[], int shift)
{
	int i;
	int normalized_shift = ((shift % ALPHABET_SIZE) + ALPHABET_SIZE) % ALPHABET_SIZE;

	for (i = 0; text[i] != '\0'; i++)
	{
		if (text[i] >= 'a' && text[i] <= 'z')
		{
			text[i] = (char)(((text[i] - 'a' + normalized_shift) % ALPHABET_SIZE) + 'a');
		}
		else if (text[i] >= 'A' && text[i] <= 'Z')
		{
			text[i] = (char)(((text[i] - 'A' + normalized_shift) % ALPHABET_SIZE) + 'A');
		}
	}
}

void decrypt_caesar(char text[], int shift)
{
	encrypt_caesar(text, -shift);
}

void print_result(const char label[], const char text[])
{
	printf("\n========================================\n");
	printf(" %s:\n", label);
	printf(" >>> %s <<<\n", text);
	printf("========================================\n");
}

void clear_buffer(void)
{
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF)
	{
	}
}
