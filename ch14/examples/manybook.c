/* manybook.c  -- каталог для нескольких книг */
#include <stdio.h>
#include <string.h>

#define MAXTITL 41	/* максимальная длина названия + 1 */
#define MAXAUTL 31	/* максимальная длина имени автора + 1 */
#define MAXBKS 100	/* максимальное количество книг */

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
	int index;

	printf ("Enter the name of the book.\n");
	printf ("Press [Enter] with empty string to end input.\n");

	while (count < MAXBKS && s_gets (library[count].title, MAXTITL) != NULL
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

		for (index = 0; index < count; index++)
			printf ("%s authered by %s: $%.2f\n", library[index].title,
				library[index].author, library[index].value);
	}
	else
		printf ("No books at all? Very bad.\n");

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
$ ./manybook 
Enter the name of the book.
Press [Enter] with empty string to end input.
Alice in Wonderland     
Enter the author's name.
Lewis Carrol
Enter the book's price.
15.99
Enter the next book's name.
The Hobbit
Enter the author's name.
J.R.R. Tolkien
Enter the book's price.
18.50
Enter the next book's name.
The Geography
Enter the author's name.
Strabo
Enter the book's price.
35.50
Enter the next book's name.

Your books catalogue:
Alice in Wonderland authered by Lewis Carrol: $15.99
The Hobbit authered by J.R.R. Tolkien: $18.50
The Geography authered by Strabo: $35.50
*/