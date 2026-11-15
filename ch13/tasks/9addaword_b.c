/* 9addaword_b.c -- вывод слов с нумерацией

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

	if ((fp = fopen("new_wordy_2", "a+")) == NULL) {
		fprintf (stdout, "Cannot open file \"new_wordy_2\".\n");
		exit (EXIT_FAILURE);
	}

	puts ("Enter words to add them into file; for exit");
	puts ("Enter symbol '#' at the beginning of the word.");

	while ((fscanf (stdin, "%50s", word) == 1) && (word[0] != '#'))
		fprintf (fp, "%2d %s\n", ++i, word);	/* хранение нумераций */

	puts ("File content:");
	rewind (fp);	/* возврат "курсора" в начало файла */

	while (fgets (word, MAX, fp) != NULL)
		fputs(word, stdout);

	puts ("Done!");

	if (fclose (fp) != 0)
		fprintf (stderr, "Error on file closing\n");

	return 0;
}
/*
$ ./9addaword_b
Enter words to add them into file; for exit
Enter symbol '#' at the beginning of the word.
Recently I have also bought the game #
File content:
 1 Recently
 2 I
 3 have
 4 also
 5 bought
 6 the
 7 game
Done!

$ ./9addaword_b
Enter words to add them into file; for exit
Enter symbol '#' at the beginning of the word.
Endless Legend 2 #
File content:
 1 Recently
 2 I
 3 have
 4 also
 5 bought
 6 the
 7 game
 1 Endless
 2 Legend
 3 2
Done!
*/