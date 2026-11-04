/* 6reducto.c -- сокращение файлов на две трети

Программы, работающие с аргументами командной строки, полагаются на то, что
пользователь помнит, как их правильно запускать. Перепишите программу из
листинга 13.2 так, чтобы вместо использования аргументов командной строки
она предлагала пользователю ввести необходимую информацию.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLEN 81

char *s_gets (char *st, int n)		/* предотвращение попадания пустых символов и '\n' в имена файлов */
{
	char *ret_val;
	char *find;

	ret_val = fgets (st, n, stdin);

	if (ret_val) {
		find = strchr (st, '\n');	/* поиск символа новой строки */

		if (find)			/* если нашелся */
			*find = '\0';		/* помеситить по указанному адресу нулевой символ */
		else				/* st[i] = '\0'; сброс остального буфера */
			while (getchar () != '\n')
				continue;
	}

	return ret_val;
}

int main (void)
{
	FILE *in, *out;
	int ch;
	char name[SLEN];
	int count = 0;

	printf ("Enter a file name to reduce: ");
	s_gets (name, SLEN);

	if (strlen (name) + 5 > SLEN) {
		printf ("Filename too long.\n");
		exit (EXIT_FAILURE);
	}

	/* настройка ввода */
	if ((in = fopen (name, "r")) == NULL) {
		fprintf (stderr, "Cannot open file \"%s\"\n", name);
		exit (EXIT_FAILURE);
	}

	strcat (name, ".red");			/* добавление .red */

	if ((out = fopen (name, "w")) == NULL) {
		fprintf (stderr, "Cannot create output file\n");
		exit (3);
	}

	/* копирование данных */
	while ((ch = getc (in)) != EOF)
		if (count++ %3 == 0)
			putc (ch, out);		/* запись каждого 3 символа */

	/* очистка */
	if (fclose (in) != 0 || fclose (out) != 0)
		fprintf (stderr, "Error occured while closing files\n");

	return 0;
}
/*
$ ./6reducto 
Enter a file name to reduce: 12345678901234567890123456789012345678901234567890123456789012345678901234567
Filename too long.

$ ./6reducto 
Enter a file name to reduce: wordy

$ cat wordy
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

$ cat wordy.red
Uetso
dt

eeo
uuaeFt
w!
*/