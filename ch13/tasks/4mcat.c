/* 4mcat.c  -- вывод содержимого указанных файлов

Напишите программу, которая последовательно отображает на экране содержимое
всех файлов, перечисленных в командной строке. Для управления циклом используйте
argc.
*/

#include <stdio.h>
#include <stdlib.h>

void cat_file (FILE *fp) {
	int ch;

	while ((ch = fgetc (fp)) != EOF)	/* автоматический сдвиг указателя */
		putchar (ch);
}

int main (int argc, char **argv)
{
	int i;
	FILE *fp;

	if (argc < 2) {
		printf ("Not enough arguments.\n\n");
		printf ("Usage: %s file1 ...\n", argv[0]);
		exit (EXIT_FAILURE);
	}

	for (i = 1; i < argc; i++) {
		if ((fp = fopen(argv[i], "r")) == NULL) {		/* режим только для чтения */
			printf ("Cannot open file %s for reading\n", argv[i]);
			exit (EXIT_FAILURE);
		}

		printf ("File %s content:\n\n", argv[i]);
		cat_file (fp);

		if (i + 1 < argc)
			printf ("\n\n");

		fclose (fp);
	}

	return 0;
}
/*
$ ./4mcat 2cp.txt 3cp.txt
File 2cp.txt content:

Under
this
moon
and
star
we
are
welcome
you
outlander
Filthy
N'wah!


File 3cp.txt content:

UNDER
THIS
MOON
AND
STAR
WE
ARE
WELCOME
YOU
OUTLANDER
FILTHY
N'WAH!
*/