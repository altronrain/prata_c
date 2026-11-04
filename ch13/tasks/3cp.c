/* 3cp.c  -- копирование файлов с модификацией содержимого

Напишите программу копирования файлов, которая предлагает пользователю
ввести имя текстового файла, выступающего в роли исходного, и имя выходного
файла. Программа должна использовать функцию toupper() из ctype.h для перевода
текста в верхний регистр во время его записи в выходной файл. Применяйте
стандартный ввод-вывод и текстовый режим.

"Используйте стандартный ввод-вывод"
Речь не о стандартных потоках stdin, stdout, stderr, а о стандартной библиотеке
ввода вывода Standard I/O.
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define SLEN 81

char *s_gets (char *st, int n);

int main (void)
{
	char file[SLEN];
	int ch;
	FILE *fp1, *fp2;

	puts ("Enter source filename:");
	s_gets (file, SLEN);

	if ((fp1 = fopen(file, "r")) == NULL) {		/* режим только для чтения */
		printf ("Cannot open file %s for reading\n", file);
		exit (EXIT_FAILURE);
	}

	puts ("Enter resulting filename:");
	s_gets (file, SLEN);

	if ((fp2 = fopen(file, "w")) == NULL) {		/* режим для записи */
		printf ("Cannot open file %s for writing\n", file);
		exit (EXIT_FAILURE);
	}

	while ((ch = fgetc (fp1)) != EOF) {	/* автоматический сдвиг указателя */
		ch = toupper (ch);
		fputc (ch, fp2);
	}

	fclose (fp1);
	fclose (fp2);

	return 0;
}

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
/*
$ ./3cp 
Enter source filename:
wordy
Enter resulting filename:
3cp.txt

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

$ cat 3cp.txt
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