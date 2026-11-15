/* 11rowfind.c  -- поиск по подстроке и вывод

Напишите программу, которая принимает два аргумента командной строки.

1. Первый -- строка для поиска.
2. Второй -- имя файла.

Программа должна искать в файле и выводить все строки, содержащие указанную.
Поскольку задача ориентирована на строки, а не символы, используйте функцию
fgets() вместо getc(). Для поиска строки, содержащей заданную, применяйте
функцуию strstr() (кратко описанноую в упражнении 7 из главы 11) из стандартной
библиотеки C.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 256

int main (int argc, char **argv)
{
	FILE *fp;
	char buf[MAX];

	if (argc != 3) {
		printf ("Usage: %s string file\n", argv[0]);
		exit (EXIT_FAILURE);
	}

	if ((fp = fopen (argv[2], "r")) == NULL) {
		fprintf (stderr, "Cannot open file %s for reading.\n", argv[2]);
		exit (EXIT_FAILURE);
	}


	while (fgets (buf, MAX, fp) != NULL)
		if (strstr (buf, argv[1]) != NULL)
			fputs (buf, stdout);

	fclose (fp);
	puts ("Done.");

	return 0;
}

/*
$ ./11rowfind bought 10testfile.txt
Today I have bought four DLC to 4X strategy game Age of Wonders 4!
Recently I have also bought the game Endless Legend 2.
Done.

$ ./11rowfind Luke 10testfile.txt
Luke, your father was the most talented Jedy in history!Done.

$ ./11rowfind Dinosaur 10testfile.txt
Done.
*/