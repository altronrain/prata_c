/* 1count.c  -- использование стандартного ввода-вывода

Модифицируйте программу в листинге 13.1, чтобы она предлагала пользователю
ввести имя файла и читала его ответ вместо использования аргументов
командной строки.
*/

#include <stdio.h>
#include <stdlib.h>		// exit()

int main (void)
{
	int ch;			/* место для хранения каждого символа по мере чтения */
	FILE *fp;		/* "указатель файла" */
	char file[50];		/* буфер имени файла */
	unsigned long count = 0;

	printf ("Введите имя файла для обработки: ");
	if (scanf ("%s", file) != 1)
	{
		printf ("Ввод не соответствует требуемым параметрам.\n");
		return 1;
	}

	if ((fp = fopen (file, "r")) == NULL) {
		printf ("Could not open %s\n", file);
		exit (EXIT_FAILURE);
	}

	while ((ch = getc(fp)) != EOF) {
		putc (ch, stdout);	/* то же, что и putchar(ch) */
		count++;
	}

	fclose (fp);
	printf ("\n");
	printf ("File %s consists of %lu symbols\n", file, count);

	return 0;
}
/*
$ ./1count 
Введите имя файла для обработки: 1count.txt
So even Eddy came oven ready.

File 1count.txt consists of 30 symbols
*/