#include <stdio.h>
#include <ctype.h>

#define SIZE 100
#define ALPHABET_SIZE 26

int are_anagrams(const char word1[], const char word2[]);

int main(void) {
	char word1[SIZE];
	char word2[SIZE];

	printf("Podaj pierwszy wyraz: ");
	if (scanf("%99s", word1) != 1) {
		return 1;
	}

	printf("Podaj drugi wyraz: ");
	if (scanf("%99s", word2) != 1) {
		return 1;
	}

	if (are_anagrams(word1, word2)) {
		printf("Podane wyrazy sa anagramami.\n");
	} else {
		printf("Podane wyrazy NIE sa anagramami.\n");
	}

	return 0;
}

int are_anagrams(const char word1[], const char word2[]) {
	int counts[ALPHABET_SIZE] = {0};
	int i = 0;
	char ch;

	while (word1[i] != '\0' && word2[i] != '\0') {
		ch = (char)tolower((unsigned char)word1[i]);
		if (ch >= 'a' && ch <= 'z') {
			counts[ch - 'a']++;
		} else {
			return 0;
		}

		ch = (char)tolower((unsigned char)word2[i]);
		if (ch >= 'a' && ch <= 'z') {
			counts[ch - 'a']--;
		} else {
			return 0;
		}

		i++;
	}

	if (word1[i] != '\0' || word2[i] != '\0') {
		return 0;
	}

	for (i = 0; i < ALPHABET_SIZE; i++) {
		if (counts[i] != 0) {
			return 0;
		}
	}

	return 1;
}

/*** Zle na start przeczytalem i zrobilem dla plaindromow ale uznalem ze niech juz zostanie :  ***/
int isPalindrom(char txt1[30], char txt2[30])
{
	int i,j;

	for(i = 0; i < 20; i++)
	{
		txt1[i] = tolower(txt1[i]);
		txt2[i] = tolower(txt2[i]);
	}

	for(i=0;i<30;i++)
		for(j=29;j>=0;j--)
			if(txt1[i]!=txt2[j]) return 0;

	return 1;
}
