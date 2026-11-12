/* 7rowprint.c  -- вывод строк указанных файлов

Напишите программу, которая принимает в качестве аргументов командной строки символ
и ноль или более имен файлов. Если за символом не следуют аргументы, программа должна
открывать каждый файл по очереди и сообщать, сколько раз в нем встречается указанный
символ. Вместе с результатом каждого подсчета должны быть указаны имя файла и сам символ.

Предусмотрите средства проверки ошибок, позволяющие выяснить корректность количества
аргументов и возможность открытия файлов. Если файл не может быть открыт, программа
должна сообщать об этом факте и переходить к обработке следующего файла.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXBUF 4096
#define SLEN 81

void input_char_count (char ch)
{
	int c, count = 0;

	while ((c = fgetc (stdin)) != '\n' && c != EOF)
		if (ch == c)
			count++;

	printf ("Character: %c\tEntries: %d\n", ch, count);
}

void file_char_count (char ch, FILE *fp, char *name)
{
	int c, count = 0;

	while ((c = fgetc (fp)) != EOF) {
		if (ch == c)
			count++;
	}

	printf ("Filename: %15s\tCharacter: %c\tEntries: %d\n", name, ch, count);
}

int main (int argc, char **argv)
{
	FILE *fp;
	char ch;
	int i;

	if (argc < 2) {
		printf ("Symbol for parsing is not specified\n");
		exit (EXIT_FAILURE);
	}

	ch = argv[1][0];

	if (argc == 2) {
		/* считай stdin */
		printf ("Enter a sequence for parsing: ");
		input_char_count (ch);
	}
	else {
		/* обрабатывай аргументы */
		for (i = 2; i < argc; i++) {
			if ((fp = fopen (argv[i], "r")) == NULL) {
				fprintf (stderr, "Cannot open file \"%s\"\n",
					 argv[i]);
				continue;
			}

			file_char_count (ch, fp, argv[i]);
		}

	}

	return 0;
}
/*
$ ./8mcount a
Enter a sequence for parsing: Luke, I am your father!
Character: a    Entries: 2

$ ./8mcount a wordy gourdy
Filename:           wordy       Character: a    Entries: 5
Filename:          gourdy       Character: a    Entries: 3

$ ./8mcount 
Symbol for parsing is not specified

$ ./8mcount a deadfile wordy
Cannot open file "deadfile"
Filename:           wordy       Character: a    Entries: 5
*/