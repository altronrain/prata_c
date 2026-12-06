/* booksave.c  -- сохранение содержимого структуры в файле */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXTITL 41
#define MAXAUTL 41
#define MAXBKS  10	/* максимальное количество книг */

char *s_gets (char *st, int n);

struct book {		/* шаблон структуры book */
	char title[MAXTITL];	/* имя получившегося типа -- struct book */
	char author[MAXAUTL];
	float value;
};

int main (void)
{
	struct book library[MAXBKS];	/* массив структур типа book */
	int count = 0;
	int index, filecount;
	FILE *pbooks;
	int size = sizeof (struct book);

	if ((pbooks = fopen ("book.dat", "a+b")) == NULL) {
		fputs ("Cannot open file book.dat\n", stderr);
		exit (1);
	}

	rewind (pbooks);		/* перемещение курсора в начало файла */

	while (count < MAXBKS && fread (&library[count], size, 1, pbooks) == 1) {
		if (count == 0)
			puts ("Current content of book.dat file:");

		printf ("%s authered by %s: $%.2f\n", library[count].title,
			library[count].author, library[count].value);
		count++;
	}

	filecount = count;

	if (count == MAXBKS) {
		fputs ("File book.dat is full.", stderr);
		exit (2);
	}


	puts ("Enter the name of the new book.");
	puts ("Press [Enter] with empty string to end input.");

	while (count < MAXBKS && s_gets (library[count].title, MAXTITL) != NULL		/* "довввод" книг */
	       && library[count].title[0] != '\0') {
		printf ("Enter the author's name.\n");
		s_gets (library[count].author, MAXAUTL);
		printf ("Enter the book's price.\n");
		scanf  ("%f", &library[count++].value);

		while (getchar() != '\n')
			continue;		/* очистка входной строки */
		if (count < MAXBKS)
			printf ("Enter the next book's name.\n");
	}

	if (count > 0) {
		printf ("Your books catalogue:\n");

		for (index = 0; index < count; index++)		/* вывод всех книг в массиве (что уже в файле + новые) */
			printf ("%s authered by %s: $%.2f\n", library[index].title,
				library[index].author, library[index].value);

		fwrite (&library[filecount], size, count - filecount, pbooks);	/* запись всех новых книг разом */
	}
	else
		printf ("No books at all? Very bad.\n");

	fclose (pbooks);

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
$ ./booksave
Enter the name of the new book.
Press [Enter] with empty string to end input.
Metric Merriment
Enter the author's name.
Polly Poetica
Enter the book's price.
18.99
Enter the next book's name.
Deadly Farce
Enter the author's name.
Dudley Forse
Enter the book's price.
15.99
Enter the next book's name.

Your books catalogue:
Metric Merriment authered by Polly Poetica: $18.99
Deadly Farce authered by Dudley Forse: $15.99

$ ./booksave
Current content of book.dat file:
Metric Merriment authered by Polly Poetica: $18.99
Deadly Farce authered by Dudley Forse: $15.99
Enter the name of the new book.
Press [Enter] with empty string to end input.
The Third Jar
Enter the author's name.
Nellie Nostrum
Enter the book's price.
22.99
Enter the next book's name.

Your books catalogue:
Metric Merriment authered by Polly Poetica: $18.99
Deadly Farce authered by Dudley Forse: $15.99
The Third Jar authered by Nellie Nostrum: $22.99
*/