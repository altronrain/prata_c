/* 9addaword_a.c -- вывод слов с нумерацией

Модифицируйте программу в листинге 13.3, чтобы каждое слово было пронумеровано
в соответствии с порядком его добавления в список, начиная с 1. Позаботьтесь о
том, чтобы пр втором запуске программы новая нумерация начиналась с того места,
где была закончена нумерация при предыдущем запуске.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 51

int main (void)
{
	FILE *fp;
	char word[MAX];
	int i = 0;

	if ((fp = fopen("new_wordy", "a+")) == NULL) {
		fprintf (stdout, "Cannot open file \"new_wordy\".\n");
		exit (EXIT_FAILURE);
	}

	puts ("Enter words to add them into file; for exit");
	puts ("Enter symbol '#' at the beginning of the word.");

	while ((fscanf (stdin, "%50s", word) == 1) && (word[0] != '#'))
		fprintf (fp, "%s\n", word);

	puts ("File content:");
	rewind (fp);	/* возврат "курсора" в начало файла */

	while (fscanf (fp, "%s", word) == 1)
		printf ("%2i %s\n", ++i, word);	/* сквозная нумерация */

	puts ("Done!");

	if (fclose (fp) != 0)
		fprintf (stderr, "Error on file closing\n");

	return 0;
}
/*
$ ./9addaword_a 
Enter words to add them into file; for exit
Enter symbol '#' at the beginning of the word.
Today I have bought four DLC to 4X strategy game #
File content:
 1 Today
 2 I
 3 have
 4 bought
 5 four
 6 DLC
 7 to
 8 4X
 9 strategy
10 game
Done!

$ ./9addaword_a 
Enter words to add them into file; for exit
Enter symbol '#' at the beginning of the word.
Age of Wonders 4! #
File content:
 1 Today
 2 I
 3 have
 4 bought
 5 four
 6 DLC
 7 to
 8 4X
 9 strategy
10 game
11 Age
12 of
13 Wonders
14 4!
Done!
*/