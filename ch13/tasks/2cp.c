/* 2cp.c  -- копирование файлов

Напишите программу копирования файлов, которая получает имя исходного
файла и имя копии из командной строки. Используйте стандартный ввод-вывод
и двоичный режим, если это возможно.

"Используйте стандартный ввод-вывод"
Речь не о стандартных потоках stdin, stdout, stderr, а о стандартной библиотеке
ввода вывода Standard I/O.
*/

#include <stdio.h>
#include <stdlib.h>		// exit()


int main (int argc, char *argv[])
{
	int ch;
	FILE *fp1, *fp2;

	if (argc != 3) {
		printf ("Usage: %s source target\n", argv[0]);
		exit (EXIT_FAILURE);
	}

	if ((fp1 = fopen(argv[1], "rb")) == NULL) {		/* режим только для чтения */
		printf ("Cannot open file %s for reading\n", argv[1]);
		exit (EXIT_FAILURE);
	}

	if ((fp2 = fopen(argv[2], "wb")) == NULL) {		/* режим для записи */
		printf ("Cannot open file %s for writing\n", argv[2]);
		exit (EXIT_FAILURE);
	}

	while ((ch = fgetc (fp1)) != EOF)	/* автоматический сдвиг указателя */
		fputc (ch, fp2);

	fclose (fp1);
	fclose (fp2);

	return 0;
}
/*
$ ./2cp wordy 2cp.txt

$ hexdump -C wordy 
00000000  55 6e 64 65 72 0a 74 68  69 73 0a 6d 6f 6f 6e 0a  |Under.this.moon.|
00000010  61 6e 64 0a 73 74 61 72  0a 77 65 0a 61 72 65 0a  |and.star.we.are.|
00000020  77 65 6c 63 6f 6d 65 0a  79 6f 75 0a 6f 75 74 6c  |welcome.you.outl|
00000030  61 6e 64 65 72 0a 46 69  6c 74 68 79 0a 4e 27 77  |ander.Filthy.N'w|
00000040  61 68 21 0a                                       |ah!.|
00000044

$ hexdump -C 2cp.txt
00000000  55 6e 64 65 72 0a 74 68  69 73 0a 6d 6f 6f 6e 0a  |Under.this.moon.|
00000010  61 6e 64 0a 73 74 61 72  0a 77 65 0a 61 72 65 0a  |and.star.we.are.|
00000020  77 65 6c 63 6f 6d 65 0a  79 6f 75 0a 6f 75 74 6c  |welcome.you.outl|
00000030  61 6e 64 65 72 0a 46 69  6c 74 68 79 0a 4e 27 77  |ander.Filthy.N'w|
00000040  61 68 21 0a                                       |ah!.|
00000044
*/