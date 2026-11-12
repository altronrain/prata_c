/* 7rowprint.c  -- вывод строк указанных файлов

Напишите программу, которая открывает два файла. Получать имена файлов можно
либо через команжную строку, либо предложив пользователю ввести их.

A. Сделайте так, чтобы эта программа выводила строку 1 первого файла, строку 1
   второго файла, строку 2 первого файла, строку 2 второго файла и т.д., пока не 
   будет выведена последняя строка более длинного (по количеству строк) файла.

B. Модифицируйте программу так. чтобы строки с одним и тем же номером выводились
   в одной экреанной строке.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXBUF 4096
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

FILE *ready_file (char *name)
{
	FILE *fp;

	/* настройка ввода */
	if ((fp = fopen (name, "r")) == NULL) {
		fprintf (stderr, "Cannot open file \"%s\"\n", name);
		exit (EXIT_FAILURE);
	}

	return fp;
}

FILE *ready_file_manual (void)
{
	char name[SLEN];

	printf ("Enter the file name: ");
	s_gets (name, SLEN);

	printf ("name is: %s\n", name);
	return ready_file (name);
}

int main (int argc, char **argv)
{
	FILE *fp1, *fp2;
	char buf1[MAXBUF], buf2[MAXBUF];
	char *r1, *r2;
	char *nl;
	size_t len;

	if (argc < 3) {
		printf ("Filenames are not specified correctly. ");
		printf ("We need two filenames to start.\n");
		fp1 = ready_file_manual ();
		fp2 = ready_file_manual ();
	}
	else {
		fp1 = ready_file (argv[1]);
		fp2 = ready_file (argv[2]);
	}

	while (1) {
		r1 = fgets (buf1, MAXBUF, fp1);
		r2 = fgets (buf2, MAXBUF, fp2);

		/* выход если оба файла закончились */
		if (r1 == NULL && r2 == NULL) break;

		/* склейка строк */
		if (r1 != NULL && r2 != NULL) {
			nl = strchr (r1, '\n');			/* поиск перевода строки */

			if (nl)
				*nl = ' ';			/* нашли и заменили на пробел */
			else {					/* если нет перевода строки */
				len = strlen (r1);

				if (len < MAXBUF - 1) {		/* посмотрели влезла ли строка в буфер */
					r1[len] = ' ';		/* добавили пробел */
					r1[len + 1] = '\0';	/* и корректно оформили строку */
				}
			}
			strncat (r1, r2, MAXBUF - strlen (r1) - 1);	/* добавили содержимое второй строки в пределах буфера */
			fputs (r1, stdout);			/* вывели полученное содержимое */
		}
		else if (r1)
			fputs (r1, stdout);
		else
			fputs (r2, stdout);
	}

	fclose (fp1);
	fclose (fp2);

	return 0;
}
/*
$ ./7rowprint_b wordy gourdy
Under Luke,
this your
moon father
and was
star the
we most
are talented
welcome Jedy
you in
outlander history!
Filthy
N'wah!
*/

/*
Вариант с "сокрытием" перевода строки и его восстановлением
		if (r1 && r2) {
			char *nl = strchr (r1, '\n');
			

			if (nl) *nl = '\0'; 
			

			fputs (r1, stdout);
			putchar (' ');
			fputs (r2, stdout);
			

			if (nl) *nl = '\n'; 
		}
		else if (r1)
			fputs (r1, stdout);
		else
			fputs (r2, stdout);
*/